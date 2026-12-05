// GATE HEAD firmware: TF-Luna LiDAR + optional button/pad on the 3.5 mm jack.
// Detects beam breaks, time-stamps them, and radios them to the display unit
// (repeating until the display acknowledges).
//
// BOOT button (on the ESP32 board):
//   short press  -> toggle role START <-> FINISH (LED blinks 1x = START, 2x = FINISH)
//   hold 3 s     -> "teach" the lane width (see README)
//
// Status LED:
//   solid on            beam blocked
//   blip every 2 s      ready, linked to the display
//   slow blink (1 Hz)   ready, but no display heard
//   double blink        no data from the LiDAR (check wiring)
//   fast flicker        teach in progress
#include "config.h"
#if !BUILD_DISPLAY_UNIT

#include <Arduino.h>
#include <Preferences.h>
#include <esp_timer.h>

#include "app.h"
#include "inputs.h"
#include "pattern.h"
#include "pins.h"
#include "protocol.h"
#include "radio.h"
#include "tfluna.h"

namespace {

constexpr int64_t kByteUs = 87;                 // one UART byte at 115200 baud
constexpr int64_t kResendUs = 25000;            // resend unacknowledged events
constexpr int64_t kGiveUpUs = 3000000;          // ...for up to 3 s
constexpr int64_t kStatusUs = 200000;           // status packet 5x per second
constexpr int64_t kLinkTimeoutUs = 2000000;
constexpr int64_t kLidarTimeoutUs = 500000;
constexpr int64_t kTeachWaitUs = 3000000;       // time to step out of the beam
constexpr int64_t kTeachMeasureUs = 1000000;
constexpr size_t kMaxPending = 8;
constexpr size_t kTeachMax = 300;

struct PendingEvent {
  bool used;
  uint16_t seq;
  uint8_t kind;
  int64_t eventUs;
  int64_t firstSendUs;
  int64_t lastSendUs;
};

Preferences prefs;
TfParser parser;
GateDetector detector;
EdgeInput aux(AUX_DEBOUNCE_MS * 1000);
Button bootBtn(3000);
PatternPlayer ledPattern;
PendingEvent pending[kMaxPending];

uint8_t role = ROLE_START;
uint16_t nextSeq = 1;
int64_t lastFrameUs = -10000000;
int64_t lastLinkUs = -10000000;
int64_t lastStatusUs = 0;
int64_t lastPrintUs = 0;
uint16_t lastDist = 0, lastAmp = 0;

enum class Teach { Idle, Wait, Measure } teach = Teach::Idle;
int64_t teachUs = 0;
uint16_t teachSamples[kTeachMax];
size_t teachN = 0;

int64_t nowUs() { return esp_timer_get_time(); }

bool auxRaw() {
  const bool low = digitalRead(PIN_AUX) == LOW;
  return AUX_ACTIVE_LOW ? low : !low;
}

const char* roleName(uint8_t r) { return r == ROLE_FINISH ? "FINISH" : "START"; }

// n blinks, then a pause before the normal status display resumes.
void blinkCount(int n, int64_t t) {
  uint16_t steps[16];
  uint8_t k = 0;
  for (int i = 0; i < n && k + 2 <= 16; ++i) {
    steps[k++] = 200;                     // on
    steps[k++] = (i == n - 1) ? 800 : 250;  // off
  }
  ledPattern.play(steps, k, t);
}

void sendEvent(PendingEvent& e, int64_t t) {
  Packet p;
  radio::prepare(p, MSG_EVENT);
  p.role = role;
  p.event = e.kind;
  p.seq = e.seq;
  const int64_t age = t - e.eventUs;
  p.ageUs = age < 0 ? 0 : (uint32_t)age;
  radio::send(p);
  e.lastSendUs = t;
}

void queueEvent(uint8_t kind, int64_t eventUs) {
  const int64_t t = nowUs();
  PendingEvent* slot = nullptr;
  for (PendingEvent& e : pending)
    if (!e.used) { slot = &e; break; }
  if (!slot) {  // full: replace the oldest
    slot = &pending[0];
    for (PendingEvent& e : pending)
      if (e.firstSendUs < slot->firstSendUs) slot = &e;
  }
  slot->used = true;
  slot->seq = nextSeq++;
  slot->kind = kind;
  slot->eventUs = eventUs;
  slot->firstSendUs = t;
  sendEvent(*slot, t);
  Serial.printf("EVENT %s seq=%u kind=%u\n", roleName(role), slot->seq, kind);
}

void serviceEvents(int64_t t) {
  for (PendingEvent& e : pending) {
    if (!e.used) continue;
    if (t - e.firstSendUs > kGiveUpUs) {
      e.used = false;
      Serial.printf("EVENT seq=%u not acknowledged (display out of range?)\n", e.seq);
      continue;
    }
    if (t - e.lastSendUs >= kResendUs) sendEvent(e, t);
  }
}

void sendStatus(int64_t t) {
  Packet p;
  radio::prepare(p, MSG_STATUS);
  p.role = role;
  uint8_t f = 0;
  if (detector.blocked()) f |= SF_BLOCKED;
  if (aux.active()) f |= SF_AUX_DOWN;
  if (t - lastFrameUs < kLidarTimeoutUs) f |= SF_LIDAR_OK;
  if (t - lastLinkUs < kLinkTimeoutUs) f |= SF_LINKED;
  p.flags = f;
  p.distCm = detector.lastValidDist();
  p.rangeCm = detector.range();
  radio::send(p);
}

void handleRadio(int64_t t) {
  RxItem it;
  while (radio::receive(&it)) {
    const Packet& p = it.pkt;
    if (p.type == MSG_BEACON) {
      lastLinkUs = t;
    } else if (p.type == MSG_ACK && p.nodeId == radio::nodeId()) {
      lastLinkUs = t;
      for (PendingEvent& e : pending)
        if (e.used && e.seq == p.seq) e.used = false;
    }
  }
}

void finishTeach(int64_t t) {
  uint16_t range = LIDAR_DEFAULT_RANGE_CM;
  bool ok = teachN >= 10;
  if (ok) {
    const uint32_t r = (uint32_t)medianU16(teachSamples, teachN) + LIDAR_TEACH_MARGIN_CM;
    range = (uint16_t)(r < 30 ? 30 : (r > 800 ? 800 : r));
  }
  detector.setRange(range);
  prefs.putUShort("range", range);
  teach = Teach::Idle;
  Serial.printf("TEACH %s: range = %u cm\n", ok ? "ok" : "saw nothing, using default", range);
  static const uint16_t kOk[] = {80, 80, 80, 80, 80, 80, 80, 80, 80, 600};
  static const uint16_t kFail[] = {700, 300, 700, 600};
  if (ok) ledPattern.play(kOk, 10, t);
  else ledPattern.play(kFail, 4, t);
}

void pollLidar() {
  const int64_t t = nowUs();
  int n = Serial2.available();
  while (n-- > 0) {
    const int b = Serial2.read();
    if (b < 0) break;
    TfFrame f;
    if (!parser.push((uint8_t)b, &f)) continue;
    const int64_t frameUs = t - (int64_t)n * kByteUs;  // bytes still queued arrived later
    lastFrameUs = t;
    lastDist = f.dist;
    lastAmp = f.amp;
    int64_t breakUs;
    if (detector.addSample(frameUs, f.dist, f.amp, &breakUs) && teach == Teach::Idle)
      queueEvent(EV_BEAM, breakUs);
    if (teach == Teach::Measure && teachN < kTeachMax && f.amp >= LIDAR_MIN_AMP &&
        f.amp != 0xFFFF && f.dist > 0)
      teachSamples[teachN++] = f.dist;
  }
}

void updateLed(int64_t t) {
  bool on;
  if (ledPattern.busy()) {
    on = ledPattern.update(t);
  } else if (teach != Teach::Idle) {
    on = (t / 60000) % 2 == 0;
  } else if (t - lastFrameUs > kLidarTimeoutUs) {
    const int64_t ph = (t / 1000) % 1000;
    on = ph < 100 || (ph >= 200 && ph < 300);
  } else if (detector.blocked()) {
    on = true;
  } else if (t - lastLinkUs > kLinkTimeoutUs) {
    on = (t / 500000) % 2 == 0;
  } else {
    on = (t / 1000) % 2000 < 50;
  }
  digitalWrite(PIN_GATE_LED, on ? HIGH : LOW);
  digitalWrite(PIN_ONBOARD_LED, on ? HIGH : LOW);
}

}  // namespace

void appSetup() {
  setCpuFrequencyMhz(80);  // plenty for a gate head, saves battery
  Serial.begin(115200);
  pinMode(PIN_GATE_LED, OUTPUT);
  pinMode(PIN_ONBOARD_LED, OUTPUT);
  pinMode(PIN_AUX, INPUT_PULLUP);
  pinMode(PIN_BOOT_BTN, INPUT_PULLUP);

  prefs.begin("gate", false);
  role = prefs.getUChar("role", ROLE_START);
  const uint16_t range = prefs.getUShort("range", LIDAR_DEFAULT_RANGE_CM);
  detector.configure(range, LIDAR_MIN_AMP, LIDAR_BLOCK_FRAMES, LIDAR_CLEAR_FRAMES, LIDAR_LATENCY_US);

  Serial2.setRxBufferSize(1024);
  Serial2.begin(115200, SERIAL_8N1, PIN_LIDAR_RX, PIN_LIDAR_TX);
  delay(400);  // TF-Luna boot time
  uint8_t cmd[8];
  const size_t len = tfCmdSetFrameRate(cmd, LIDAR_FRAME_RATE_HZ);
  Serial2.write(cmd, len);

  if (!radio::begin()) Serial.println("ESP-NOW init FAILED");
  Serial.printf("\nGate head %08lX  role=%s  range=%u cm\n", (unsigned long)radio::nodeId(),
                roleName(role), range);
  blinkCount(role == ROLE_FINISH ? 2 : 1, nowUs());
}

void appLoop() {
  pollLidar();
  const int64_t t = nowUs();

  int64_t edgeUs;
  const int a = aux.update(t, auxRaw(), &edgeUs);
  if (a != 0 && teach == Teach::Idle) queueEvent(a > 0 ? EV_AUX_PRESS : EV_AUX_RELEASE, edgeUs);

  switch (bootBtn.update(t, digitalRead(PIN_BOOT_BTN) == LOW)) {
    case Button::SHORT:
      role = role == ROLE_START ? ROLE_FINISH : ROLE_START;
      prefs.putUChar("role", role);
      Serial.printf("Role -> %s\n", roleName(role));
      blinkCount(role == ROLE_FINISH ? 2 : 1, t);
      break;
    case Button::LONG:
      teach = Teach::Wait;
      teachUs = t;
      Serial.println("TEACH: step out of the beam; measuring in 3 s");
      break;
    default:
      break;
  }
  if (teach == Teach::Wait && t - teachUs >= kTeachWaitUs) {
    teach = Teach::Measure;
    teachUs = t;
    teachN = 0;
  } else if (teach == Teach::Measure && t - teachUs >= kTeachMeasureUs) {
    finishTeach(t);
  }

  handleRadio(t);
  serviceEvents(t);
  if (t - lastStatusUs >= kStatusUs) {
    lastStatusUs = t;
    sendStatus(t);
  }
  updateLed(t);

  if (t - lastPrintUs >= 250000) {  // live readout for setup (Serial Monitor, 115200)
    lastPrintUs = t;
    Serial.printf("dist=%4u cm  amp=%5u  %s  range=%u  role=%s  link=%s\n", lastDist, lastAmp,
                  detector.blocked() ? "BLOCKED" : "clear  ", detector.range(), roleName(role),
                  (t - lastLinkUs < kLinkTimeoutUs) ? "yes" : "NO");
  }
  delay(1);
}

#endif  // !BUILD_DISPLAY_UNIT
