#pragma once
// The small blue LED on the ESP32 board shows what the gate is doing:
//   on solid             something is in the beam (wave a hand to test)
//   1 blip every 2 s     START or SPLIT gate, hears the finish gate
//   2 blips every 2 s    FINISH gate, Wi-Fi is on
//   slow blink (1 Hz)    can't hear the finish gate: switch the finish gate on
//   fast flicker         looking for a finish gate (first 3 seconds)
//   3 quick flashes      no data from the TF-Luna: check its 4 wires
#include <Arduino.h>

#include "config.h"

enum class LedMode : uint8_t { Searching, Hub, Linked, Lost };

inline void ledShow(LedMode mode, bool blocked, bool lidarOk, int64_t nowUs) {
  const int64_t ms = nowUs / 1000;
  const int64_t ph = ms % 2000;
  bool on;
  if (!lidarOk && mode != LedMode::Searching) {
    on = (ph < 900) && (ph % 300 < 100);
  } else if (blocked) {
    on = true;
  } else {
    switch (mode) {
      case LedMode::Searching: on = (ms / 60) % 2 == 0; break;
      case LedMode::Hub:       on = ph < 60 || (ph >= 200 && ph < 260); break;
      case LedMode::Linked:    on = ph < 60; break;
      default:                 on = (ms / 500) % 2 == 0; break;
    }
  }
  digitalWrite(PIN_LED, on ? HIGH : LOW);
}
