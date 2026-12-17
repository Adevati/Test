// Unit tests for Gate/core.cpp and Gate/tfluna.cpp, run on a PC:
//   firmware/gate_tests/run_tests.sh
#include <stdio.h>
#include <string.h>

#include "core.h"
#include "tfluna.h"

static int fails = 0, checks = 0;
#define CHECK(c)                                                    \
  do {                                                              \
    ++checks;                                                       \
    if (!(c)) {                                                     \
      ++fails;                                                      \
      printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #c);           \
    }                                                               \
  } while (0)

static const int64_t S = 1000000;  // one second in us

static void testTwoGates() {
  RunTimer t;
  CHECK(t.state() == RunTimer::READY);
  CHECK(t.onBreak(ROLE_FINISH, 1 * S, 1 * S) == RunTimer::EV_NONE);  // walking through the finish
  CHECK(t.onBreak(ROLE_START, 10 * S, 10 * S) == RunTimer::EV_STARTED);
  CHECK(t.state() == RunTimer::RUNNING);
  CHECK(t.elapsedMs(12 * S) == 2000);
  CHECK(t.onBreak(ROLE_START, 10 * S + 300000, 11 * S) == RunTimer::EV_NONE);  // second leg
  CHECK(t.onBreak(ROLE_FINISH, 10 * S + 500000, 11 * S) == RunTimer::EV_NONE);  // under MIN_RUN_MS
  CHECK(t.onBreak(ROLE_SPLIT1, 10 * S + 100000, 11 * S) == RunTimer::EV_NONE);  // under MIN_SPLIT_MS
  CHECK(t.onBreak(ROLE_SPLIT1, 12 * S + 345600, 13 * S) == RunTimer::EV_SPLIT);
  CHECK(t.onBreak(ROLE_SPLIT1, 12 * S + 500000, 13 * S) == RunTimer::EV_NONE);  // only the first
  CHECK(t.result().split[0] == 2346);
  CHECK(t.onBreak(ROLE_FINISH, 16 * S + 421499, 17 * S) == RunTimer::EV_FINISHED);
  CHECK(t.state() == RunTimer::DONE);
  CHECK(t.result().ms == 6421);
  CHECK(t.elapsedMs(30 * S) == 6421);
  CHECK(t.runCount() == 1);
  CHECK(t.onBreak(ROLE_FINISH, 17 * S, 17 * S) == RunTimer::EV_NONE);  // runner slowing down
  // A start message older than the last finish is ignored; a new one starts a run.
  CHECK(t.onBreak(ROLE_START, 15 * S, 18 * S) == RunTimer::EV_NONE);
  CHECK(t.onBreak(ROLE_START, 20 * S, 20 * S) == RunTimer::EV_STARTED);
  CHECK(t.result().split[0] == 0);
  CHECK(t.cancel() == RunTimer::EV_CANCELLED);
  CHECK(t.state() == RunTimer::READY);
  CHECK(t.cancel() == RunTimer::EV_NONE);
}

static void testTimeout() {
  RunTimer t;
  t.setMaxRunMs(30000);
  t.onBreak(ROLE_START, 0, 0);
  CHECK(t.update(29 * S) == RunTimer::EV_NONE);
  CHECK(t.update(31 * S) == RunTimer::EV_TIMEOUT);
  CHECK(t.state() == RunTimer::READY);
}

static void testLateStart() {
  // The start message is held up by radio retries; the finish arrives first.
  RunTimer t;
  CHECK(t.onBreak(ROLE_FINISH, 15 * S, 15 * S) == RunTimer::EV_NONE);
  CHECK(t.onBreak(ROLE_START, 9 * S, 15 * S + 200000) == RunTimer::EV_FINISHED);
  CHECK(t.result().ms == 6000);
  // ...but not when the finish was too soon after it, or too long ago.
  RunTimer u;
  u.onBreak(ROLE_FINISH, 10 * S, 10 * S);
  CHECK(u.onBreak(ROLE_START, 10 * S - 500000, 10 * S + 100000) == RunTimer::EV_STARTED);
  RunTimer v;
  v.onBreak(ROLE_FINISH, 10 * S, 10 * S);
  CHECK(v.onBreak(ROLE_START, 5 * S, 25 * S) == RunTimer::EV_STARTED);
}

static void testOneGate() {
  RunTimer t;
  t.setOneGate(true);
  CHECK(t.onBreak(ROLE_START, 1 * S, 1 * S) == RunTimer::EV_NONE);  // other gates ignored
  CHECK(t.onBreak(ROLE_FINISH, 2 * S, 2 * S) == RunTimer::EV_STARTED);
  CHECK(t.onBreak(ROLE_FINISH, 3 * S, 3 * S) == RunTimer::EV_NONE);  // under MIN_LAP_MS
  CHECK(t.onBreak(ROLE_FINISH, 9 * S, 9 * S) == RunTimer::EV_FINISHED);
  CHECK(t.result().ms == 7000);
  CHECK(t.onBreak(ROLE_FINISH, 10 * S, 10 * S) == RunTimer::EV_NONE);  // still in the beam
  CHECK(t.onBreak(ROLE_FINISH, 12 * S, 12 * S) == RunTimer::EV_STARTED);
}

static RunRec mk(const char* name, const char* course, uint32_t ms) {
  RunRec r;
  memset(&r, 0, sizeof(r));
  strncpy(r.name, name, sizeof(r.name) - 1);
  strncpy(r.course, course, sizeof(r.course) - 1);
  r.ms = ms;
  return r;
}

static void testRecords() {
  static Records rec;
  int32_t d = 99;
  CHECK(rec.add(mk("Emma", "40 yd", 6500), &d) == RF_FIRST);
  CHECK(d == 0);
  CHECK(rec.add(mk("Emma", "40 yd", 6600), &d) == 0);
  CHECK(d == 100);
  CHECK(rec.add(mk("Emma", "40 yd", 6400), &d) == RF_PB);
  CHECK(d == -100);
  CHECK(rec.bestFor("Emma", "40 yd") == 6400);
  CHECK(rec.add(mk("Emma", "60 yd", 9000), &d) == RF_FIRST);  // separate per course
  CHECK(rec.add(mk("", "40 yd", 5000), &d) == 0);              // guests get no records
  CHECK(rec.bestCount() == 2);
  CHECK(rec.count() == 5);
  CHECK(rec.run(0).ms == 5000 && rec.run(4).ms == 6500);       // newest first
  for (int i = 0; i < HISTORY_RUNS + 10; ++i) rec.add(mk("Leo", "40 yd", 7000 + i), &d);
  CHECK(rec.count() == HISTORY_RUNS);
  CHECK(rec.run(0).ms == (uint32_t)(7000 + HISTORY_RUNS + 9));
  CHECK(rec.bestFor("Leo", "40 yd") == 7000);
  rec.clearHistory();
  CHECK(rec.count() == 0 && rec.bestCount() == 3);
  for (int i = 0; i < MAX_BESTS + 5; ++i) {  // a full best-times table never overflows
    char n[16];
    snprintf(n, sizeof(n), "R%d", i);
    rec.add(mk(n, "x", 1000), &d);
  }
  CHECK(rec.bestCount() == MAX_BESTS);
  rec.clearAll();
  CHECK(rec.count() == 0 && rec.bestCount() == 0);
  // Corrupt storage is repaired.
  rec.bestCountRef() = 5000;
  rec.fixup();
  CHECK(rec.bestCount() == 0);

  // Loading runs back (push) keeps their order and flags and leaves the best times alone.
  rec.clearAll();
  RunRec r = mk("Mia", "60 yd", 9100);
  r.flags = RF_PB | RF_TZ;
  r.tzq = -20;
  rec.push(r);
  rec.push(mk("Mia", "60 yd", 9000));
  CHECK(rec.count() == 2 && rec.bestCount() == 0);
  CHECK(rec.run(0).ms == 9000 && rec.run(1).ms == 9100 && rec.run(1).flags == (RF_PB | RF_TZ) && rec.run(1).tzq == -20);
  // add() keeps the caller's time zone, and only that, from the flags it's given.
  rec.clearAll();
  r = mk("Mia", "60 yd", 9100);
  r.flags = RF_TZ | RF_PB;
  r.tzq = 4;
  CHECK(rec.add(r, &d) == RF_FIRST);
  CHECK(rec.run(0).flags == (RF_FIRST | RF_TZ) && rec.run(0).tzq == 4);
  r = mk("Mia", "60 yd", 9200);
  r.tzq = 9;  // without RF_TZ the zone is dropped
  rec.add(r, &d);
  CHECK(rec.run(0).flags == 0 && rec.run(0).tzq == 0);
  // The ring wraps many times over and still lists newest first.
  rec.clearAll();
  for (int i = 0; i < 3 * HISTORY_RUNS + 7; ++i) rec.add(mk("", "x", (uint32_t)i), &d);
  CHECK(rec.count() == HISTORY_RUNS);
  bool inOrder = true;
  for (size_t i = 0; i < rec.count(); ++i) inOrder = inOrder && rec.run(i).ms == (uint32_t)(3 * HISTORY_RUNS + 6 - i);
  CHECK(inOrder);
}

static void testCleanText() {
  char o[16];
  cleanText("  Emma  Rose ", o, sizeof(o));
  CHECK(strcmp(o, "Emma Rose") == 0);
  cleanText("<b>\"x\"\\y</b>", o, sizeof(o));
  CHECK(strcmp(o, "bxyb") == 0);
  cleanText("O'Neil-Smith Jr.", o, sizeof(o));
  CHECK(strcmp(o, "O'Neil-Smith Jr") == 0);  // cut to 15 characters
  cleanText(nullptr, o, sizeof(o));
  CHECK(o[0] == 0);
  char small[4];
  cleanText("ab cd", small, sizeof(small));
  CHECK(strcmp(small, "ab") == 0);  // never ends on a space
}

static void testDedup() {
  Dedup d;
  CHECK(!d.seen(1, 5));
  CHECK(d.seen(1, 5));
  CHECK(!d.seen(2, 5));
  for (int i = 0; i < 40; ++i) d.seen(3, (uint16_t)i);
  CHECK(!d.seen(1, 5));  // long forgotten
}

static void testFrameTime() {
  CHECK(frameEndUs(100000, 0, 250) == 100000);
  CHECK(frameEndUs(100000, 9, 250) == 96000);   // one newer frame queued: 4 ms older
  CHECK(frameEndUs(100000, 18, 250) == 92000);
  // 3 bytes of the next frame have arrived: it began 261 us ago, 4 ms after ours began
  CHECK(frameEndUs(100000, 3, 250) == 100000 - (3 * 87 + 4000 - 9 * 87));
}

static void testDetector() {
  // Parser: a valid frame with a stray byte in front.
  TfParser p;
  TfFrame f;
  const uint8_t fr[] = {0x00, 0x59, 0x59, 0x96, 0x00, 0x20, 0x03, 0x00, 0x08};
  uint8_t sum = 0;
  for (int i = 1; i < 9; ++i) sum = (uint8_t)(sum + fr[i]);
  bool got = false;
  for (uint8_t b : fr) got = p.push(b, &f) || got;
  CHECK(!got);
  got = p.push(sum, &f);  // checksum byte completes the frame
  CHECK(got && f.dist == 150 && f.amp == 800);

  GateDetector g;
  g.configure(200, 100, 2, 3, 4000);
  int64_t br = 0;
  CHECK(!g.addSample(0, 0, 20, &br));        // nothing in view
  CHECK(!g.addSample(4000, 150, 900, &br));  // first blocked frame
  CHECK(g.addSample(8000, 152, 900, &br));   // second: break, back-dated
  CHECK(br == 4000 - 4000);
  CHECK(!g.addSample(12000, 0, 10, &br));
  CHECK(!g.addSample(16000, 0, 10, &br));
  CHECK(g.blocked());
  CHECK(!g.addSample(20000, 0, 10, &br));    // third clear frame re-arms
  CHECK(!g.blocked());
  CHECK(!g.addSample(24000, 450, 900, &br));  // beyond the range: not a break
  CHECK(!g.addSample(28000, 450, 900, &br));
  CHECK(!g.blocked());
}

int main() {
  testTwoGates();
  testTimeout();
  testLateStart();
  testOneGate();
  testRecords();
  testCleanText();
  testDedup();
  testFrameTime();
  testDetector();
  printf("%d checks, %d failed\n", checks, fails);
  return fails ? 1 : 0;
}
