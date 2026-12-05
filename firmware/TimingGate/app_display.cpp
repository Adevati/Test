// DISPLAY / BASE UNIT firmware: drives the P10 LED panels, runs the timer,
// reads its own wired TF-Luna (UART2), its aux input (GPIO25), and listens to
// any wireless gate heads.
//
// START/STOP button : short = manual start / stop (COUNT / SOLO: begin the countdown)
//                     hold 1.5 s = reset / cancel the run
// MODE button       : short = next mode (one-gate kit: COUNT, SOLO, LAP;
//                     full kit: GATE, LAP, PAD, COUNT, SOLO)
//                     hold 1.5 s = next brightness (100/60/35/15 %)
// Both, hold 3 s    : setup screen (live sensor distance). In setup:
//                     START hold 1.5 s = teach the wired sensor, START short = exit,
//                     one-gate kit: MODE short = SOLO countdown length;
//                     full kit: MODE short = wired sensor START/FINISH,
//                               MODE hold = SOLO countdown length.
// One-gate kit: the aux input is a second START/STOP button (e.g. a remote).
#include "config.h"
#if BUILD_DISPLAY_UNIT

#include <Arduino.h>
#include <Preferences.h>
#include <esp_timer.h>
#include <stdio.h>
#include <string.h>

#include "app.h"
#include "gfx.h"
#include "inputs.h"
#include "p10_display.h"
#include "pattern.h"
#include "pins.h"
#include "protocol.h"
#include "race.h"
#include "radio.h"
#include "tfluna.h"

namespace {

constexpr int64_t kByteUs = 87;
constexpr int64_t kBeaconUs = 500000;
constexpr int64_t kNodeTimeoutUs = 2000000;
constexpr int64_t kLocalTimeoutUs = 500000;
constexpr int64_t kRenderUs = 40000;
constexpr int64_t kComboUs = 3000000;
constexpr int64_t kOverlayUs = 1500000;
constexpr int64_t kTeachWaitUs = 3000000;
constexpr int64_t kTeachMeasureUs = 1000000;
constexpr int64_t kMaxEventAgeUs = 3000000;
constexpr uint8_t kBright[] = {100, 60, 35, 15};
constexpr uint8_t kSoloS[] = {10, 15, 20, 30, 45, 60};
constexpr size_t kMaxNodes = 6;
constexpr size_t kTeachMax = 300;

struct Node {
  bool used;
  uint32_t id;
  uint8_t role;
  uint8_t flags;
  uint16_t dist;
  uint16_t range;
  int64_t lastSeenUs;
  uint16_t seen[8];  // recent event sequence numbers (duplicate filter)
  uint8_t seenIdx;
};

struct Overlay {
  char line1[12];
  char line2[12];
  bool big;  // true: line1 in 2x text; false: two lines of 1x text
  int64_t untilUs;
};

P10Display panel;
FrameBuffer fb;
RaceTimer race(RaceTiming{MIN_RUN_MS, MIN_LAP_MS, REARM_DELAY_MS, PAD_MIN_HOLD_MS,
                          COUNTDOWN_STEP_MS, (uint32_t)MAX_RUN_MINUTES * 60000u, 3000});
PatternPlayer buzzer;
Button btnStart(1500), btnMode(1500);
EdgeInput aux(AUX_DEBOUNCE_MS * 1000);
TfParser parser;
GateDetector localDet;
Preferences prefs;
Node nodes[kMaxNodes];
Overlay overlay = {};

uint8_t localRole = ROLE_FINISH;
uint8_t brightIdx = 0;
int64_t lastLocalFrameUs = -10000000;
int64_t lastBeaconUs = 0, lastRenderUs = 0;
int64_t lastDoneAt = 0;
bool setupScreen = false;
bool comboActive = false, comboFired = false;
int64_t comboSinceUs = 0;

enum class Teach { Idle, Wait, Measure } teach = Teach::Idle;
int64_t teachUs = 0;
uint16_t teachSamples[kTeachMax];
size_t teachN = 0;

int64_t nowUs() { return esp_timer_get_time(); }

// distances are measured in cm; the setup screen can show inches
unsigned toUnits(unsigned cm) { return DISPLAY_INCHES ? (cm * 100 + 127) / 254 : cm; }

// ---------------------------------------------------------------- sound ----
void playSound(Sound s, int64_t t) {
  static const uint16_t kChirp[] = {25};
  static const uint16_t kClick[] = {15};
  static const uint16_t kStart[] = {150};
  static const uint16_t kFinish[] = {120, 80, 120};
  static const uint16_t kBest[] = {100, 60, 100, 60, 350};
  static const uint16_t kTick[] = {180};
  static const uint16_t kGo[] = {700};
  static const uint16_t kFault[] = {1200};
  static const uint16_t kCancel[] = {60, 60, 60, 60, 60};
  switch (s) {
    case SND_CHIRP: buzzer.play(kChirp, 1, t); break;
    case SND_CLICK: buzzer.play(kClick, 1, t); break;
    case SND_START: buzzer.play(kStart, 1, t); break;
    case SND_FINISH: buzzer.play(kFinish, 3, t); break;
    case SND_BEST: buzzer.play(kBest, 5, t); break;
    case SND_TICK: buzzer.play(kTick, 1, t); break;
    case SND_GO: buzzer.play(kGo, 1, t); break;
    case SND_FAULT: buzzer.play(kFault, 1, t); break;
    case SND_CANCEL: buzzer.play(kCancel, 5, t); break;
    default: break;
  }
}

void showOverlay(const char* l1, const char* l2, bool big, int64_t t) {
  strncpy(overlay.line1, l1, sizeof(overlay.line1) - 1);
  overlay.line1[sizeof(overlay.line1) - 1] = 0;
  strncpy(overlay.line2, l2 ? l2 : "", sizeof(overlay.line2) - 1);
  overlay.line2[sizeof(overlay.line2) - 1] = 0;
  overlay.big = big;
  overlay.untilUs = t + kOverlayUs;
}

void logResultIfNew() {
  if (race.state() == RaceState::Done && race.doneAtUs() != lastDoneAt) {
    lastDoneAt = race.doneAtUs();
    const uint32_t ms = race.resultMs();
    Serial.printf("RUN %lu  mode=%s  time=%lu.%03lu s  best=%lu.%03lu s\n",
                  (unsigned long)race.runCount(), RaceTimer::modeName(race.mode()),
                  (unsigned long)(ms / 1000), (unsigned long)(ms % 1000),
                  (unsigned long)(race.bestMs() / 1000), (unsigned long)(race.bestMs() % 1000));
  }
}

void handleTrigger(const Trigger& tr, int64_t t) {
  playSound(race.onTrigger(tr, t), t);
  logResultIfNew();
}

// ---------------------------------------------------------------- nodes ----
Node* findNode(uint32_t id) {
  for (Node& n : nodes)
    if (n.used && n.id == id) return &n;
  Node* slot = &nodes[0];  // reuse the stalest slot
  for (Node& n : nodes) {
    if (!n.used) { slot = &n; break; }
    if (n.lastSeenUs < slot->lastSeenUs) slot = &n;
  }
  memset(slot, 0, sizeof(Node));
  slot->used = true;
  slot->id = id;
  return slot;
}

bool seenBefore(Node* n, uint16_t seq) {
  for (uint16_t s : n->seen)
    if (s == seq && seq != 0) return true;
  n->seen[n->seenIdx] = seq;
  n->seenIdx = (n->seenIdx + 1) % 8;
  return false;
}

void handlePacket(const RxItem& it, int64_t t) {
  const Packet& p = it.pkt;
  if (p.type != MSG_STATUS && p.type != MSG_EVENT) return;
  Node* n = findNode(p.nodeId);
  n->role = p.role;
  n->lastSeenUs = it.rxUs;
  if (p.type == MSG_STATUS) {
    n->flags = p.flags;
    n->dist = p.distCm;
    n->range = p.rangeCm;
    return;
  }
  Packet ack;  // acknowledge every copy so the gate stops resending
  radio::prepare(ack, MSG_ACK);
  ack.nodeId = p.nodeId;
  ack.seq = p.seq;
  radio::send(ack);
  if (seenBefore(n, p.seq) || p.ageUs > kMaxEventAgeUs) return;
  const Trigger tr{it.rxUs - (int64_t)p.ageUs - RADIO_LATENCY_US, p.role, p.event};
  handleTrigger(tr, t);
}

// Status of whatever covers a role: 0 nothing, 1 ok, 2 blocked, 3 no LiDAR data
int roleStatus(uint8_t role, int64_t t, uint16_t* dist, bool* isLocal) {
  *isLocal = false;
  *dist = 0;
  if (localRole == role && t - lastLocalFrameUs < kLocalTimeoutUs) {
    *isLocal = true;
    *dist = localDet.lastValidDist();
    return localDet.blocked() ? 2 : 1;
  }
  const Node* best = nullptr;
  for (const Node& n : nodes)
    if (n.used && n.role == role && t - n.lastSeenUs < kNodeTimeoutUs &&
        (!best || n.lastSeenUs > best->lastSeenUs))
      best = &n;
  if (!best) return 0;
  *dist = best->dist;
  if (!(best->flags & SF_LIDAR_OK)) return 3;
  return (best->flags & SF_BLOCKED) ? 2 : 1;
}

// ---------------------------------------------------------- local sensor ---
void finishTeach(int64_t t) {
  uint16_t range = LIDAR_DEFAULT_RANGE_CM;
  const bool ok = teachN >= 10;
  if (ok) {
    const uint32_t r = (uint32_t)medianU16(teachSamples, teachN) + LIDAR_TEACH_MARGIN_CM;
    range = (uint16_t)(r < 30 ? 30 : (r > 800 ? 800 : r));
  }
  localDet.setRange(range);
  prefs.putUShort("range", range);
  teach = Teach::Idle;
  char buf[12];
  snprintf(buf, sizeof(buf), DISPLAY_INCHES ? "%u IN" : "%uCM", toUnits(range));
  showOverlay(ok ? "RANGE" : "DEFAULT", buf, false, t);
  overlay.untilUs = t + 3000000;
  playSound(ok ? SND_FINISH : SND_FAULT, t);
}

void pollLocalLidar() {
  const int64_t t = nowUs();
  int n = Serial2.available();
  while (n-- > 0) {
    const int b = Serial2.read();
    if (b < 0) break;
    TfFrame f;
    if (!parser.push((uint8_t)b, &f)) continue;
    const int64_t frameUs = t - (int64_t)n * kByteUs;
    lastLocalFrameUs = t;
    int64_t breakUs;
    if (localDet.addSample(frameUs, f.dist, f.amp, &breakUs) && teach == Teach::Idle)
      handleTrigger(Trigger{breakUs, localRole, EV_BEAM}, t);
    if (teach == Teach::Measure && teachN < kTeachMax && f.amp >= LIDAR_MIN_AMP &&
        f.amp != 0xFFFF && f.dist > 0)
      teachSamples[teachN++] = f.dist;
  }
}

// --------------------------------------------------------------- render ----
// Small status letter on the READY screen:
//   S / F steady = that gate is there and clear, blinking = beam blocked,
//   '-' = nothing heard for that role, '!' = gate heard but its LiDAR is silent
void drawStatusLetter(int x, int y, uint8_t role, char letter, int64_t t) {
  uint16_t dist;
  bool local;
  const int st = roleStatus(role, t, &dist, &local);
  const bool blinkOff = (t / 250000) % 2 == 1;
  char s[2] = {letter, 0};
  if (st == 0) s[0] = '-';
  else if (st == 3) s[0] = '!';
  else if (st == 2 && blinkOff) s[0] = ' ';
  gfx::drawSmallText(fb, x, y, s, 1);
}

// One setup-screen line: letter, '*' if it is the wired sensor, distance, state
void drawSensorLine(int y, uint8_t role, char letter, int64_t t) {
  uint16_t dist;
  bool local;
  const int st = roleStatus(role, t, &dist, &local);
  static const char* kState[] = {"--", "OK", "BK", "ER"};
  char d[6];
  const unsigned v = toUnits(dist);
  if (st == 0 || st == 3 || dist == 0) snprintf(d, sizeof(d), "---");
  else snprintf(d, sizeof(d), "%3u", v > 999 ? 999 : v);
  char line[16];
  snprintf(line, sizeof(line), "%c%c%s %s", letter, local ? '*' : ' ', d, kState[st]);
  gfx::drawSmallText(fb, 1, y, line, 1);
}

void renderSetup(int64_t t) {
#if ONE_GATE_KIT
  drawSensorLine(0, ROLE_FINISH, 'F', t);
  char line[16];
  snprintf(line, sizeof(line), "SOLO %dS", race.soloSeconds());
  gfx::drawSmallText(fb, 1, 9, line, 1);
#else
  drawSensorLine(0, ROLE_START, 'S', t);
  drawSensorLine(9, ROLE_FINISH, 'F', t);
#endif
}

void render(int64_t t) {
  fb.clear();
  char buf[16];

  if (teach != Teach::Idle) {
    if (teach == Teach::Wait) {
      snprintf(buf, sizeof(buf), "%d", (int)((kTeachWaitUs - (t - teachUs)) / 1000000) + 1);
      gfx::drawSmallTextCentered(fb, 0, "STEP OUT", 1);
      gfx::drawSmallTextCentered(fb, 9, buf, 1);
    } else {
      gfx::drawSmallTextCentered(fb, 4, "MEASURE", 1);
    }
  } else if (t < overlay.untilUs) {
    if (overlay.big) {
      gfx::drawSmallTextCentered(fb, 1, overlay.line1, 2);
    } else {
      gfx::drawSmallTextCentered(fb, 0, overlay.line1, 1);
      gfx::drawSmallTextCentered(fb, 9, overlay.line2, 1);
    }
  } else if (setupScreen) {
    renderSetup(t);
  } else {
    switch (race.state()) {
      case RaceState::Ready:
        // top-left: mode tag; bottom-left: start/finish gate status letters
        gfx::drawSmallText(fb, 0, 0, RaceTimer::modeTag(race.mode()), 1);
#if ONE_GATE_KIT
        drawStatusLetter(0, 9, ROLE_FINISH, 'F', t);
#else
        drawStatusLetter(0, 9, ROLE_START, 'S', t);
        drawStatusLetter(12, 9, ROLE_FINISH, 'F', t);
#endif
        gfx::formatFinal(buf, sizeof(buf), 0);
        gfx::drawBigTextRight(fb, FrameBuffer::kWidth - 1, buf);
        break;
      case RaceState::Set:
        gfx::drawSmallTextCentered(fb, 1, "SET", 2);
        break;
      case RaceState::Countdown: {
        const int v = race.countdownValue(t);
        if (v == 0) {
          gfx::drawSmallTextCentered(fb, 1, "SET", 2);
        } else {
          snprintf(buf, sizeof(buf), "%d", v);
          gfx::drawBigTextCentered(fb, buf);
        }
        break;
      }
      case RaceState::Running: {
        const uint32_t ms = race.elapsedMs(t);
        if ((race.mode() == Mode::Countdown || race.mode() == Mode::Solo) && ms < 600) {
          gfx::drawSmallTextCentered(fb, 1, "GO", 2);
        } else {
          gfx::formatRunning(buf, sizeof(buf), ms);
          gfx::drawBigTextRight(fb, FrameBuffer::kWidth - 1, buf);
        }
        break;
      }
      case RaceState::Done: {
        const int64_t since = t - race.doneAtUs();
        const bool visible = since > 2000000 || (since / 250000) % 2 == 0;  // blink 2 s
        if (visible) {
          gfx::formatFinal(buf, sizeof(buf), race.resultMs());
          gfx::drawBigTextRight(fb, FrameBuffer::kWidth - 1, buf);
        }
        break;
      }
      case RaceState::FalseStart:
        if ((t / 300000) % 2 == 0) gfx::drawSmallTextCentered(fb, 1, "FALSE", 2);
        break;
    }
  }
  panel.show(fb);
}

// -------------------------------------------------------------- buttons ----
void showModeOverlay(Mode m, int64_t t) {
  if (m == Mode::Solo) {
    char buf[12];
    snprintf(buf, sizeof(buf), "%d SEC", race.soloSeconds());
    showOverlay("SOLO", buf, false, t);
  } else {
    showOverlay(RaceTimer::modeName(m), nullptr, true, t);
  }
}

void nextMode(int64_t t) {
  const Mode m = RaceTimer::nextMode(race.mode(), ONE_GATE_KIT);
  race.setMode(m);
  prefs.putUChar("mode", (uint8_t)m);
  showModeOverlay(m, t);
  playSound(SND_CLICK, t);
}

void nextSoloTime(int64_t t) {
  int next = kSoloS[0];
  for (uint8_t s : kSoloS)
    if (s > race.soloSeconds()) { next = s; break; }
  race.setSoloSeconds(next);
  prefs.putUChar("solo", (uint8_t)next);
#if !ONE_GATE_KIT
  showModeOverlay(Mode::Solo, t);  // the one-gate setup screen shows it already
#endif
  playSound(SND_CLICK, t);
}

// START/STOP short press (also the one-gate kit's aux input / remote)
void startStopPressed(int64_t t) {
  // a fresh random SET hold for the countdown this press may begin
  race.setGoHoldMs(GO_HOLD_MAX_MS > GO_HOLD_MIN_MS
                       ? (uint32_t)random(GO_HOLD_MIN_MS, GO_HOLD_MAX_MS + 1)
                       : (uint32_t)GO_HOLD_MIN_MS);
  playSound(race.onButton(t), t);
  logResultIfNew();
}

void nextBrightness(int64_t t) {
  brightIdx = (brightIdx + 1) % sizeof(kBright);
  panel.setBrightness(kBright[brightIdx]);
  prefs.putUChar("bright", brightIdx);
  char buf[8];
  snprintf(buf, sizeof(buf), "%u%%", kBright[brightIdx]);
  showOverlay("BRIGHT", buf, false, t);
  playSound(SND_CLICK, t);
}

void handleButtons(int64_t t) {
  Button::Event es = btnStart.update(t, digitalRead(PIN_BTN_START) == LOW);
  Button::Event em = btnMode.update(t, digitalRead(PIN_BTN_MODE) == LOW);

  if (btnStart.down() && btnMode.down()) {
    if (!comboActive) {
      comboActive = true;
      comboFired = false;
      comboSinceUs = t;
      btnStart.suppress();
      btnMode.suppress();
    } else if (!comboFired && t - comboSinceUs >= kComboUs) {
      comboFired = true;
      setupScreen = !setupScreen;
      overlay.untilUs = 0;
      playSound(SND_CLICK, t);
    }
    return;
  }
  if (comboActive) {
    if (!btnStart.down() && !btnMode.down()) comboActive = false;
    return;
  }

  if (setupScreen) {
    if (es == Button::SHORT) {
      setupScreen = false;
      playSound(SND_CLICK, t);
    } else if (es == Button::LONG) {
      teach = Teach::Wait;
      teachUs = t;
      playSound(SND_CLICK, t);
    }
#if ONE_GATE_KIT
    if (em == Button::SHORT) nextSoloTime(t);
#else
    if (em == Button::SHORT) {
      localRole = localRole == ROLE_START ? ROLE_FINISH : ROLE_START;
      prefs.putUChar("role", localRole);
      playSound(SND_CLICK, t);
    } else if (em == Button::LONG) {
      nextSoloTime(t);
    }
#endif
    return;
  }

  if (es == Button::SHORT) {
    startStopPressed(t);
  } else if (es == Button::LONG) {
    race.reset();
    playSound(SND_CANCEL, t);
  }

  const RaceState st = race.state();
  const bool busy = st == RaceState::Running || st == RaceState::Countdown || st == RaceState::Set;
  if (em == Button::SHORT && !busy) nextMode(t);
  else if (em == Button::LONG) nextBrightness(t);
}

}  // namespace

// ================================================================ setup ====
void appSetup() {
  Serial.begin(115200);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, BUZZER_ACTIVE_LOW ? HIGH : LOW);
  pinMode(PIN_ONBOARD_LED, OUTPUT);
  pinMode(PIN_BTN_START, INPUT_PULLUP);
  pinMode(PIN_BTN_MODE, INPUT_PULLUP);
  pinMode(PIN_AUX, INPUT_PULLUP);

  prefs.begin("display", false);
  const Mode first = RaceTimer::firstMode(ONE_GATE_KIT);
  const uint8_t savedMode = prefs.getUChar("mode", (uint8_t)first);
  const bool savedOk = savedMode < (uint8_t)Mode::Count && RaceTimer::modeAllowed((Mode)savedMode, ONE_GATE_KIT);
  race.setMode(savedOk ? (Mode)savedMode : first);
  race.setSoloSeconds(prefs.getUChar("solo", SOLO_DEFAULT_S));
  race.setGoOffsetUs((int64_t)BEEP_DISTANCE_FT * 1000000 / 1125);  // speed of sound ~1125 ft/s
  brightIdx = prefs.getUChar("bright", 0) % sizeof(kBright);
#if ONE_GATE_KIT
  localRole = ROLE_FINISH;  // the wired sensor is the finish line
#else
  localRole = prefs.getUChar("role", ROLE_FINISH) == ROLE_START ? ROLE_START : ROLE_FINISH;
#endif
  localDet.configure(prefs.getUShort("range", LIDAR_DEFAULT_RANGE_CM), LIDAR_MIN_AMP,
                     LIDAR_BLOCK_FRAMES, LIDAR_CLEAR_FRAMES, LIDAR_LATENCY_US);

  panel.begin();
  panel.setBrightness(brightIdx == 0 ? DEFAULT_BRIGHTNESS : kBright[brightIdx]);

  // Panel order test: "P1" must be on the LEFT panel, "P2" on the right.
  fb.clear();
  for (int p = 0; p < PANELS_WIDE; ++p) {
    char label[4];
    snprintf(label, sizeof(label), "P%d", p + 1);
    gfx::drawSmallText(fb, p * 32 + 5, 1, label, 2);
  }
  panel.show(fb);

  Serial2.setRxBufferSize(1024);
  Serial2.begin(115200, SERIAL_8N1, PIN_LIDAR_RX, PIN_LIDAR_TX);
  delay(400);
  uint8_t cmd[8];
  Serial2.write(cmd, tfCmdSetFrameRate(cmd, LIDAR_FRAME_RATE_HZ));

  if (!radio::begin()) Serial.println("ESP-NOW init FAILED");
  Serial.printf("\nDisplay unit %08lX  kit=%s  mode=%s  solo=%ds  wired sensor=%s\n",
                (unsigned long)radio::nodeId(), ONE_GATE_KIT ? "one-gate" : "full",
                RaceTimer::modeName(race.mode()), race.soloSeconds(),
                localRole == ROLE_START ? "START" : "FINISH");
  delay(1100);
  const int64_t t = nowUs();
  showModeOverlay(race.mode(), t);
  playSound(SND_CLICK, t);
}

// ================================================================= loop ====
void appLoop() {
  pollLocalLidar();
  const int64_t t = nowUs();

  RxItem it;
  while (radio::receive(&it)) handlePacket(it, t);

  int64_t edgeUs;
  const bool auxLow = digitalRead(PIN_AUX) == LOW;
  const int a = aux.update(t, AUX_ACTIVE_LOW ? auxLow : !auxLow, &edgeUs);
#if ONE_GATE_KIT
  if (a > 0 && !setupScreen) startStopPressed(t);  // remote / second START/STOP button
#else
  if (a != 0) handleTrigger(Trigger{edgeUs, localRole, (uint8_t)(a > 0 ? EV_AUX_PRESS : EV_AUX_RELEASE)}, t);
#endif

  handleButtons(t);

  if (teach == Teach::Wait && t - teachUs >= kTeachWaitUs) {
    teach = Teach::Measure;
    teachUs = t;
    teachN = 0;
  } else if (teach == Teach::Measure && t - teachUs >= kTeachMeasureUs) {
    finishTeach(t);
  }

  const Sound rs = race.update(t);
  playSound(rs, t);
  logResultIfNew();
  // show countdown steps and GO the moment they happen, not at the next 40 ms frame
  if (rs == SND_GO || rs == SND_TICK) lastRenderUs = t - kRenderUs;
  digitalWrite(PIN_BUZZER, (buzzer.update(t) != (bool)BUZZER_ACTIVE_LOW) ? HIGH : LOW);

  if (t - lastBeaconUs >= kBeaconUs) {
    lastBeaconUs = t;
    Packet b;
    radio::prepare(b, MSG_BEACON);
    radio::send(b);
    digitalWrite(PIN_ONBOARD_LED, HIGH);  // heartbeat blip
  } else if (t - lastBeaconUs > 30000) {
    digitalWrite(PIN_ONBOARD_LED, LOW);
  }

  if (t - lastRenderUs >= kRenderUs) {
    lastRenderUs = t;
    render(t);
  }
  delay(1);
}

#endif  // BUILD_DISPLAY_UNIT
