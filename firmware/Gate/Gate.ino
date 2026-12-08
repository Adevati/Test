// Gate Timer: one sketch for every gate (TF-Luna LiDAR + ESP32 dev board).
//
// Arduino IDE: board "ESP32 Dev Module", upload, done. Nothing to edit.
// Serial Monitor at 115200 baud shows what the gate sees.
//
// The first gate switched on becomes the FINISH gate (it makes the "GateTimer"
// Wi-Fi network; open http://192.168.4.1 on the tablet). Gates switched on
// after it become START, then SPLIT 1-3. Each gate remembers its job.
// Hold the BOOT button for 5 seconds to make a gate forget its job.
#include <Arduino.h>
#include <Preferences.h>
#include <esp_random.h>
#include <esp_timer.h>

#include "config.h"
#include "core.h"
#include "hub.h"
#include "led.h"
#include "node.h"
#include "protocol.h"
#include "radio.h"

namespace {
Preferences prefs;  // "gate": role, range
bool isHub = false;
int64_t bootDownUs = -1;

// Listens for a finish gate's beacon. Returns true if one is heard.
bool findFinishGate(uint32_t ms) {
  const int64_t end = esp_timer_get_time() + (int64_t)ms * 1000;
  while (esp_timer_get_time() < end) {
    RxItem it;
    while (radio::receive(&it))
      if (it.pkt.type == MSG_BEACON) return true;
    ledShow(LedMode::Searching, false, true, esp_timer_get_time());
    delay(5);
  }
  return false;
}

void checkBootButton() {
  const int64_t t = esp_timer_get_time();
  if (digitalRead(PIN_BOOT_BUTTON) == LOW) {
    if (bootDownUs < 0) bootDownUs = t;
    if (t - bootDownUs > 5000000) {
      Serial.println("BOOT held: this gate forgets its job and restarts");
      prefs.putUChar("role", ROLE_NONE);
      delay(100);
      ESP.restart();
    }
  } else {
    bootDownUs = -1;
  }
}
}  // namespace

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BOOT_BUTTON, INPUT_PULLUP);
  prefs.begin("gate", false);
  uint8_t role = prefs.getUChar("role", ROLE_NONE);
  const uint16_t range = prefs.getUShort("range", LIDAR_DEFAULT_RANGE_CM);
  if (role >= ROLE_COUNT) role = ROLE_NONE;

  bool radioStarted = false;
  if (role == ROLE_NONE) {
    // New gate: if no finish gate is on yet, this one becomes it. The random
    // extra wait stops two gates switched on together both deciding so.
    Serial.println("\nNew gate: looking for a finish gate...");
    radioStarted = radio::begin(false);
    if (!findFinishGate(2500 + esp_random() % 1500)) {
      Serial.println("None found: this gate becomes the FINISH gate");
      prefs.putUChar("role", ROLE_FINISH);
      delay(100);
      ESP.restart();
    }
    Serial.println("Finish gate found: waiting for it to give this gate a job");
  }

  isHub = role == ROLE_FINISH;
  if (isHub) hub::begin(&prefs, range);
  else node::begin(&prefs, role, range, radioStarted);
}

void loop() {
  checkBootButton();
  if (isHub) hub::loop();
  else node::loop();
}
