#pragma once
// The timing rules, the run history and the best times. Pure C++ (time is
// passed in, nothing touches the hardware) so all of it is unit-tested on a PC
// (firmware/gate_tests).
#include <stddef.h>
#include <stdint.h>

#include "config.h"
#include "protocol.h"

const char* roleName(uint8_t role);  // "Finish", "Start", "Split 1", ... "New gate"

// When the last byte of a TF-Luna frame arrived, given when it was read and how
// many bytes were still waiting in the serial buffer. Bytes within a frame come
// back to back (87 us each at 115200 baud); whole frames come once per
// 1/frameRate.
int64_t frameEndUs(int64_t readUs, int bytesStillQueued, uint16_t frameRateHz);

// Cleans a name typed on the tablet: keeps letters, digits, spaces and - . ' _
// trims spaces, and fits it in outSize - 1 characters. Safe to put in JSON.
void cleanText(const char* in, char* out, size_t outSize);

// Remembers recent (gate, event number) pairs so a repeated radio message
// is only counted once.
class Dedup {
 public:
  bool seen(uint32_t id, uint16_t seq);  // true if already seen (and remembers it)

 private:
  static const int N = 32;
  uint32_t ids_[N] = {};
  uint16_t seqs_[N] = {};
  uint8_t used_ = 0;
  uint8_t next_ = 0;
};

struct RunResult {
  uint32_t ms;
  uint32_t split[3];  // ms from the start, 0 = no split
};

// One runner at a time:
//   two gates: the START gate starts the clock, the FINISH gate stops it, split
//              gates add splits. A start while a run is going is ignored.
//   one gate:  the finish gate does both (first break starts, next stops).
class RunTimer {
 public:
  enum State : uint8_t { READY = CLOCK_READY, RUNNING = CLOCK_RUNNING, DONE = CLOCK_DONE };
  enum Ev : uint8_t { EV_NONE, EV_STARTED, EV_FINISHED, EV_SPLIT, EV_TIMEOUT, EV_CANCELLED };

  void setOneGate(bool on);
  bool oneGate() const { return oneGate_; }
  void setMaxRunMs(uint32_t ms) { maxRunUs_ = (int64_t)ms * 1000; }

  // A beam break from a gate with this role. tUs = when it happened (local clock).
  Ev onBreak(uint8_t role, int64_t tUs, int64_t nowUs);
  Ev cancel();
  Ev update(int64_t nowUs);  // call often: cancels runs that go on too long

  State state() const { return state_; }
  uint32_t elapsedMs(int64_t nowUs) const;  // running time, the result when DONE, 0 when READY
  const RunResult& result() const { return cur_; }
  uint16_t runCount() const { return runs_; }

 private:
  Ev start(int64_t tUs);
  Ev finish(int64_t tUs);

  bool oneGate_ = false;
  int64_t maxRunUs_ = (int64_t)DEFAULT_MAX_RUN_S * 1000000;
  State state_ = READY;
  int64_t t0_ = 0;
  int64_t finishUs_ = 0;      // when the last run finished
  int64_t lateFinishUs_ = 0;  // a finish seen while no run was going (0 = none)
  RunResult cur_ = {};
  uint16_t runs_ = 0;
};

#define RF_PB    0x01  // beat this runner's best time on this course
#define RF_FIRST 0x02  // this runner's first time on this course
#define RF_TZ    0x04  // tzq holds the tablet's time zone when the run was made

struct RunRec {
  uint32_t epoch;     // seconds since 1970, from the tablet's clock (0 = unknown)
  uint32_t ms;
  uint32_t split[3];
  char name[16];      // "" = guest
  char course[12];
  uint8_t flags;      // RF_*
  int8_t tzq;         // local time minus UTC, in quarter hours (valid with RF_TZ)
  uint8_t pad[2];
};

struct BestRec {
  char name[16];
  char course[12];
  uint32_t ms;
};

// Both are saved to flash as they are: changing them needs a new file version.
static_assert(sizeof(RunRec) == 52, "RunRec layout changed");
static_assert(sizeof(BestRec) == 32, "BestRec layout changed");
static_assert(HISTORY_RUNS <= 65535 && MAX_BESTS <= 255, "limits too big for the counters");

class Records {
 public:
  // Adds a run (the oldest drops off when full) and updates the runner's best
  // time. Returns RF_* flags; *deltaMs = time minus the previous best
  // (negative = faster), 0 if there was none. Guests get no records.
  // Keeps the caller's RF_TZ flag and tzq.
  uint8_t add(RunRec r, int32_t* deltaMs);
  // Adds a run as it was saved, without touching the best times (loading).
  void push(const RunRec& r);

  size_t count() const { return n_; }
  // 0 = newest
  const RunRec& run(size_t i) const { return runs_[(head_ + HISTORY_RUNS - 1 - i) % HISTORY_RUNS]; }
  size_t bestCount() const { return nb_; }
  const BestRec& best(size_t i) const { return bests_[i]; }
  uint32_t bestFor(const char* name, const char* course) const;  // 0 = none

  void clearHistory();  // the list of runs; best times stay
  void clearAll();      // runs and best times

  // Loading best times: copy up to MAX_BESTS in, then call fixup().
  BestRec* bestsData() { return bests_; }
  uint16_t& bestCountRef() { return nb_; }
  void fixup();

 private:
  RunRec runs_[HISTORY_RUNS] = {};  // a ring: head_ is where the next run goes
  BestRec bests_[MAX_BESTS] = {};
  uint16_t n_ = 0;
  uint16_t head_ = 0;
  uint16_t nb_ = 0;
};
