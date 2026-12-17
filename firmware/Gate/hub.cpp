#include "hub.h"

#include <Arduino.h>
#include <DNSServer.h>
#include <LittleFS.h>
#include <WebServer.h>
#include <WiFi.h>
#include <esp_random.h>
#include <esp_timer.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "config.h"
#include "core.h"
#include "led.h"
#include "page.h"
#include "protocol.h"
#include "radio.h"
#include "sensor.h"

namespace {

struct Node {
  uint32_t id;
  uint8_t role;
  uint8_t flags;
  uint16_t dist;
  uint16_t range;
  uint16_t amp;
  int64_t seenUs;
  int8_t wantRole;     // -1 = no change wanted
  uint16_t wantRange;  // 0 = no change wanted
};

const int kMaxNodes = 6;
const int64_t kBeaconUs = 500000;
const int64_t kSyncUs = 150000;
const int64_t kOnlineUs = 3000000;  // a gate unheard for 3 s shows as offline
const int64_t kSetupHoldUs = 1500000;  // runs can start again this soon after Setup closes

// Saved results, in the gate's flash (LittleFS):
//   /runs.log    every finished run, oldest first. Each run is added to the end,
//                so a save stays small and quick however many runs are kept.
//                Trimmed to the newest HISTORY_RUNS at start-up.
//   /bests.bin   the best-times table, rewritten when it changes.
//   /records.bin the first version's single file (100 runs, 48 best times).
//                Converted at start-up, then removed.
const uint32_t kLogMagic = 0x4C525447;   // "GTRL"
const uint32_t kBestMagic = 0x42425447;  // "GTBB"
const uint16_t kFileVersion = 2;
const size_t kLogTrimAt = 3 * HISTORY_RUNS;  // past this the log is trimmed while running

struct FileHead {
  uint32_t magic;
  uint16_t version;
  uint16_t recSize;
  uint16_t count;  // bests.bin: entries that follow
  uint16_t pad;
};

const uint32_t kV1Magic = 0x52435447;
const uint16_t kV1Runs = 100, kV1Bests = 48;
struct RecHeadV1 {
  uint32_t magic;
  uint16_t version;
  uint16_t nRuns;
  uint16_t nBests;
  uint16_t recSize;
};

Preferences* gprefs = nullptr;  // "gate": this gate's role and range
Preferences hp;                 // "hub": runners, course, settings
WebServer server(80);
DNSServer dns;
RunTimer timer;
Records rec;
Dedup dedup;
Node nodes[kMaxNodes];
int nNodes = 0;
bool fsOk = false;

char names[MAX_RUNNERS][16];
uint8_t nNames = 0;
char runner[16] = "";
char course[12] = "40 yd";
uint16_t maxRunS = DEFAULT_MAX_RUN_S;

uint16_t cfgVer = 1;
uint16_t resVer = 1;
size_t logRuns = 0;     // runs in /runs.log
int64_t epochBase = 0;  // tablet clock minus our uptime, in seconds (0 = unknown)
int16_t tzMin = 0;      // the tablet's local time minus UTC, in minutes
bool tzKnown = false;
int64_t setupUntilUs = 0;  // a tablet has Setup open (status comes faster)
int64_t setupPollUs = -10000000;  // the last time a tablet with Setup open asked
int64_t lastBeaconUs = 0, lastSyncUs = 0, lastPrintUs = 0;
uint8_t lastFlags = 0;
int32_t lastDelta = 0;
char lastName[16] = "";
bool beaconNow = false;

int64_t nowUs() { return esp_timer_get_time(); }

// ---- storage -------------------------------------------------------------------

void saveSettings() {
  hp.putBytes("names", names, sizeof(names));
  hp.putUChar("nn", nNames);
  hp.putString("runner", runner);
  hp.putString("course", course);
  hp.putBool("one", timer.oneGate());
  hp.putUShort("maxs", maxRunS);
  ++cfgVer;
}

void loadSettings() {
  memset(names, 0, sizeof(names));
  // The list may be shorter than names[] (an older version kept 16 runners).
  const size_t nb = hp.isKey("names") ? hp.getBytesLength("names") : 0;
  if (nb && nb <= sizeof(names) && nb % sizeof(names[0]) == 0) hp.getBytes("names", names, nb);
  nNames = hp.getUChar("nn", 0);
  if (nNames > MAX_RUNNERS) nNames = 0;
  for (auto& n : names) n[15] = 0;
  if (hp.isKey("runner")) hp.getString("runner", runner, sizeof(runner));
  if (!hp.isKey("course")) strcpy(course, "40 yd");
  else hp.getString("course", course, sizeof(course));
  timer.setOneGate(hp.getBool("one", false));
  maxRunS = hp.getUShort("maxs", DEFAULT_MAX_RUN_S);
  timer.setMaxRunMs((uint32_t)maxRunS * 1000);
}

// Replaces path with tmp, which is complete. LittleFS renames over an existing
// file in one step; the remove is only a fallback.
void replaceWith(const char* tmp, const char* path) {
  if (!LittleFS.rename(tmp, path)) {
    LittleFS.remove(path);
    LittleFS.rename(tmp, path);
  }
}

// A finished tmp file whose rename didn't happen (power cut) is the newest copy.
void recoverTmp(const char* tmp, const char* path) {
  if (!LittleFS.exists(path) && LittleFS.exists(tmp)) LittleFS.rename(tmp, path);
}

// The whole run log, from memory. Used at start-up and when the list is cleared.
void writeRunLog() {
  if (!fsOk) return;
  File f = LittleFS.open("/runs.tmp", "w");
  if (!f) return;
  const FileHead h = {kLogMagic, kFileVersion, (uint16_t)sizeof(RunRec), 0, 0};
  bool ok = f.write((const uint8_t*)&h, sizeof(h)) == sizeof(h);
  for (size_t i = rec.count(); ok && i-- > 0;)
    ok = f.write((const uint8_t*)&rec.run(i), sizeof(RunRec)) == sizeof(RunRec);
  f.close();
  if (!ok) {
    LittleFS.remove("/runs.tmp");
    return;
  }
  replaceWith("/runs.tmp", "/runs.log");
  logRuns = rec.count();
}

// Saves the newest run by adding it to the end of the log.
void appendRun() {
  if (!fsOk || !rec.count()) return;
  if (logRuns >= kLogTrimAt) {  // only after thousands of runs without a restart
    writeRunLog();
    return;
  }
  File f = LittleFS.open("/runs.log", "a");
  if (!f) return;
  const bool ok = f.write((const uint8_t*)&rec.run(0), sizeof(RunRec)) == sizeof(RunRec);
  f.close();
  if (ok) ++logRuns;
}

void saveBests() {
  if (!fsOk) return;
  File f = LittleFS.open("/bests.tmp", "w");
  if (!f) return;
  const uint16_t n = rec.bestCountRef();
  const FileHead h = {kBestMagic, kFileVersion, (uint16_t)sizeof(BestRec), n, 0};
  const size_t len = (size_t)n * sizeof(BestRec);
  bool ok = f.write((const uint8_t*)&h, sizeof(h)) == sizeof(h);
  ok = ok && f.write((const uint8_t*)rec.bestsData(), len) == len;
  f.close();
  if (ok) replaceWith("/bests.tmp", "/bests.bin");
  else LittleFS.remove("/bests.tmp");
}

// Returns false if there's no valid log (it's then written fresh).
bool loadRunLog() {
  File f = LittleFS.open("/runs.log", "r");
  if (!f) return false;
  FileHead h;
  const bool ok = f.read((uint8_t*)&h, sizeof(h)) == sizeof(h) && h.magic == kLogMagic &&
                  h.version == kFileVersion && h.recSize == sizeof(RunRec);
  if (ok) {
    const size_t total = (f.size() - sizeof(h)) / sizeof(RunRec);  // a part-run at the end is ignored
    const size_t skip = total > HISTORY_RUNS ? total - HISTORY_RUNS : 0;
    f.seek(sizeof(h) + skip * sizeof(RunRec));
    RunRec r;
    for (size_t i = skip; i < total && f.read((uint8_t*)&r, sizeof(r)) == sizeof(r); ++i) rec.push(r);
    logRuns = total;
  }
  f.close();
  return ok;
}

void loadBests() {
  File f = LittleFS.open("/bests.bin", "r");
  if (!f) return;
  FileHead h;
  if (f.read((uint8_t*)&h, sizeof(h)) == sizeof(h) && h.magic == kBestMagic && h.version == kFileVersion &&
      h.recSize == sizeof(BestRec)) {
    const uint16_t n = h.count < MAX_BESTS ? h.count : MAX_BESTS;
    const size_t len = (size_t)n * sizeof(BestRec);
    if (f.read((uint8_t*)rec.bestsData(), len) == len) rec.bestCountRef() = n;
    rec.fixup();
  }
  f.close();
}

// The first version's /records.bin: a header, 100 runs (newest first), 48 best times.
bool importV1() {
  File f = LittleFS.open("/records.bin", "r");
  if (!f) return false;
  RecHeadV1 h;
  const size_t want = sizeof(h) + kV1Runs * sizeof(RunRec) + kV1Bests * sizeof(BestRec);
  const bool ok = f.size() == want && f.read((uint8_t*)&h, sizeof(h)) == sizeof(h) && h.magic == kV1Magic &&
                  h.version == 1 && h.recSize == sizeof(RunRec);
  if (ok) {
    const uint16_t nr = h.nRuns <= kV1Runs ? h.nRuns : 0;
    RunRec r;
    for (int i = nr - 1; i >= 0; --i) {  // oldest first
      f.seek(sizeof(h) + (size_t)i * sizeof(RunRec));
      if (f.read((uint8_t*)&r, sizeof(r)) != sizeof(r)) break;
      r.flags &= RF_PB | RF_FIRST;
      r.tzq = 0;
      rec.push(r);
    }
    const uint16_t nb = h.nBests <= kV1Bests ? h.nBests : 0;
    f.seek(sizeof(h) + kV1Runs * sizeof(RunRec));
    if (f.read((uint8_t*)rec.bestsData(), nb * sizeof(BestRec)) == nb * sizeof(BestRec)) rec.bestCountRef() = nb;
    rec.fixup();
  }
  f.close();
  return ok;
}

void loadRecords() {
  if (!fsOk) return;
  recoverTmp("/runs.tmp", "/runs.log");
  recoverTmp("/bests.tmp", "/bests.bin");
  if (LittleFS.exists("/records.bin")) {
    // Saved by the first version: convert it. If the power is cut part-way,
    // the old file is still there and this runs again from the start.
    Serial.println(importV1() ? "Converting saved results to the new format" : "Old results file unreadable");
    writeRunLog();
    saveBests();
    LittleFS.remove("/records.bin");
    return;
  }
  const bool logOk = loadRunLog();
  loadBests();
  if (!logOk || logRuns > HISTORY_RUNS) writeRunLog();  // start a log, or trim it to what's kept
}

// ---- gates ---------------------------------------------------------------------

Node* findNode(uint32_t id) {
  for (int i = 0; i < nNodes; ++i)
    if (nodes[i].id == id) return &nodes[i];
  return nullptr;
}

bool online(const Node& n, int64_t t) { return t - n.seenUs < kOnlineUs; }

uint8_t effectiveRole(const Node& n) { return n.wantRole >= 0 ? (uint8_t)n.wantRole : n.role; }

bool roleTaken(uint8_t role, const Node* except, int64_t t) {
  for (int i = 0; i < nNodes; ++i) {
    const Node& n = nodes[i];
    if (&n != except && t - n.seenUs < 60000000 && effectiveRole(n) == role) return true;
  }
  return false;
}

// A new gate that says "no job yet" becomes the START gate, or the next split.
void autoAssign(Node& n, int64_t t) {
  if (n.role != ROLE_NONE || n.wantRole >= 0) return;
  const uint8_t order[] = {ROLE_START, ROLE_SPLIT1, ROLE_SPLIT2, ROLE_SPLIT3};
  for (uint8_t r : order) {
    if (!roleTaken(r, &n, t)) {
      n.wantRole = (int8_t)r;
      Serial.printf("Gate %06lX joined: it becomes %s\n", (unsigned long)n.id, roleName(r));
      ++cfgVer;
      return;
    }
  }
}

void sendBeacon(int64_t t) {
  Packet p;
  radio::prepare(p, MSG_BEACON);
  p.role = ROLE_FINISH;
  p.arg = timer.state();
  p.flags = (t < setupUntilUs ? BF_SETUP : 0) |
            ((timer.state() == RunTimer::DONE && (lastFlags & RF_PB)) ? BF_PB : 0);
  p.seq = timer.runCount();
  p.value = timer.elapsedMs(t);
  radio::send(p);
  lastBeaconUs = t;
  beaconNow = false;
}

void syncConfigs(int64_t t) {
  lastSyncUs = t;
  for (int i = 0; i < nNodes; ++i) {
    Node& n = nodes[i];
    if (n.wantRole >= 0 && n.wantRole == n.role) n.wantRole = -1;
    if (n.wantRange && n.wantRange == n.range) n.wantRange = 0;
    if ((n.wantRole < 0 && !n.wantRange) || !online(n, t)) continue;
    Packet p;
    radio::prepare(p, MSG_CONFIG);
    p.nodeId = n.id;
    p.hubId = radio::nodeId();
    p.role = effectiveRole(n);
    p.rangeCm = n.wantRange ? n.wantRange : n.range;
    radio::send(p);
  }
}

// ---- the clock -----------------------------------------------------------------

// While a tablet has Setup open (it asks 4 times a second), a beam break only
// lights that gate's box: people walk through the beams to set the range, and
// that mustn't start a run. A run already going still finishes and takes splits.
bool holdStarts(int64_t t) { return t - setupPollUs < kSetupHoldUs && timer.state() != RunTimer::RUNNING; }

void onTimer(RunTimer::Ev ev, int64_t t) {
  if (ev == RunTimer::EV_NONE) return;
  beaconNow = true;
  switch (ev) {
    case RunTimer::EV_STARTED:
      Serial.println("START");
      break;
    case RunTimer::EV_SPLIT:
      Serial.println("SPLIT");
      break;
    case RunTimer::EV_FINISHED: {
      const RunResult& r = timer.result();
      RunRec rr;
      memset(&rr, 0, sizeof(rr));
      rr.epoch = epochBase ? (uint32_t)(epochBase + t / 1000000) : 0;
      if (tzKnown) {
        rr.flags = RF_TZ;
        rr.tzq = (int8_t)(tzMin / 15);
      }
      rr.ms = r.ms;
      for (int k = 0; k < 3; ++k) rr.split[k] = r.split[k];
      strncpy(rr.name, runner, sizeof(rr.name) - 1);
      strncpy(rr.course, course, sizeof(rr.course) - 1);
      lastFlags = rec.add(rr, &lastDelta);
      strncpy(lastName, runner, sizeof(lastName) - 1);
      lastName[sizeof(lastName) - 1] = 0;
      appendRun();
      if (lastFlags & (RF_PB | RF_FIRST)) saveBests();
      ++resVer;
      Serial.printf("FINISH %s %lu.%03lu s%s\n", runner[0] ? runner : "(guest)",
                    (unsigned long)(r.ms / 1000), (unsigned long)(r.ms % 1000),
                    (lastFlags & RF_PB) ? "  NEW BEST" : "");
      break;
    }
    case RunTimer::EV_TIMEOUT:
      Serial.println("Run cancelled: too long");
      break;
    case RunTimer::EV_CANCELLED:
      Serial.println("Run cancelled from the tablet");
      break;
    default:
      break;
  }
}

void handleRadio(int64_t t) {
  RxItem it;
  while (radio::receive(&it)) {
    const Packet& p = it.pkt;
    if (p.type == MSG_BEACON && p.nodeId != radio::nodeId()) {
      // Two finish gates: the one with the higher id steps down and restarts
      // as an ordinary gate (it will be given a job by the other one).
      if (p.nodeId < radio::nodeId()) {
        Serial.println("Another finish gate is on: this one becomes a start/split gate");
        gprefs->putUChar("role", ROLE_NONE);
        delay(100);
        ESP.restart();
      }
    } else if (p.type == MSG_STATUS) {
      Node* n = findNode(p.nodeId);
      if (!n && nNodes < kMaxNodes) {
        n = &nodes[nNodes++];
        memset(n, 0, sizeof(*n));
        n->id = p.nodeId;
        n->wantRole = -1;
        ++cfgVer;
      }
      if (!n) continue;
      n->role = p.role;
      n->flags = p.flags;
      n->dist = p.distCm;
      n->range = p.rangeCm;
      n->amp = p.amp;
      n->seenUs = t;
      autoAssign(*n, t);
    } else if (p.type == MSG_EVENT) {
      Packet a;
      radio::prepare(a, MSG_ACK);
      a.nodeId = p.nodeId;
      a.hubId = radio::nodeId();
      a.seq = p.seq;
      radio::send(a);
      if (dedup.seen(p.nodeId, p.seq) || holdStarts(t)) continue;
      const int64_t tBreak = it.rxUs - (int64_t)p.value - RADIO_LATENCY_US;
      onTimer(timer.onBreak(p.role, tBreak, t), t);
    }
  }
}

// ---- web -------------------------------------------------------------------------

void sendJson(const String& j) {
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", j);
}

void appendGate(String& j, uint32_t id, uint8_t role, bool linked, bool blocked, uint16_t dist,
                uint16_t range, uint16_t amp, bool lidarOk, uint32_t ageS, bool isHub) {
  char b[160];
  snprintf(b, sizeof(b),
           "{\"i\":\"%06lX\",\"r\":%u,\"k\":%d,\"b\":%d,\"d\":%u,\"rg\":%u,\"a\":%u,\"l\":%d,"
           "\"s\":%lu,\"h\":%d}",
           (unsigned long)id, role, linked, blocked, dist, range, amp, lidarOk,
           (unsigned long)ageS, isHub);
  j += b;
}

void handleState() {
  const int64_t t = nowUs();
  if (server.hasArg("t")) {
    const long long e = atoll(server.arg("t").c_str());
    if (e > 1500000000LL) epochBase = e - t / 1000000;
  }
  if (server.hasArg("z")) {
    const long z = server.arg("z").toInt();
    if (z >= -840 && z <= 840) {
      tzMin = (int16_t)z;
      tzKnown = true;
    }
  }
  if (server.hasArg("setup")) {
    setupUntilUs = t + 3000000;
    setupPollUs = t;
  }

  const RunResult& r = timer.result();
  String j;
  j.reserve(900);
  char b[200];
  snprintf(b, sizeof(b),
           "{\"st\":%u,\"el\":%lu,\"sq\":%u,\"rv\":%u,\"cv\":%u,\"sp\":[%lu,%lu,%lu],\"fl\":%u,"
           "\"dl\":%ld,",
           timer.state(), (unsigned long)timer.elapsedMs(t), timer.runCount(), resVer, cfgVer,
           (unsigned long)r.split[0], (unsigned long)r.split[1], (unsigned long)r.split[2],
           lastFlags, (long)lastDelta);
  j += b;
  j += "\"ln\":\"";
  j += lastName;
  j += "\",\"rn\":\"";
  j += runner;
  j += "\",\"cs\":\"";
  j += course;
  j += "\",\"one\":";
  j += timer.oneGate() ? "1" : "0";
  j += ",\"g\":[";
  appendGate(j, radio::nodeId(), ROLE_FINISH, true, sensor::blocked(), sensor::distCm(),
             sensor::range(), sensor::amp(), sensor::lidarOk(), 0, true);
  for (int i = 0; i < nNodes; ++i) {
    const Node& n = nodes[i];
    j += ",";
    appendGate(j, n.id, effectiveRole(n), online(n, t), n.flags & SF_BLOCKED, n.dist,
               n.wantRange ? n.wantRange : n.range, n.amp, n.flags & SF_LIDAR_OK,
               (uint32_t)((t - n.seenUs) / 1000000), false);
  }
  j += "]}";
  sendJson(j);
}

void handleConfig() {
  String j;
  j.reserve(500);
  char b[64];
  snprintf(b, sizeof(b), "{\"cv\":%u,\"mx\":%u,\"one\":%d,\"names\":[", cfgVer, maxRunS,
           timer.oneGate() ? 1 : 0);
  j += b;
  for (uint8_t i = 0; i < nNames; ++i) {
    if (i) j += ",";
    j += "\"";
    j += names[i];
    j += "\"";
  }
  j += "],\"rn\":\"";
  j += runner;
  j += "\",\"cs\":\"";
  j += course;
  j += "\"}";
  sendJson(j);
}

// The Results list: the newest RESULTS_SHOWN runs ("n" = how many are kept)
// and all the best times.
void handleRuns() {
  const size_t shown = rec.count() < RESULTS_SHOWN ? rec.count() : RESULTS_SHOWN;
  String j;
  j.reserve(200 + shown * 70 + rec.bestCount() * 45);
  char b[96];
  snprintf(b, sizeof(b), "{\"rv\":%u,\"n\":%u,\"runs\":[", resVer, (unsigned)rec.count());
  j += b;
  for (size_t i = 0; i < shown; ++i) {
    const RunRec& r = rec.run(i);
    snprintf(b, sizeof(b), "%s[%lu,%lu,\"", i ? "," : "", (unsigned long)r.epoch, (unsigned long)r.ms);
    j += b;
    j += r.name;
    j += "\",\"";
    j += r.course;
    snprintf(b, sizeof(b), "\",%u,%lu,%lu,%lu]", r.flags & (RF_PB | RF_FIRST), (unsigned long)r.split[0],
             (unsigned long)r.split[1], (unsigned long)r.split[2]);
    j += b;
  }
  j += "],\"best\":[";
  for (size_t i = 0; i < rec.bestCount(); ++i) {
    const BestRec& br = rec.best(i);
    j += i ? ",[\"" : "[\"";
    j += br.name;
    j += "\",\"";
    j += br.course;
    snprintf(b, sizeof(b), "\",%lu]", (unsigned long)br.ms);
    j += b;
  }
  j += "]}";
  sendJson(j);
}

// ---- download: every run and best time as a spreadsheet (CSV) file ------------

// Collects the file in small pieces and sends each one as it fills, so the
// whole file never has to fit in memory.
struct CsvOut {
  char buf[1024];
  size_t len = 0;
  void flush() {
    if (len) server.sendContent(buf, len);
    len = 0;
  }
  void add(const char* s) {
    for (; *s; ++s) {
      if (len == sizeof(buf)) flush();
      buf[len++] = *s;
    }
  }
  // Names hold only letters, digits, spaces and - . ' _ (cleanText), but quote
  // anything a spreadsheet could misread, to be safe.
  void field(const char* s) {
    if (!strpbrk(s, ",\"\r\n")) {
      add(s);
      return;
    }
    add("\"");
    for (; *s; ++s) {
      const char c[3] = {*s, (char)(*s == '"' ? '"' : 0), 0};
      add(c);
    }
    add("\"");
  }
};

void fmtSecs(char* out, size_t n, uint32_t ms) {  // as on the clock: hundredths, not rounded
  snprintf(out, n, "%lu.%02lu", (unsigned long)(ms / 1000), (unsigned long)(ms % 1000 / 10));
}

// Local date and time of day for a moment, given the zone in minutes.
void fmtLocal(char* date, char* tod, int64_t epoch, int32_t zoneMin) {
  const time_t lt = (time_t)(epoch + (int64_t)zoneMin * 60);
  struct tm tm;
  gmtime_r(&lt, &tm);
  strftime(date, 11, "%Y-%m-%d", &tm);
  if (tod) strftime(tod, 9, "%H:%M:%S", &tm);
}

void handleCsv() {
  // ?z= is the downloading tablet's zone: for the file name, and for runs saved
  // before runs kept their own (each run keeps the zone of the tablet in use then).
  int32_t zone = tzKnown ? tzMin : 0;
  if (server.hasArg("z")) {
    const long z = server.arg("z").toInt();
    if (z >= -840 && z <= 840) zone = (int32_t)z;
  }
  char name[48] = "gate-results.csv", date[11], tod[9], b[24];
  if (epochBase) {
    fmtLocal(date, nullptr, epochBase + nowUs() / 1000000, zone);
    snprintf(name, sizeof(name), "gate-results-%s.csv", date);
  }
  char disp[80];
  snprintf(disp, sizeof(disp), "attachment; filename=\"%s\"", name);
  server.sendHeader("Content-Disposition", disp);
  server.sendHeader("Cache-Control", "no-store");
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/csv; charset=utf-8", "");

  CsvOut o;
  o.add("\xEF\xBB\xBF");  // marks the file as UTF-8 for Excel
  o.add("Date,Time of day,Runner,Course,Seconds,Split 1,Split 2,Split 3,Note\r\n");
  for (size_t i = rec.count(); i-- > 0;) {  // oldest first
    const RunRec& r = rec.run(i);
    if (r.epoch) {
      fmtLocal(date, tod, r.epoch, (r.flags & RF_TZ) ? (int32_t)r.tzq * 15 : zone);
      o.add(date);
      o.add(",");
      o.add(tod);
    } else {
      o.add(",");
    }
    o.add(",");
    o.field(r.name[0] ? r.name : "Guest");
    o.add(",");
    o.field(r.course);
    o.add(",");
    fmtSecs(b, sizeof(b), r.ms);
    o.add(b);
    for (int k = 0; k < 3; ++k) {
      o.add(",");
      if (r.split[k]) {
        fmtSecs(b, sizeof(b), r.split[k]);
        o.add(b);
      }
    }
    o.add((r.flags & RF_PB) ? ",New best\r\n" : ((r.flags & RF_FIRST) ? ",First time\r\n" : ",\r\n"));
  }

  // Best times, by course, fastest first.
  uint8_t order[MAX_BESTS];
  const size_t nb = rec.bestCount();
  for (size_t i = 0; i < nb; ++i) order[i] = (uint8_t)i;
  for (size_t i = 1; i < nb; ++i) {  // insertion sort: at most MAX_BESTS entries
    const uint8_t v = order[i];
    size_t k = i;
    for (; k > 0; --k) {
      const BestRec& a = rec.best(order[k - 1]);
      const BestRec& c = rec.best(v);
      const int cc = strcmp(a.course, c.course);
      if (cc < 0 || (cc == 0 && a.ms <= c.ms)) break;
      order[k] = order[k - 1];
    }
    order[k] = v;
  }
  o.add("\r\nBest times\r\nRunner,Course,Seconds\r\n");
  for (size_t i = 0; i < nb; ++i) {
    const BestRec& br = rec.best(order[i]);
    o.field(br.name);
    o.add(",");
    o.field(br.course);
    o.add(",");
    fmtSecs(b, sizeof(b), br.ms);
    o.add(b);
    o.add("\r\n");
  }
  o.flush();
  server.sendContent("", 0);  // the end of the file
}

int findName(const char* n) {
  for (uint8_t i = 0; i < nNames; ++i)
    if (strcmp(names[i], n) == 0) return i;
  return -1;
}

void handleAction() {
  const String x = server.arg("x");
  char txt[16];
  cleanText(server.arg("n").c_str(), txt, sizeof(txt));
  const long v = server.arg("v").toInt();
  const uint32_t gid = (uint32_t)strtoul(server.arg("g").c_str(), nullptr, 16);
  const int64_t t = nowUs();
  bool ok = true;

  if (x == "run") {  // choose who runs next ("" = guest)
    if (txt[0] && findName(txt) < 0) ok = false;
    else strcpy(runner, txt);
  } else if (x == "add") {
    if (!txt[0]) ok = false;
    else {
      if (findName(txt) < 0) {
        if (nNames >= MAX_RUNNERS) ok = false;
        else strcpy(names[nNames++], txt);
      }
      if (ok) strcpy(runner, txt);
    }
  } else if (x == "del") {
    const int i = findName(txt);
    if (i < 0) ok = false;
    else {
      memmove(names[i], names[i + 1], (size_t)(nNames - i - 1) * sizeof(names[0]));
      memset(names[--nNames], 0, sizeof(names[0]));
      if (strcmp(runner, txt) == 0) runner[0] = 0;
    }
  } else if (x == "course") {
    char c[12];
    cleanText(server.arg("n").c_str(), c, sizeof(c));
    if (!c[0]) ok = false;
    else strcpy(course, c);
  } else if (x == "cancel") {
    onTimer(timer.cancel(), t);
  } else if (x == "one") {
    timer.setOneGate(v != 0);
    beaconNow = true;
  } else if (x == "max") {
    if (v < 10 || v > 3600) ok = false;
    else {
      maxRunS = (uint16_t)v;
      timer.setMaxRunMs((uint32_t)maxRunS * 1000);
    }
  } else if (x == "range") {
    if (v < LIDAR_MIN_RANGE_CM || v > LIDAR_MAX_RANGE_CM) ok = false;
    else if (gid == radio::nodeId()) {
      sensor::setRange((uint16_t)v);
      gprefs->putUShort("range", (uint16_t)v);
    } else if (Node* n = findNode(gid)) {
      n->wantRange = (uint16_t)v;
    } else ok = false;
  } else if (x == "role") {
    Node* n = findNode(gid);
    if (!n || v < ROLE_START || v > ROLE_SPLIT3) ok = false;
    else {
      // Swap with whichever gate has that job now.
      for (int i = 0; i < nNodes; ++i)
        if (&nodes[i] != n && effectiveRole(nodes[i]) == v) nodes[i].wantRole = (int8_t)effectiveRole(*n);
      n->wantRole = (int8_t)v;
    }
  } else if (x == "forget") {
    Node* n = findNode(gid);
    if (!n) ok = false;
    else {
      *n = nodes[--nNodes];
    }
  } else if (x == "clearruns") {
    rec.clearHistory();
    writeRunLog();
    ++resVer;
  } else if (x == "clearall") {
    rec.clearAll();
    lastFlags = 0;
    lastDelta = 0;
    writeRunLog();
    saveBests();
    ++resVer;
  } else {
    ok = false;
  }

  if (ok && x != "cancel" && x != "clearruns" && x != "clearall") saveSettings();
  server.sendHeader("Cache-Control", "no-store");
  server.send(ok ? 200 : 400, "text/plain", ok ? "ok" : "err");
}

void handleRoot() {
  server.sendHeader("Content-Encoding", "gzip");
  server.sendHeader("Cache-Control", "no-cache");
  server.send_P(200, "text/html", (const char*)PAGE_GZ, PAGE_GZ_LEN);
}

// Answer the "am I online?" checks tablets make, so they stay on this network
// quietly instead of complaining or switching back to the house Wi-Fi.
void setupCaptiveChecks() {
  server.on("/generate_204", []() { server.send(204); });
  server.on("/gen_204", []() { server.send(204); });
  auto apple = []() {
    server.send(200, "text/html", "<HTML><HEAD><TITLE>Success</TITLE></HEAD><BODY>Success</BODY></HTML>");
  };
  server.on("/hotspot-detect.html", apple);
  server.on("/library/test/success.html", apple);
  server.on("/connecttest.txt", []() { server.send(200, "text/plain", "Microsoft Connect Test"); });
  server.on("/ncsi.txt", []() { server.send(200, "text/plain", "Microsoft NCSI"); });
  // Older Kindle Fire tablets check this page for this exact code.
  server.on("/kindle-wifi/wifistub.html", []() {
    server.send(200, "text/html",
                "<html><head><title>Wifistub</title></head><body><h1>81ce4465-7167-4dcb-835b-dcc9e44c112a</h1></body></html>");
  });
  server.onNotFound([]() { server.send(404, "text/plain", "Open http://192.168.4.1"); });
}

void printStatus(int64_t t) {
  lastPrintUs = t;
  Serial.printf("FINISH %06lX  beam: %s  sees %u cm (amp %u)  range %u cm  lidar %s  clock %s  tablets %d\n",
                (unsigned long)radio::nodeId(), sensor::blocked() ? "BLOCKED" : "clear",
                sensor::distCm(), sensor::amp(), sensor::range(), sensor::lidarOk() ? "ok" : "NO DATA",
                timer.state() == RunTimer::RUNNING ? "running" : (timer.state() == RunTimer::DONE ? "done" : "ready"),
                WiFi.softAPgetStationNum());
  for (int i = 0; i < nNodes; ++i) {
    const Node& n = nodes[i];
    Serial.printf("  %-8s %06lX  %s  beam: %s  sees %u cm  range %u cm\n", roleName(effectiveRole(n)),
                  (unsigned long)n.id, online(n, t) ? "online " : "OFFLINE", (n.flags & SF_BLOCKED) ? "BLOCKED" : "clear",
                  n.dist, n.wantRange ? n.wantRange : n.range);
  }
}

}  // namespace

void hub::begin(Preferences* gatePrefs, uint16_t rangeCm) {
  gprefs = gatePrefs;
  // Start the change counters somewhere random, so a tablet left open across a
  // restart can't mistake new settings or results for the ones it already has.
  cfgVer = (uint16_t)(1 + esp_random() % 30000);
  resVer = (uint16_t)(1 + esp_random() % 30000);
  hp.begin("hub", false);
  loadSettings();
  fsOk = LittleFS.begin(true);
  if (!fsOk) Serial.println("No file system: records will be lost at power-off");
  loadRecords();

  if (!radio::begin(true)) Serial.println("ESP-NOW start FAILED");
  sensor::begin(rangeCm);

  dns.start(53, "*", WiFi.softAPIP());
  server.on("/", handleRoot);
  server.on("/index.html", handleRoot);
  server.on("/s", handleState);
  server.on("/c", handleConfig);
  server.on("/r", handleRuns);
  server.on("/results.csv", handleCsv);
  server.on("/a", handleAction);
  setupCaptiveChecks();
  server.begin();

  Serial.printf("\nFINISH gate %06lX. Wi-Fi \"%s\", password \"%s\", page http://%s\n",
                (unsigned long)radio::nodeId(), WIFI_NAME, WIFI_PASSWORD,
                WiFi.softAPIP().toString().c_str());
}

void hub::loop() {
  dns.processNextRequest();
  server.handleClient();

  int64_t t = nowUs();
  int64_t breakUs;
  while (sensor::popBreak(&breakUs))
    if (!holdStarts(t)) onTimer(timer.onBreak(ROLE_FINISH, breakUs, t), t);
  handleRadio(t);
  onTimer(timer.update(t), t);

  t = nowUs();
  if (beaconNow || t - lastBeaconUs >= kBeaconUs) sendBeacon(t);
  if (t - lastSyncUs >= kSyncUs) syncConfigs(t);
  if (t - lastPrintUs >= 1000000) printStatus(t);
  ledShow(LedMode::Hub, sensor::blocked(), sensor::lidarOk(), t);
  delay(1);
}
