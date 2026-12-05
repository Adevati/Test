// Host-side unit tests for the hardware-independent firmware logic.
// Build & run:  ./test_host/run_tests.sh
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <string>
#include <vector>

#include "../TimingGate/frame_buffer.h"
#include "../TimingGate/gfx.h"
#include "../TimingGate/inputs.h"
#include "../TimingGate/p10_scan.h"
#include "../TimingGate/pattern.h"
#include "../TimingGate/race.h"
#include "../TimingGate/tfluna.h"

static int failures = 0, checks = 0;
#define CHECK(cond)                                                    \
  do {                                                                 \
    ++checks;                                                          \
    if (!(cond)) {                                                     \
      ++failures;                                                      \
      fprintf(stderr, "FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); \
    }                                                                  \
  } while (0)

static const int64_t MS = 1000;

// ------------------------------------------------------------- TF-Luna ----
static std::vector<uint8_t> tfFrame(uint16_t dist, uint16_t amp, bool corrupt = false) {
  std::vector<uint8_t> f = {0x59, 0x59, (uint8_t)dist, (uint8_t)(dist >> 8),
                            (uint8_t)amp, (uint8_t)(amp >> 8), 0x00, 0x09};  // temp raw 2304 -> 32 C
  uint8_t s = 0;
  for (uint8_t b : f) s = (uint8_t)(s + b);
  f.push_back(corrupt ? (uint8_t)(s + 1) : s);
  return f;
}

static void testParser() {
  TfParser p;
  TfFrame out = {};
  std::vector<uint8_t> stream = {0x00, 0x59, 0x13, 0x59};  // junk, incl. a lone 0x59
  auto a = tfFrame(123, 4567);
  auto bad = tfFrame(50, 500, true);
  auto b = tfFrame(0x5959, 0x5959);  // payload that looks like headers
  stream.insert(stream.end(), a.begin(), a.end());
  stream.insert(stream.end(), bad.begin(), bad.end());
  stream.insert(stream.end(), b.begin(), b.end());
  std::vector<TfFrame> got;
  for (uint8_t x : stream)
    if (p.push(x, &out)) got.push_back(out);
  CHECK(got.size() >= 1);
  CHECK(got[0].dist == 123 && got[0].amp == 4567 && got[0].tempC == 32);
  CHECK(p.badChecksums() >= 1);
  bool sawB = false;
  for (auto& g : got) sawB |= (g.dist == 0x5959 && g.amp == 0x5959);
  CHECK(sawB);

  uint8_t cmd[8];
  CHECK(tfCmdSetFrameRate(cmd, 250) == 6);
  const uint8_t want[6] = {0x5A, 0x06, 0x03, 0xFA, 0x00, 0x5D};
  CHECK(memcmp(cmd, want, 6) == 0);
  CHECK(tfCmdSaveSettings(cmd) == 4);
  const uint8_t save[4] = {0x5A, 0x04, 0x11, 0x6F};
  CHECK(memcmp(cmd, save, 4) == 0);
}

static void testDetector() {
  GateDetector d;
  d.configure(250, 100, 2, 12, 4000);
  int64_t t = 0, brk = -1;
  int breaks = 0;
  // open field: no return (dist 0, amp low) and a far fence at 600 cm
  for (int i = 0; i < 50; ++i, t += 4 * MS) {
    breaks += d.addSample(t, i % 2 ? 0 : 600, i % 2 ? 20 : 900, &brk);
  }
  CHECK(breaks == 0 && !d.blocked());
  // a single noisy frame must not trigger (needs 2 in a row)
  breaks += d.addSample(t, 120, 800, &brk); t += 4 * MS;
  breaks += d.addSample(t, 600, 900, &brk); t += 4 * MS;
  CHECK(breaks == 0);
  // runner at 1.5 m
  const int64_t first = t;
  breaks += d.addSample(t, 150, 2000, &brk); t += 4 * MS;
  CHECK(breaks == 0);
  breaks += d.addSample(t, 150, 2000, &brk); t += 4 * MS;
  CHECK(breaks == 1 && d.blocked());
  CHECK(brk == first - 4000);  // back-dated to first blocked frame minus latency
  // over-exposed frames hold the state, legs flickering do not re-trigger
  for (int i = 0; i < 6; ++i, t += 4 * MS) breaks += d.addSample(t, i % 2 ? 0 : 140, i % 2 ? 0xFFFF : 1500, &brk);
  CHECK(breaks == 1);
  // 12 clear frames re-arm
  for (int i = 0; i < 12; ++i, t += 4 * MS) breaks += d.addSample(t, 0, 10, &brk);
  CHECK(!d.blocked());
  breaks += d.addSample(t, 200, 900, &brk); t += 4 * MS;
  breaks += d.addSample(t, 200, 900, &brk); t += 4 * MS;
  CHECK(breaks == 2);
  // beyond range is clear
  GateDetector e;
  e.configure(180, 100, 2, 12, 0);
  for (int i = 0; i < 10; ++i) CHECK(!e.addSample(i * 4 * MS, 200, 3000, &brk));

  uint16_t v[] = {300, 120, 180, 175, 900};
  CHECK(medianU16(v, 5) == 180);
}

// -------------------------------------------------------------- inputs ----
static void testInputs() {
  EdgeInput in(15000);
  int64_t edge = 0;
  int ev = 0;
  int64_t t = 0;
  for (; t < 100 * MS; t += MS) ev += in.update(t, false, &edge);
  CHECK(ev == 0);
  // press at 100 ms with contact bounce for 3 ms
  bool bounce[] = {true, false, true, true};
  int got = 0;
  int64_t pressEdge = 0;
  for (bool b : bounce) { int e = in.update(t, b, &edge); if (e) { got = e; pressEdge = edge; } t += MS; }
  for (int i = 0; i < 30; ++i, t += MS) { int e = in.update(t, true, &edge); if (e) { got = e; pressEdge = edge; } }
  CHECK(got == 1);
  CHECK(pressEdge == 102 * MS);  // first sample of the final, stable run
  got = 0;
  const int64_t rel = t;
  for (int i = 0; i < 30; ++i, t += MS) { int e = in.update(t, false, &edge); if (e) { got = e; pressEdge = edge; } }
  CHECK(got == -1 && pressEdge == rel);

  Button b(1500);
  t = 0;
  int shorts = 0, longs = 0;
  auto run = [&](bool level, int ms) {
    for (int i = 0; i < ms; ++i, t += MS) {
      Button::Event e = b.update(t, level);
      shorts += e == Button::SHORT;
      longs += e == Button::LONG;
    }
  };
  run(false, 50); run(true, 200); run(false, 50);
  CHECK(shorts == 1 && longs == 0);
  run(true, 2000); run(false, 50);
  CHECK(shorts == 1 && longs == 1);
  run(true, 500); b.suppress(); run(true, 2000); run(false, 50);
  CHECK(shorts == 1 && longs == 1);

  PatternPlayer pp;
  const uint16_t steps[] = {100, 50, 100};
  pp.play(steps, 3, 0);
  CHECK(pp.update(0) && pp.update(99 * MS) && !pp.update(120 * MS) && pp.update(160 * MS));
  CHECK(!pp.update(260 * MS) && !pp.busy());
}

// ---------------------------------------------------------------- race ----
static RaceTiming cfg() { return RaceTiming{1000, 3000, 3000, 300, 1000, 3600000, 3000}; }

static void testRaceGate() {
  RaceTimer r(cfg());
  r.setMode(Mode::Gate);
  const int64_t now = 10'000 * MS;
  // finish gate while idle: just a chirp
  CHECK(r.onTrigger({now, ROLE_FINISH, EV_BEAM}, now) == SND_CHIRP);
  CHECK(r.state() == RaceState::Ready);
  CHECK(r.onTrigger({now, ROLE_START, EV_BEAM}, now + 2 * MS) == SND_START);
  CHECK(r.state() == RaceState::Running);
  // start gate again (someone else walks through): ignored
  CHECK(r.onTrigger({now + 500 * MS, ROLE_START, EV_BEAM}, now + 500 * MS) == SND_NONE);
  // too-quick finish ignored
  CHECK(r.onTrigger({now + 600 * MS, ROLE_FINISH, EV_BEAM}, now + 600 * MS) == SND_NONE);
  CHECK(r.elapsedMs(now + 4321 * MS) == 4321);
  CHECK(r.onTrigger({now + 5678 * MS, ROLE_FINISH, EV_BEAM}, now + 5690 * MS) == SND_FINISH);
  CHECK(r.state() == RaceState::Done && r.resultMs() == 5678);
  // walking back through the start gate right away does not start a new run
  CHECK(r.onTrigger({now + 7000 * MS, ROLE_START, EV_BEAM}, now + 7000 * MS) == SND_NONE);
  // after the re-arm delay it does; faster run = new best
  const int64_t s2 = now + 9000 * MS;
  CHECK(r.onTrigger({s2, ROLE_START, EV_AUX_PRESS}, s2) == SND_START);  // start button
  CHECK(r.onTrigger({s2 + 5000 * MS, ROLE_FINISH, EV_AUX_PRESS}, s2 + 5000 * MS) == SND_BEST);
  CHECK(r.bestMs() == 5000 && r.runCount() == 2);
  // manual buttons
  const int64_t s3 = s2 + 20000 * MS;
  CHECK(r.onButton(s3) == SND_START);
  CHECK(r.onButton(s3 + 200 * MS) == SND_NONE);  // too soon to stop
  CHECK(r.onButton(s3 + 7000 * MS) == SND_FINISH);
  CHECK(r.resultMs() == 7000);
  // out-of-order radio event (start arrives late, time-stamped earlier) still works
  RaceTimer q(cfg());
  q.setMode(Mode::Gate);
  CHECK(q.onTrigger({now - 150 * MS, ROLE_START, EV_BEAM}, now) == SND_START);
  CHECK(q.elapsedMs(now) == 150);
  // runaway run is cancelled
  CHECK(q.update(now + 3601 * 1000 * MS) == SND_CANCEL && q.state() == RaceState::Ready);
}

static void testRaceLap() {
  RaceTimer r(cfg());
  r.setMode(Mode::Lap);
  const int64_t t = 1'000 * MS;
  CHECK(r.onTrigger({t, ROLE_START, EV_BEAM}, t) == SND_START);
  CHECK(r.onTrigger({t + 2000 * MS, ROLE_FINISH, EV_BEAM}, t + 2000 * MS) == SND_NONE);  // < MIN_LAP
  CHECK(r.onTrigger({t + 12345 * MS, ROLE_START, EV_BEAM}, t + 12345 * MS) == SND_FINISH);
  CHECK(r.resultMs() == 12345);
}

static void testRacePad() {
  RaceTimer r(cfg());
  r.setMode(Mode::Pad);
  const int64_t t = 1'000 * MS;
  // bump (too short) is not a start
  CHECK(r.onTrigger({t, ROLE_START, EV_AUX_PRESS}, t) == SND_CLICK);
  CHECK(r.state() == RaceState::Set);
  CHECK(r.onTrigger({t + 100 * MS, ROLE_START, EV_AUX_RELEASE}, t + 100 * MS) == SND_CANCEL);
  CHECK(r.state() == RaceState::Ready);
  // hand on pad, start gate breaks are ignored, lift-off starts the clock
  CHECK(r.onTrigger({t + 1000 * MS, ROLE_START, EV_AUX_PRESS}, t + 1000 * MS) == SND_CLICK);
  CHECK(r.onTrigger({t + 2000 * MS, ROLE_START, EV_BEAM}, t + 2000 * MS) == SND_NONE);
  CHECK(r.onTrigger({t + 3000 * MS, ROLE_START, EV_AUX_RELEASE}, t + 3001 * MS) == SND_START);
  CHECK(r.onTrigger({t + 9500 * MS, ROLE_FINISH, EV_BEAM}, t + 9500 * MS) == SND_FINISH);
  CHECK(r.resultMs() == 6500);
}

static void testRaceCountdown() {
  RaceTimer r(cfg());
  r.setMode(Mode::Countdown);
  const int64_t t = 1'000 * MS;
  CHECK(r.onButton(t) == SND_TICK);
  CHECK(r.countdownValue(t + 10 * MS) == 3);
  CHECK(r.update(t + 10 * MS) == SND_NONE);
  CHECK(r.update(t + 1000 * MS) == SND_TICK && r.countdownValue(t + 1000 * MS) == 2);
  CHECK(r.update(t + 2000 * MS) == SND_TICK && r.countdownValue(t + 2000 * MS) == 1);
  CHECK(r.update(t + 3004 * MS) == SND_GO && r.state() == RaceState::Running);
  CHECK(r.elapsedMs(t + 3004 * MS) == 4);  // clock started exactly at GO
  CHECK(r.onTrigger({t + 8000 * MS, ROLE_FINISH, EV_BEAM}, t + 8000 * MS) == SND_FINISH);
  CHECK(r.resultMs() == 5000);
  // false start
  const int64_t u = t + 20000 * MS;
  CHECK(r.onTrigger({u, ROLE_START, EV_AUX_PRESS}, u) == SND_TICK);  // remote start button
  CHECK(r.onTrigger({u + 1500 * MS, ROLE_START, EV_BEAM}, u + 1500 * MS) == SND_FAULT);
  CHECK(r.state() == RaceState::FalseStart);
  r.update(u + 4600 * MS);
  CHECK(r.state() == RaceState::Ready);
  // random SET hold: after "1" the board shows SET (0) and GO comes hold ms later
  const int64_t v = u + 10000 * MS;
  r.setGoHoldMs(1234);
  CHECK(r.onButton(v) == SND_TICK);
  CHECK(r.update(v + 2000 * MS) == SND_TICK && r.countdownValue(v + 2000 * MS) == 1);
  CHECK(r.update(v + 3000 * MS) == SND_NONE && r.countdownValue(v + 3000 * MS) == 0);
  CHECK(r.state() == RaceState::Countdown);
  // a start-gate break during SET is still a false start (checked on a copy)
  RaceTimer f = r;
  CHECK(f.onTrigger({v + 3500 * MS, ROLE_START, EV_BEAM}, v + 3500 * MS) == SND_FAULT);
  CHECK(r.update(v + 4233 * MS) == SND_NONE);
  CHECK(r.update(v + 4240 * MS) == SND_GO && r.state() == RaceState::Running);
  CHECK(r.elapsedMs(v + 4240 * MS) == 6);  // clock started exactly at GO (v + 4234 ms)
  // beep-distance offset: 120 ft -> the clock starts ~107 ms after GO
  RaceTimer b(cfg());
  b.setMode(Mode::Countdown);
  b.setGoOffsetUs(120LL * 1000000 / 1125);
  CHECK(b.onButton(0) == SND_TICK);
  CHECK(b.update(3000 * MS) == SND_GO && b.state() == RaceState::Running);
  CHECK(b.elapsedMs(3050 * MS) == 0);     // sound still on its way
  CHECK(b.elapsedMs(3200 * MS) == 93);    // 200 - 106.7 ms
}

static void testRaceSolo() {
  RaceTimer r(cfg());
  r.setSoloSeconds(20);
  r.setMode(Mode::Solo);
  CHECK(r.soloSeconds() == 20);
  const int64_t t = 5'000 * MS;
  CHECK(r.onButton(t) == SND_CLICK);  // press acknowledged, walk-back starts
  CHECK(r.state() == RaceState::Countdown && r.countdownValue(t) == 20);
  // walking back through the finish beam during the countdown is ignored
  CHECK(r.onTrigger({t + 2000 * MS, ROLE_FINISH, EV_BEAM}, t + 2000 * MS) == SND_NONE);
  CHECK(r.state() == RaceState::Countdown);
  // sounds: chirp at 15 / 10 / 5 left, ticks at 3 / 2 / 1, nothing in between
  int chirps = 0, ticks = 0, other = 0;
  Sound last = SND_NONE;
  for (int64_t u = t; u < t + 20000 * MS; u += 10 * MS) {
    const Sound sd = r.update(u);
    if (sd == SND_CHIRP) ++chirps;
    else if (sd == SND_TICK) ++ticks;
    else if (sd != SND_NONE) { ++other; last = sd; }
  }
  CHECK(chirps == 3 && ticks == 3 && other == 0 && last == SND_NONE);
  CHECK(r.countdownValue(t + 17500 * MS) == 3);
  CHECK(r.countdownValue(t + 19990 * MS) == 1);
  CHECK(r.update(t + 20002 * MS) == SND_GO && r.state() == RaceState::Running);
  CHECK(r.elapsedMs(t + 20002 * MS) == 2);  // clock started exactly at GO
  CHECK(r.onTrigger({t + 26500 * MS, ROLE_FINISH, EV_BEAM}, t + 26500 * MS) == SND_FINISH);
  CHECK(r.resultMs() == 6500);
  // a press during the walk-back cancels it
  const int64_t u = t + 40000 * MS;
  CHECK(r.onButton(u) == SND_CLICK);
  CHECK(r.onButton(u + 3000 * MS) == SND_CANCEL && r.state() == RaceState::Ready);
  // limits
  r.setSoloSeconds(1);   CHECK(r.soloSeconds() == 5);
  r.setSoloSeconds(500); CHECK(r.soloSeconds() == 99);
  // COUNT still counts 3 steps after SOLO was used
  r.setMode(Mode::Countdown);
  CHECK(r.onButton(u + 9000 * MS) == SND_TICK && r.countdownValue(u + 9000 * MS) == 3);
}

static void testModeOrder() {
  // one-gate kit: COUNT -> SOLO -> LAP -> COUNT; modes needing a start sensor are skipped
  CHECK(RaceTimer::firstMode(true) == Mode::Countdown);
  CHECK(RaceTimer::nextMode(Mode::Countdown, true) == Mode::Solo);
  CHECK(RaceTimer::nextMode(Mode::Solo, true) == Mode::Lap);
  CHECK(RaceTimer::nextMode(Mode::Lap, true) == Mode::Countdown);
  CHECK(RaceTimer::nextMode(Mode::Gate, true) == Mode::Countdown);  // saved from a full kit
  CHECK(!RaceTimer::modeAllowed(Mode::Gate, true) && !RaceTimer::modeAllowed(Mode::Pad, true));
  // full kit: all five, starting with GATE
  CHECK(RaceTimer::firstMode(false) == Mode::Gate);
  Mode m = Mode::Gate;
  for (int i = 0; i < 5; ++i) {
    CHECK(RaceTimer::modeAllowed(m, false));
    m = RaceTimer::nextMode(m, false);
  }
  CHECK(m == Mode::Gate);
  CHECK(!strcmp(RaceTimer::modeName(Mode::Solo), "SOLO"));
}

// ------------------------------------------------------ display / gfx ----
static std::string ascii(const FrameBuffer& fb) {
  std::string s;
  for (int y = 0; y < FrameBuffer::kHeight; ++y) {
    for (int x = 0; x < FrameBuffer::kWidth; ++x) s += fb.get(x, y) ? '#' : '.';
    s += '\n';
  }
  return s;
}

static FILE* previewOut = nullptr;
static void preview(const char* name, const FrameBuffer& fb) {
  if (!previewOut) return;
  fprintf(previewOut, "== %s\n%s", name, ascii(fb).c_str());
}

static void testGfx() {
  char b[16];
  gfx::formatFinal(b, sizeof b, 0);        CHECK(!strcmp(b, "0.00"));
  gfx::formatFinal(b, sizeof b, 9876);     CHECK(!strcmp(b, "9.87"));
  gfx::formatFinal(b, sizeof b, 99999);    CHECK(!strcmp(b, "99.99"));
  gfx::formatFinal(b, sizeof b, 100049);   CHECK(!strcmp(b, "1:40.0"));
  gfx::formatFinal(b, sizeof b, 599999);   CHECK(!strcmp(b, "9:59.9"));
  gfx::formatFinal(b, sizeof b, 754000);   CHECK(!strcmp(b, "12:34"));
  gfx::formatRunning(b, sizeof b, 12345);  CHECK(!strcmp(b, "12.3 "));
  gfx::formatRunning(b, sizeof b, 61234);  CHECK(!strcmp(b, "61.2 "));
  gfx::formatRunning(b, sizeof b, 125400); CHECK(!strcmp(b, "2:05.4"));

  // everything we ever draw must fit on 64 columns
  const char* bigs[] = {"99.99", "9:59.9", "99:59", "99.9 ", "0.00"};
  for (const char* s : bigs) CHECK(gfx::bigTextWidth(s) <= FrameBuffer::kWidth - 1);
  const char* words[] = {"GATE", "LAP", "PAD", "COUNT", "SOLO", "FALSE", "SET", "GO"};
  for (const char* s : words) CHECK(gfx::smallTextWidth(s, 2) <= FrameBuffer::kWidth);
  CHECK(gfx::smallTextWidth("S*185 OK", 1) <= FrameBuffer::kWidth - 1);
  CHECK(gfx::smallTextWidth("STEP OUT", 1) <= FrameBuffer::kWidth);
  CHECK(gfx::smallTextWidth("SOLO 60S", 1) <= FrameBuffer::kWidth - 1);
  CHECK(gfx::smallTextWidth("60 SEC", 1) <= FrameBuffer::kWidth);
  CHECK(gfx::smallTextWidth("393 IN", 1) <= FrameBuffer::kWidth);
  CHECK(gfx::bigTextWidth("60") <= FrameBuffer::kWidth);
  // READY screen: mode tag must not touch the big "0.00"
  CHECK(gfx::smallTextWidth("GATE", 1) < FrameBuffer::kWidth - 1 - gfx::bigTextWidth("0.00"));
  CHECK(gfx::smallTextWidth(RaceTimer::modeTag(Mode::Countdown), 1) <=
        gfx::smallTextWidth("GATE", 1));
  CHECK(gfx::smallTextWidth(RaceTimer::modeTag(Mode::Solo), 1) <= gfx::smallTextWidth("GATE", 1));

  // decimal point stays put between running ("12.3 ") and final ("12.34")
  FrameBuffer a, c;
  gfx::drawBigTextRight(a, 63, "12.3 ");
  gfx::drawBigTextRight(c, 63, "12.34");
  bool same = true;
  for (int y = 0; y < 16; ++y)
    for (int x = 0; x < 50; ++x) same &= a.get(x, y) == c.get(x, y);
  CHECK(same);

  // previews for the README
  struct { const char* name; const char* big; } shots[] = {
      {"final 12.34", "12.34"}, {"running 1:05.3", "1:05.3"}, {"final 9.87", "9.87"}};
  for (auto& s : shots) {
    FrameBuffer f;
    gfx::drawBigTextRight(f, 63, s.big);
    preview(s.name, f);
  }
  {
    FrameBuffer f;
    gfx::drawSmallText(f, 0, 0, "CNT", 1);
    gfx::drawSmallText(f, 0, 9, "F", 1);
    gfx::drawBigTextRight(f, 63, "0.00");
    preview("ready screen", f);
  }
  {
    FrameBuffer f;
    gfx::drawSmallTextCentered(f, 1, "COUNT", 2);
    preview("mode COUNT", f);
  }
  {
    FrameBuffer f;
    gfx::drawBigTextCentered(f, "20");
    preview("SOLO walk-back 20", f);
  }
  {
    FrameBuffer f;
    gfx::drawBigTextCentered(f, "3");
    preview("countdown 3", f);
  }
  {
    FrameBuffer f;
    gfx::drawSmallTextCentered(f, 1, "GO", 2);
    preview("GO", f);
  }
  {
    FrameBuffer f;
    gfx::drawSmallText(f, 1, 0, "F* 72 OK", 1);
    gfx::drawSmallText(f, 1, 9, "SOLO 20S", 1);
    preview("setup screen", f);
  }

  // power: worst-case "8:88.8" must be the brightest thing we draw
  FrameBuffer w;
  gfx::drawBigTextRight(w, 63, "8:88.8");
  const int worst = w.litCount();
  FrameBuffer typ;
  gfx::drawBigTextRight(typ, 63, "12.34");
  printf("lit pixels: worst '8:88.8' = %d (%.2f A at %.1f mA/px), typical '12.34' = %d (%.2f A)\n",
         worst, worst * PANEL_MA_PER_PIXEL / 1000.0, (double)PANEL_MA_PER_PIXEL, typ.litCount(),
         typ.litCount() * PANEL_MA_PER_PIXEL / 1000.0);
  CHECK(worst < 512);
}

// Reference: the scan loop of the Freetronics DMD library, transcribed.
static void dmdReference(const FrameBuffer& fb, uint8_t out[4][kP10ScanBytes]) {
  const int DisplaysTotal = PANELS_WIDE;
  std::vector<uint8_t> ram(DisplaysTotal * 64, 0xFF);  // 1 = off in DMD RAM
  for (int y = 0; y < 16; ++y)
    for (int x = 0; x < 32 * PANELS_WIDE; ++x)
      if (fb.get(x, y)) {
        const int ptr = x / 8 + y * (DisplaysTotal << 2);
        ram[ptr] &= (uint8_t)~(0x80 >> (x & 7));
      }
  const int row1 = DisplaysTotal << 4;
  const int row2 = DisplaysTotal << 5;
  const int row3 = ((DisplaysTotal << 2) * 3) << 2;
  for (int bDMDByte = 0; bDMDByte < 4; ++bDMDByte) {
    const int rowsize = DisplaysTotal << 2;
    const int offset = rowsize * bDMDByte;
    int k = 0;
    for (int i = 0; i < rowsize; i++) {
      out[bDMDByte][k++] = ram[offset + i + row3];
      out[bDMDByte][k++] = ram[offset + i + row2];
      out[bDMDByte][k++] = ram[offset + i + row1];
      out[bDMDByte][k++] = ram[offset + i];
    }
  }
}

static void testScanOrder() {
  srand(7);
  for (int trial = 0; trial < 20; ++trial) {
    FrameBuffer fb;
    for (int i = 0; i < 300; ++i) fb.set(rand() % FrameBuffer::kWidth, rand() % 16);
    uint8_t mine[4][kP10ScanBytes], ref[4][kP10ScanBytes];
    p10BuildScan(fb, mine, false, true);
    dmdReference(fb, ref);
    CHECK(memcmp(mine, ref, sizeof(mine)) == 0);
  }
  // swap option moves the left panel's data to the right panel's slot
  FrameBuffer l;
  l.set(0, 0);
  uint8_t s[4][kP10ScanBytes];
  p10BuildScan(l, s, true, false);
  CHECK(s[0][3] == 0 && s[0][(PANELS_WIDE - 1) * 16 + 3] == 0x80);
}

int main(int argc, char** argv) {
  if (argc > 1) previewOut = fopen(argv[1], "w");
  testParser();
  testDetector();
  testInputs();
  testRaceGate();
  testRaceLap();
  testRacePad();
  testRaceCountdown();
  testRaceSolo();
  testModeOrder();
  testGfx();
  testScanOrder();
  if (previewOut) fclose(previewOut);
  printf("%d checks, %d failures\n", checks, failures);
  return failures ? 1 : 0;
}
