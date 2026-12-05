#pragma once
// Plays an on/off pattern (buzzer beeps or LED blink codes) without blocking.
#include <stdint.h>

class PatternPlayer {
 public:
  // steps: on-ms, off-ms, on-ms, ... (up to 16 steps)
  void play(const uint16_t* steps, uint8_t n, int64_t nowUs) {
    n_ = n > 16 ? 16 : n;
    for (uint8_t i = 0; i < n_; ++i) steps_[i] = steps[i];
    idx_ = 0;
    stepStartUs_ = nowUs;
  }
  void stop() { n_ = idx_ = 0; }
  bool busy() const { return idx_ < n_; }

  // Returns the output level for "now".
  bool update(int64_t nowUs) {
    while (idx_ < n_ && nowUs - stepStartUs_ >= (int64_t)steps_[idx_] * 1000) {
      stepStartUs_ += (int64_t)steps_[idx_] * 1000;
      ++idx_;
    }
    return idx_ < n_ && (idx_ % 2) == 0;
  }

 private:
  uint16_t steps_[16] = {};
  uint8_t n_ = 0;
  uint8_t idx_ = 0;
  int64_t stepStartUs_ = 0;
};
