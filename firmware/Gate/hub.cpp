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
const uint32_t kRecMagic = 0x52435447;
const uint16_t kRecVersion = 1;

struct RecHead {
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
int64_t epochBase = 0;  // tablet clock minus our uptime, in seconds (0 = unknown)
int64_t setupUntilUs = 0;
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
  if (hp.isKey("names") && hp.getBytesLength("names") == sizeof(names)) hp.getBytes("names", names, sizeof(names));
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

void saveRecords() {
  ++resVer;
  if (!fsOk) return;
  File f = LittleFS.open("/records.tmp", "w");
  if (!f) return;
  RecHead h = {kRecMagic, kRecVersion, rec.runCountRef(), rec.bestCountRef(), (uint16_t)sizeof(RunRec)};
  f.write((const uint8_t*)&h, sizeof(h));
  f.write((const uint8_t*)rec.runsData(), Records::runsBytes());
  f.write((const uint8_t*)rec.bestsData(), Records::bestsBytes());
  f.close();
  LittleFS.remove("/records.bin");
  LittleFS.rename("/records.tmp", "/records.bin");
}

void loadRecords() {
  if (!fsOk) return;
  File f = LittleFS.open("/records.bin", "r");
  if (!f) return;
  RecHead h;
  const size_t want = sizeof(h) + Records::runsBytes() + Records::bestsBytes();
  if (f.size() == want && f.read((uint8_t*)&h, sizeof(h)) == sizeof(h) && h.magic == kRecMagic &&
      h.version == kRecVersion && h.recSize == sizeof(RunRec)) {
    f.read((uint8_t*)rec.runsData(), Records::runsBytes());
    f.read((uint8_t*)rec.bestsData(), Records::bestsBytes());
    rec.runCountRef() = h.nRuns;
    rec.bestCountRef() = h.nBests;
    rec.fixup();
  }
  f.close();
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
      rr.ms = r.ms;
      for (int k = 0; k < 3; ++k) rr.split[k] = r.split[k];
      strncpy(rr.name, runner, sizeof(rr.name) - 1);
      strncpy(rr.course, course, sizeof(rr.course) - 1);
      lastFlags = rec.add(rr, &lastDelta);
      strncpy(lastName, runner, sizeof(lastName) - 1);
      lastName[sizeof(lastName) - 1] = 0;
      saveRecords();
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
      if (dedup.seen(p.nodeId, p.seq)) continue;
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
  if (server.hasArg("setup")) setupUntilUs = t + 3000000;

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

void handleRuns() {
  String j;
  j.reserve(200 + rec.count() * 70 + rec.bestCount() * 45);
  char b[96];
  snprintf(b, sizeof(b), "{\"rv\":%u,\"runs\":[", resVer);
  j += b;
  for (size_t i = 0; i < rec.count(); ++i) {
    const RunRec& r = rec.run(i);
    snprintf(b, sizeof(b), "%s[%lu,%lu,\"", i ? "," : "", (unsigned long)r.epoch, (unsigned long)r.ms);
    j += b;
    j += r.name;
    j += "\",\"";
    j += r.course;
    snprintf(b, sizeof(b), "\",%u,%lu,%lu,%lu]", r.flags, (unsigned long)r.split[0],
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
    saveRecords();
  } else if (x == "clearall") {
    rec.clearAll();
    lastFlags = 0;
    lastDelta = 0;
    saveRecords();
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
  while (sensor::popBreak(&breakUs)) onTimer(timer.onBreak(ROLE_FINISH, breakUs, t), t);
  handleRadio(t);
  onTimer(timer.update(t), t);

  t = nowUs();
  if (beaconNow || t - lastBeaconUs >= kBeaconUs) sendBeacon(t);
  if (t - lastSyncUs >= kSyncUs) syncConfigs(t);
  if (t - lastPrintUs >= 1000000) printStatus(t);
  ledShow(LedMode::Hub, sensor::blocked(), sensor::lidarOk(), t);
  delay(1);
}
