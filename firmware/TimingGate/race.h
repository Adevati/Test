#pragma once
// The timing state machine. Pure C++ (time is passed in) so every mode can be
// unit-tested on a PC.
//
// Modes
//   GATE   start gate (or start button press) -> finish gate (or finish button)
//   LAP    one gate does both: first break starts, next break stops
//   PAD    touch pad / pressure mat / button at the start: the clock starts
//          when the athlete LIFTS OFF it, stops at the finish gate
//   COUNT  "3-2-1-GO" from the buzzer, stops at the finish gate. Breaking the
//          start gate before GO shows FALSE (false start)
//   SOLO   like COUNT, but with a longer walk-back countdown (e.g. 20 s) so a
//          lone athlete can press START/STOP at the finish and walk to the start
// The display's START/STOP button always works as a manual start/stop.
#include <stdint.h>

#include "protocol.h"

enum class Mode : uint8_t { Gate = 0, Lap, Pad, Countdown, Solo, Count };
enum class RaceState : uint8_t { Ready, Set, Countdown, Running, Done, FalseStart };

enum Sound : uint8_t {
  SND_NONE, SND_CHIRP, SND_CLICK, SND_START, SND_FINISH, SND_BEST,
  SND_TICK, SND_GO, SND_FAULT, SND_CANCEL
};

struct Trigger {
  int64_t tUs;    // when it happened (local clock, already latency-corrected)
  uint8_t role;   // ROLE_START / ROLE_FINISH
  uint8_t kind;   // EV_BEAM / EV_AUX_PRESS / EV_AUX_RELEASE
};

struct RaceTiming {
  uint32_t minRunMs;
  uint32_t minLapMs;
  uint32_t rearmMs;
  uint32_t padHoldMs;
  uint32_t countdownStepMs;
  uint32_t maxRunMs;
  uint32_t falseStartShowMs;
};

class RaceTimer {
 public:
  explicit RaceTimer(const RaceTiming& cfg) : cfg_(cfg) {}

  void setMode(Mode m);
  Mode mode() const { return mode_; }
  void reset();
  void setSoloSeconds(int s);  // SOLO countdown length, 5..99 s
  int soloSeconds() const { return soloS_; }
  // Extra wait after the "1" before GO (the board shows SET). Set a fresh
  // random value before each countdown so nobody can time the GO. 0 = none.
  void setGoHoldMs(uint32_t ms) { holdMs_ = ms; }
  // COUNT / SOLO: start the clock this long after GO, for athletes who react
  // to the beep from far away (sound travels ~0.9 ms per foot). 0 = none.
  void setGoOffsetUs(int64_t us) { goOffsetUs_ = us; }

  Sound onTrigger(const Trigger& t, int64_t nowUs);
  Sound onButton(int64_t nowUs);  // START/STOP short press
  Sound update(int64_t nowUs);    // call often: countdown, timeouts

  RaceState state() const { return state_; }
  uint32_t elapsedMs(int64_t nowUs) const;  // live while running, result when done
  uint32_t resultMs() const { return resultMs_; }
  uint32_t bestMs() const { return bestMs_; }
  int64_t doneAtUs() const { return doneAtUs_; }
  int countdownValue(int64_t nowUs) const;  // seconds left: ... 3, 2, 1, then 0 = SET hold
  uint32_t runCount() const { return runs_; }

  static const char* modeName(Mode m);  // "GATE", "LAP", "PAD", "COUNT", "SOLO"
  static const char* modeTag(Mode m);   // max 4 chars, for the READY screen
  // MODE-button order. The one-gate kit (no start sensor) offers only the
  // modes that work without one: COUNT, SOLO and LAP.
  static Mode firstMode(bool oneGate);
  static Mode nextMode(Mode m, bool oneGate);
  static bool modeAllowed(Mode m, bool oneGate);

 private:
  static bool isHit(uint8_t kind) { return kind == EV_BEAM || kind == EV_AUX_PRESS; }
  bool canStart(int64_t tUs) const;
  bool finishOk(const Trigger& t, uint32_t minMs) const;
  Sound start(int64_t tUs);
  Sound finish(int64_t tUs, int64_t nowUs);
  Sound beginCountdown(int64_t nowUs);

  RaceTiming cfg_;
  Mode mode_ = Mode::Gate;
  RaceState state_ = RaceState::Ready;
  int64_t t0_ = 0;
  int64_t finishUs_ = 0;
  int64_t doneAtUs_ = 0;
  int64_t padDownUs_ = 0;
  int64_t cdStartUs_ = 0;
  int64_t faultUs_ = 0;
  int cdLastStep_ = -1;
  int cdSteps_ = 3;
  int soloS_ = 20;
  uint32_t holdMs_ = 0;
  uint32_t cdHoldMs_ = 0;
  int64_t goOffsetUs_ = 0;
  uint32_t resultMs_ = 0;
  uint32_t bestMs_ = 0;
  uint32_t runs_ = 0;
};
