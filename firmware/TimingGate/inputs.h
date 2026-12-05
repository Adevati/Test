#pragma once
// Debounced inputs. Pure C++ (time is passed in) so they can be unit-tested.
#include <stdint.h>

// A debounced digital input that remembers WHEN the level first changed, so the
// debounce delay never shows up in the timing.
class EdgeInput {
 public:
  explicit EdgeInput(uint32_t debounceUs = 15000) : debounceUs_(debounceUs) {}

  // raw: true = active. Returns +1 on a confirmed press, -1 on a confirmed
  // release, 0 otherwise. *edgeUs receives the time of the first change.
  int update(int64_t nowUs, bool raw, int64_t* edgeUs) {
    if (raw == stable_) {
      pending_ = false;
      return 0;
    }
    if (!pending_) {
      pending_ = true;
      changeUs_ = nowUs;
      return 0;
    }
    if (nowUs - changeUs_ < (int64_t)debounceUs_) return 0;
    stable_ = raw;
    pending_ = false;
    if (edgeUs) *edgeUs = changeUs_;
    return stable_ ? 1 : -1;
  }
  bool active() const { return stable_; }

 private:
  uint32_t debounceUs_;
  bool stable_ = false;
  bool pending_ = false;
  int64_t changeUs_ = 0;
};

// Push button with short-press and long-press events.
class Button {
 public:
  enum Event : uint8_t { NONE, SHORT, LONG };

  explicit Button(uint32_t longMs = 1500) : longUs_((int64_t)longMs * 1000), in_(20000) {}

  Event update(int64_t nowUs, bool rawPressed) {
    int64_t edge = nowUs;
    const int e = in_.update(nowUs, rawPressed, &edge);
    if (e > 0) {
      downUs_ = edge;
      longFired_ = false;
    }
    if (in_.active()) {
      if (!longFired_ && !suppressed_ && nowUs - downUs_ >= longUs_) {
        longFired_ = true;
        return LONG;
      }
      return NONE;
    }
    if (e < 0) {
      const bool wasSuppressed = suppressed_;
      suppressed_ = false;
      if (!longFired_ && !wasSuppressed) return SHORT;
    }
    return NONE;
  }
  bool down() const { return in_.active(); }
  // Ignore the rest of the current press (used for two-button combos).
  void suppress() {
    if (in_.active()) suppressed_ = true;
  }

 private:
  int64_t longUs_;
  EdgeInput in_;
  int64_t downUs_ = 0;
  bool longFired_ = false;
  bool suppressed_ = false;
};
