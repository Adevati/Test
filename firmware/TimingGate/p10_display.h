#pragma once
// Driver for a row of HUB12 P10 panels (32x16, single colour, 1/4 scan).
// A background task on core 1 refreshes one scan row every millisecond
// (250 Hz full-frame refresh). Brightness = PWM on the OE line, automatically
// capped so the panels never draw more than POWER_BUDGET_MA.
#include <Arduino.h>

#include "frame_buffer.h"
#include "p10_scan.h"

class P10Display {
 public:
  void begin();
  void show(const FrameBuffer& fb);   // safe to call from loop()
  void setBrightness(uint8_t pct);    // 1..100
  uint32_t estimatedMa() const { return estMa_; }

 private:
  static void taskEntry(void* arg);
  void scanRow();
  void oeWrite(uint8_t duty);
  void recomputeDuty();

  uint8_t live_[4][kP10ScanBytes] = {};
  uint8_t next_[4][kP10ScanBytes] = {};
  volatile bool dirty_ = false;
  volatile uint8_t duty_ = 0;
  uint8_t userPct_ = 100;
  int lit_ = 0;
  uint32_t estMa_ = 0;
  uint8_t row_ = 0;
  portMUX_TYPE mux_ = portMUX_INITIALIZER_UNLOCKED;
};
