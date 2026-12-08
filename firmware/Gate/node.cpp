#include "node.h"

#include <Arduino.h>
#include <esp_timer.h>

#include "config.h"
#include "core.h"
#include "led.h"
#include "protocol.h"
#include "radio.h"
#include "sensor.h"

namespace {

const int64_t kResendUs = 25000;      // resend an unconfirmed beam break every 25 ms
const int64_t kGiveUpUs = 3000000;    // ...for up to 3 s
const int64_t kStatusUs = 200000;     // status 5x per second
const int64_t kStatusSetupUs = 100000;  // 10x per second while the tablet's Setup is open
const int64_t kLinkTimeoutUs = 2000000;
const size_t kMaxPending = 8;

struct Pending {
  bool used;
  uint16_t seq;
  int64_t eventUs;
  int64_t firstSendUs;
  int64_t lastSendUs;
};

Preferences* prefs = nullptr;
uint8_t role = ROLE_NONE;
Pending pending[kMaxPending];
uint16_t nextSeq = 1;
int64_t lastLinkUs = -10000000;
int64_t lastStatusUs = 0;
int64_t lastPrintUs = 0;
bool setupMode = false;

int64_t nowUs() { return esp_timer_get_time(); }

void sendEvent(Pending& e, int64_t t) {
  Packet p;
  radio::prepare(p, MSG_EVENT);
  p.role = role;
  p.seq = e.seq;
  const int64_t age = t - e.eventUs;
  p.value = age < 0 ? 0 : (uint32_t)age;
  radio::send(p);
  e.lastSendUs = t;
}

void queueEvent(int64_t eventUs) {
  const int64_t t = nowUs();
  Pending* slot = nullptr;
  for (Pending& e : pending)
    if (!e.used) {
      slot = &e;
      break;
    }
  if (!slot) {  // full: replace the oldest
    slot = &pending[0];
    for (Pending& e : pending)
      if (e.firstSendUs < slot->firstSendUs) slot = &e;
  }
  slot->used = true;
  slot->seq = nextSeq++;
  if (nextSeq == 0) nextSeq = 1;
  slot->eventUs = eventUs;
  slot->firstSendUs = t;
  sendEvent(*slot, t);
  Serial.printf("BEAM BROKEN -> sent to the finish gate (event %u)\n", slot->seq);
}

void serviceEvents(int64_t t) {
  for (Pending& e : pending) {
    if (!e.used) continue;
    if (t - e.firstSendUs > kGiveUpUs) {
      e.used = false;
      Serial.printf("Event %u never confirmed: is the finish gate on and in range?\n", e.seq);
    } else if (t - e.lastSendUs >= kResendUs) {
      sendEvent(e, t);
    }
  }
}

void sendStatus(int64_t t) {
  Packet p;
  radio::prepare(p, MSG_STATUS);
  p.role = role;
  uint8_t f = 0;
  if (sensor::blocked()) f |= SF_BLOCKED;
  if (sensor::lidarOk()) f |= SF_LIDAR_OK;
  if (t - lastLinkUs < kLinkTimeoutUs) f |= SF_LINKED;
  p.flags = f;
  p.distCm = sensor::distCm();
  p.rangeCm = sensor::range();
  p.amp = sensor::amp();
  radio::send(p);
  lastStatusUs = t;
}

void handleRadio(int64_t t) {
  RxItem it;
  while (radio::receive(&it)) {
    const Packet& p = it.pkt;
    if (p.type == MSG_BEACON) {
      lastLinkUs = t;
      setupMode = p.flags & BF_SETUP;
    } else if (p.type == MSG_ACK && p.nodeId == radio::nodeId()) {
      lastLinkUs = t;
      for (Pending& e : pending)
        if (e.used && e.seq == p.seq) e.used = false;
    } else if (p.type == MSG_CONFIG && p.nodeId == radio::nodeId()) {
      lastLinkUs = t;
      if (p.role != role && p.role != ROLE_FINISH && p.role < ROLE_COUNT) {
        role = p.role;
        prefs->putUChar("role", role);
        Serial.printf("The finish gate made this the %s gate\n", roleName(role));
      }
      if (p.rangeCm && p.rangeCm != sensor::range()) {
        sensor::setRange(p.rangeCm);
        prefs->putUShort("range", sensor::range());
        Serial.printf("Range set to %u cm\n", sensor::range());
      }
      sendStatus(t);  // confirm straight away
    }
  }
}

}  // namespace

void node::begin(Preferences* gatePrefs, uint8_t r, uint16_t rangeCm, bool radioStarted) {
  prefs = gatePrefs;
  role = r;
  if (!radioStarted && !radio::begin(false)) Serial.println("ESP-NOW start FAILED");
  sensor::begin(rangeCm);
  Serial.printf("\n%s gate %06lX, range %u cm\n", roleName(role), (unsigned long)radio::nodeId(),
                rangeCm);
}

void node::loop() {
  int64_t t = nowUs();
  int64_t breakUs;
  while (sensor::popBreak(&breakUs))
    if (role >= ROLE_START && role <= ROLE_SPLIT3) queueEvent(breakUs);

  handleRadio(t);
  t = nowUs();
  serviceEvents(t);
  if (t - lastStatusUs >= (setupMode ? kStatusSetupUs : kStatusUs)) sendStatus(t);

  const bool linked = t - lastLinkUs < kLinkTimeoutUs;
  ledShow(linked ? LedMode::Linked : LedMode::Lost, sensor::blocked(), sensor::lidarOk(), t);

  if (t - lastPrintUs >= 500000) {  // live readout (Serial Monitor, 115200 baud)
    lastPrintUs = t;
    Serial.printf("%s %06lX  beam: %s  sees %u cm (amp %u)  range %u cm  lidar %s  finish gate %s\n",
                  roleName(role), (unsigned long)radio::nodeId(), sensor::blocked() ? "BLOCKED" : "clear",
                  sensor::distCm(), sensor::amp(), sensor::range(), sensor::lidarOk() ? "ok" : "NO DATA",
                  linked ? "heard" : "NOT HEARD");
  }
  delay(1);
}
