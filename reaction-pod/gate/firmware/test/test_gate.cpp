// Unit tests for gate_core.h, run on a PC:
//   g++ -std=c++17 -O1 -Wall -Wextra -I../FinishGate test_gate.cpp -o test_gate && ./test_gate
// The TF-Luna is simulated at 250 Hz: an open field or a fence, runners crossing the beam,
// sensor noise, weak returns that drop out, and frames that arrive in bursts while the panels update.
#include <cstdio>
#include <algorithm>
#include <cstdlib>
#include <random>
#include <string>
#include <vector>

#include "gate_core.h"

using namespace fg;

static int failures = 0, checks = 0;
#define CHECK(cond, ...)                                              \
    do {                                                              \
        checks++;                                                     \
        if (!(cond)) {                                                \
            failures++;                                               \
            printf("  FAIL %s:%d: %s  ", __FILE__, __LINE__, #cond);  \
            printf(__VA_ARGS__);                                      \
            printf("\n");                                             \
        }                                                             \
    } while (0)

static std::mt19937 rng(4242);
static float noise(float sd) { return std::normal_distribution<float>(0, sd)(rng); }
static float uni() { return std::uniform_real_distribution<float>(0, 1)(rng); }

static std::vector<uint8_t> frame(uint16_t dist, uint16_t amp, uint16_t temp = 2400) {
    std::vector<uint8_t> f = {0x59, 0x59, (uint8_t)(dist & 0xFF), (uint8_t)(dist >> 8), (uint8_t)(amp & 0xFF),
                              (uint8_t)(amp >> 8), (uint8_t)(temp & 0xFF), (uint8_t)(temp >> 8), 0};
    uint8_t s = 0;
    for (int i = 0; i < 8; i++) s += f[i];
    f[8] = s;
    return f;
}

// ---------------------------------------------------------------- a scene for the sensor
// What the beam sees at time t: a runner if one is in the beam, else the background.
struct Runner { uint32_t t0, dur; uint16_t cm; };
struct Scene {
    int wallCm = 0;          // 0: open field (no return)
    float wallSeen = 1.0f;   // share of frames the wall returns (a dark fence is patchy)
    std::vector<Runner> runners;
    // returns dist, amp as the TF-Luna would
    void read(uint32_t t, uint16_t &cm, uint16_t &amp) {
        for (auto &r : runners)
            if (t >= r.t0 && t < r.t0 + r.dur) {
                cm = (uint16_t)(r.cm + noise(1.5f));
                amp = (uint16_t)(400 + 200 * uni());
                return;
            }
        if (wallCm && uni() < wallSeen) {
            cm = (uint16_t)(wallCm + noise(2.0f));
            amp = (uint16_t)(120 + 100 * uni());
        } else {
            // open field: weak return, distance meaningless (often 0)
            cm = uni() < 0.5f ? 0 : (uint16_t)(600 + 300 * uni());
            amp = (uint16_t)(20 + 60 * uni());
        }
    }
};

// Feed the lane one frame every 4 ms from t0 to t1. Returns the crossing times seen.
static std::vector<uint32_t> run(Lane &lane, Scene &sc, uint32_t t0, uint32_t t1) {
    std::vector<uint32_t> out;
    for (uint32_t t = t0; t < t1; t += 4) {
        uint16_t cm, amp;
        sc.read(t, cm, amp);
        if (lane.update(t, cm, amp)) out.push_back(lane.crossT);
    }
    return out;
}

// ---------------------------------------------------------------- tests
static void testParser() {
    printf("TF-Luna frames\n");
    LunaParser p;
    int got = 0;
    for (uint8_t b : frame(123, 456)) got += p.feed(b);
    CHECK(got == 1 && p.dist == 123 && p.amp == 456, "dist %u amp %u", p.dist, p.amp);

    // garbage, a bad checksum, then a good frame
    std::vector<uint8_t> s = {0x00, 0x59, 0x12, 0x59};
    auto bad = frame(77, 300);
    bad[8] ^= 0x55;
    s.insert(s.end(), bad.begin(), bad.end());
    auto good = frame(88, 301);
    s.insert(s.end(), good.begin(), good.end());
    got = 0;
    for (uint8_t b : s) got += p.feed(b);
    CHECK(got == 1 && p.dist == 88 && p.amp == 301, "resync: got %d dist %u", got, p.dist);
    CHECK(p.bad >= 1, "bad checksum counted");

    // a distance whose bytes are 0x59 0x59 (22873 cm) still parses
    got = 0;
    for (uint8_t b : frame(0x5959, 0x5959)) got += p.feed(b);
    CHECK(got == 1 && p.dist == 0x5959, "0x59 in data");

    // a long stream with random cuts and noise bytes: every intact frame is read
    LunaParser q;
    int sent = 0, read = 0;
    for (int i = 0; i < 2000; i++) {
        auto f = frame((uint16_t)(rng() % 800), (uint16_t)(rng() % 3000));
        if (i % 97 == 0) { q.feed(0x59); }                       // a stray header byte
        if (i % 50 == 0) f[4] ^= 0xFF;                           // corrupted frame
        else sent++;
        for (uint8_t b : f) read += q.feed(b);
    }
    CHECK(read >= sent - 25 && read <= sent, "stream: %d of %d frames read", read, sent);

    uint8_t cmd[6];
    CHECK(lunaRateCmd(cmd, 250) == 6, "cmd length");
    const uint8_t want[6] = {0x5A, 0x06, 0x03, 0xFA, 0x00, 0x5D};
    CHECK(memcmp(cmd, want, 6) == 0, "250 Hz command %02X %02X %02X %02X %02X %02X", cmd[0], cmd[1], cmd[2], cmd[3], cmd[4], cmd[5]);
    lunaRateCmd(cmd, 100);
    CHECK(cmd[3] == 100 && cmd[4] == 0 && cmd[5] == (uint8_t)(0x5A + 0x06 + 0x03 + 100), "100 Hz command");

    CHECK(frameTime(1000, 0, 4) == 1000, "no backlog");
    CHECK(frameTime(1000, 27, 4) == 988, "3 frames behind");
    CHECK(frameTime(1000, 30, 4) == 988, "partial frame ignored");
}

static void testLaneLearning() {
    printf("lane: learning what's there\n");
    {
        Lane lane; Scene sc;
        run(lane, sc, 0, 6000);
        CHECK(lane.bg == 0 && lane.threshold() == 250, "open field: bg %u thr %u", lane.bg, lane.threshold());
        CHECK(!lane.blocked() && !lane.laneBad(), "open field clear");
    }
    {
        Lane lane; Scene sc; sc.wallCm = 300;
        run(lane, sc, 0, 6000);
        CHECK(lane.bg >= 280 && lane.bg <= 300 && lane.threshold() >= 224 && lane.threshold() <= 240, "fence at 3 m: bg %u thr %u", lane.bg, lane.threshold());
    }
    {
        Lane lane; Scene sc; sc.wallCm = 200;
        auto x = run(lane, sc, 0, 6000);
        CHECK(lane.bg >= 190 && lane.bg <= 200, "fence at 2 m: bg %u", lane.bg);
        CHECK(lane.threshold() >= 150 && lane.threshold() <= 160, "fence at 2 m: thr %u", lane.threshold());
        auto y = run(lane, sc, 6000, 20000);
        CHECK(y.empty() && !lane.blocked(), "fence at 2 m: no false crossings (%zu)", y.size());
        sc.runners.push_back({21000, 80, 120});
        auto z = run(lane, sc, 20000, 23000);
        CHECK(z.size() == 1, "fence at 2 m: runner at 1.2 m seen (%zu)", z.size());
    }
    {
        // a dark fence that only returns 35 % of the time
        Lane lane; Scene sc; sc.wallCm = 220; sc.wallSeen = 0.35f;
        run(lane, sc, 0, 6000);
        auto y = run(lane, sc, 6000, 60000);
        CHECK(lane.bg > 0 && lane.threshold() < 200, "patchy fence learned: bg %u thr %u", lane.bg, lane.threshold());
        CHECK(y.empty(), "patchy fence: no false crossings (%zu)", y.size());
    }
    {
        // something right against the window
        Lane lane; Scene sc; sc.wallCm = 30;
        run(lane, sc, 0, 6000);
        CHECK(lane.laneBad(), "blocked window flagged (bg %u)", lane.bg);
    }
    {
        // runners passing while learning don't change the background
        Lane lane; Scene sc;
        for (uint32_t t = 3000; t < 30000; t += 3000) sc.runners.push_back({t, 300, 140});
        auto x = run(lane, sc, 0, 31000);
        CHECK(lane.bg == 0, "passers-by not learned (bg %u)", lane.bg);
        CHECK(x.size() == 9, "each passer is a crossing (%zu)", x.size());
    }
    {
        // someone stands in the lane, then leaves: the lane recovers
        Lane lane; Scene sc;
        sc.runners.push_back({3000, 8000, 150});
        run(lane, sc, 0, 9000);
        CHECK(lane.bg >= 140 && lane.bg <= 150, "standing person learned (bg %u)", lane.bg);
        run(lane, sc, 9000, 17000);
        CHECK(lane.bg == 0 && lane.threshold() == 250, "lane recovers after they leave (bg %u)", lane.bg);
    }
    {
        // no learning while the clock runs: a person who stops in the lane stays "in the beam"
        Lane lane; Scene sc;
        run(lane, sc, 0, 5000);
        lane.learning = false;
        sc.runners.push_back({6000, 10000, 150});
        auto x = run(lane, sc, 5000, 15000);
        CHECK(lane.bg == 0 && x.size() == 1 && lane.blocked(), "frozen while running (bg %u, %zu)", lane.bg, x.size());
    }
    {
        // sensor unplugged
        Lane lane; Scene sc;
        run(lane, sc, 0, 1000);
        CHECK(lane.alive(1000) && !lane.alive(1600), "lost after 0.5 s without frames");
        Lane never;
        CHECK(!never.alive(100), "no frames yet: not alive");
    }
}

static void testCrossings() {
    printf("lane: crossings\n");
    Lane lane; Scene sc;
    run(lane, sc, 0, 5000);
    // a fast runner: 40 ms in the beam at 2.2 m (dark clothes, far side of the lane)
    sc.runners.push_back({6001, 40, 220});
    // a single-frame glitch (a bird, a leaf): ignored
    sc.runners.push_back({8001, 4, 120});
    // two runners close together: 300 ms apart, each counted
    sc.runners.push_back({10001, 120, 100});
    sc.runners.push_back({10421, 120, 160});
    // a runner who lingers 3 s in the beam: one crossing, not several
    sc.runners.push_back({13001, 3000, 90});
    auto x = run(lane, sc, 5000, 20000);
    CHECK(x.size() == 4, "4 crossings (%zu)", x.size());
    if (x.size() == 4) {
        CHECK(x[0] >= 6001 && x[0] <= 6005, "back-dated to the first blocked frame: %u", x[0]);
        CHECK(x[1] >= 10001 && x[1] <= 10005, "second runner %u", x[1]);
        CHECK(x[2] >= 10421 && x[2] <= 10425, "close follower %u", x[2]);
        CHECK(x[3] >= 13001 && x[3] <= 13005, "lingerer %u", x[3]);
    }
    // beyond the lane: not a crossing
    Lane l2; Scene s2;
    run(l2, s2, 0, 5000);
    s2.runners.push_back({6000, 200, 270});
    CHECK(run(l2, s2, 5000, 8000).empty(), "beyond the lane is ignored");
}

static void testButton() {
    printf("button\n");
    Button b;
    auto press = [&](uint32_t t0, uint32_t ms, bool bounce) {
        Btn ev = NONE;
        for (uint32_t t = t0; t < t0 + ms + 100; t++) {
            bool down = t < t0 + ms;
            if (bounce && (t - t0 < 8 || (t >= t0 + ms && t < t0 + ms + 8))) down = (t % 2);
            Btn e = b.update(t, down);
            if (e != NONE) ev = e;
        }
        return ev;
    };
    CHECK(press(1000, 150, true) == SHORT, "short press with bounce");
    CHECK(press(3000, 1500, false) == LONG, "long press");
    CHECK(press(8000, 3500, true) == VLONG, "very long press");
    CHECK(press(15000, 10, false) == NONE, "10 ms blip ignored");
    b.update(20000, true);
    b.update(20040, true);
    CHECK(b.held(21040) == 1000 && b.isDown(), "held time %u", b.held(21040));
}

// step the gate (with an empty lane) from t0 to t1, calling goShown 15 ms after GO is decided,
// the time a 512-LED frame takes to send
static void step(Gate &g, uint32_t t0, uint32_t t1) {
    for (uint32_t t = t0; t < t1; t++) {
        g.tick(t);
        if (g.goPending && t - g.phaseT >= 15) g.goShown(t);
    }
}

static void testRace() {
    printf("gate: RACE\n");
    Gate g;
    g.seed(7);
    CHECK(g.mode == RACE && g.phase == IDLE, "starts idle in RACE");
    g.button(SHORT, 1000);
    CHECK(g.phase == COUNT, "short press starts 3-2-1");
    step(g, 1000, 3999);
    CHECK(g.phase == COUNT, "still counting at 2.999 s");
    step(g, 3999, 4001);
    CHECK(g.phase == HOLD && g.holdMs >= 500 && g.holdMs <= 1500, "SET hold %u", g.holdMs);
    uint32_t goAt = 4000 + g.holdMs;
    step(g, 4001, goAt);
    CHECK(g.phase == HOLD, "SET until the hold ends");
    step(g, goAt, goAt + 20);
    CHECK(g.phase == RUN && !g.goPending && g.startT == goAt + 15, "clock starts when GO is lit (%u)", g.startT);
    // runners crossing in the first second are ignored
    g.crossing(goAt + 500);
    CHECK(g.phase == RUN, "early crossing ignored");
    g.crossing(g.startT + 5432);
    CHECK(g.phase == IDLE && g.last.have && g.last.ms == 5432 && g.last.best && !g.last.manual, "result %u", g.last.ms);
    CHECK(g.newResult, "result flagged for the log");

    // the SET hold is random within its range, and not always the same
    uint32_t lo = 99999, hi = 0;
    for (int i = 0; i < 300; i++) {
        Gate h;
        h.seed(1000 + i * 7919);
        h.button(SHORT, 0);
        step(h, 0, 3001);
        lo = std::min(lo, h.holdMs);
        hi = std::max(hi, h.holdMs);
    }
    CHECK(lo >= 500 && hi <= 1500 && hi - lo > 800, "SET hold spread %u..%u", lo, hi);
    Gate steady;
    steady.cfg.holdMinMs = steady.cfg.holdMaxMs = 0;
    steady.button(SHORT, 0);
    step(steady, 0, 3001);
    CHECK(steady.holdMs == 0, "steady 3-2-1-GO when both holds are 0");

    // best time
    auto race = [&](Gate &h, uint32_t t0, uint32_t ms) {
        h.button(SHORT, t0);
        step(h, t0, t0 + 4600);
        uint32_t go = h.startT;
        h.crossing(go + ms);
        return h.last;
    };
    Result r = race(g, 20000, 6000);
    CHECK(!r.best && r.ms == 6000, "slower run is not best");
    r = race(g, 40000, 5000);
    CHECK(r.best && g.bestMs == 5000, "faster run is best");

    // manual stop, cancel during countdown, cancel while running
    g.button(SHORT, 60000);
    step(g, 60000, 64600);
    g.button(SHORT, g.startT + 7000);
    CHECK(g.phase == IDLE && g.last.manual && !g.last.best && g.last.ms == 7000, "manual stop");
    g.button(SHORT, 80000);
    step(g, 80000, 81500);
    g.button(SHORT, 81500);
    CHECK(g.phase == IDLE && !g.last.have, "press during countdown cancels");
    g.button(SHORT, 90000);
    step(g, 90000, 95000);
    g.button(LONG, 96000);
    CHECK(g.phase == IDLE && !g.last.have, "long press while running cancels");
    // a run that never finishes is cancelled
    g.button(SHORT, 100000);
    step(g, 100000, 105000);
    step(g, 105000, 105000 + 600001);
    CHECK(g.phase == IDLE, "10-minute run cancelled");
}

static void testSolo() {
    printf("gate: SOLO\n");
    Gate g;
    g.mode = SOLO_SHORT;
    g.button(SHORT, 0);
    CHECK(g.phase == WALK && g.walkMs() == 12000, "walk-back phase, %u ms", g.walkMs());
    g.crossing(3000);   // walking back through the beam
    CHECK(g.phase == WALK, "walking through the beam is ignored");
    step(g, 0, 11999);
    CHECK(g.phase == WALK, "walking at 11.999 s");
    step(g, 11999, 12001);
    CHECK(g.phase == COUNT && g.phaseT == 12000, "3-2-1 starts at 12 s");
    step(g, 12001, 15001);
    CHECK(g.phase == HOLD && g.phaseT == 15000, "SET at 15 s: SOLO 15 means 15 s to SET");
    g.mode = SOLO_LONG;
    CHECK(g.walkMs() == 27000, "SOLO 30 walk %u", g.walkMs());
}

static void testLap() {
    printf("gate: LAP\n");
    Gate g;
    g.mode = LAP;
    g.crossing(500);
    CHECK(g.phase == IDLE, "not armed: crossing ignored");
    g.button(SHORT, 1000);
    CHECK(g.phase == ARMED, "short press arms");
    g.crossing(2000);
    CHECK(g.phase == RUN && g.startT == 2000 && !g.goPending, "first crossing starts the clock");
    g.crossing(4500);
    CHECK(g.phase == RUN, "a second crossing within 3 s is ignored");
    g.crossing(2000 + 12345);
    CHECK(g.phase == IDLE && g.last.ms == 12345 && g.last.best, "lap %u", g.last.ms);
    g.crossing(20000);
    CHECK(g.phase == IDLE, "not re-armed until pressed");
    g.button(SHORT, 21000);
    g.button(SHORT, 21500);
    CHECK(g.phase == IDLE, "press while armed disarms");
}

static void testModesAndBrightness() {
    printf("gate: modes and brightness\n");
    Gate g;
    g.last.have = true;
    g.bestMs = 1234;
    const Mode order[] = {SOLO_SHORT, SOLO_LONG, LAP, RACE};
    for (Mode m : order) {
        g.button(LONG, 1000);
        CHECK(g.mode == m, "mode %d", g.mode);
    }
    CHECK(!g.last.have && g.bestMs == 0, "mode change clears the result and best");
    CHECK(g.banner == MODE_BANNER && g.bannerOn(2999) && !g.bannerOn(3000), "mode banner for 2 s");
    for (int i = 0; i < 4; i++) g.button(VLONG, 5000);
    CHECK(g.bright == 0 && g.banner == BRIGHT_BANNER, "brightness cycles back to 100 %%");
    g.button(VLONG, 5000);
    CHECK(g.bright == 1 && BRIGHT_PCT[g.bright] == 60, "next brightness 60 %%");
    char buf[12];
    CHECK(std::string(modeName(SOLO_LONG, g.cfg, buf)) == "SOLO 30" && std::string(modeName(LAP, g.cfg, buf)) == "LAP", "mode names");
}

static void testFormat() {
    printf("time format\n");
    char b[12];
    struct { uint32_t ms; bool tenths; const char *want; } cases[] = {
        {5270, false, "5.27"}, {12345, false, "12.34"}, {12349, false, "12.34"}, {99999, false, "99.99"},
        {100000, false, "100.0"}, {123456, false, "123.4"}, {12399, true, "12.3"}, {950, true, "0.9"},
        {0, false, "0.00"}, {5000000, false, "999.9"},
    };
    for (auto &c : cases) {
        formatTime(b, c.ms, c.tenths);
        CHECK(std::string(b) == c.want, "%u -> %s (want %s)", c.ms, b, c.want);
    }
}

static void testFonts() {
    printf("fonts\n");
    CHECK(Screen::textW("12.34", TIME_FONT) == 30, "12.34 is %d wide", Screen::textW("12.34", TIME_FONT));
    CHECK(Screen::textW("123.4", TIME_FONT) <= 31, "123.4 fits beside the status dot");
    CHECK(Screen::textW("SET", TIME_FONT) <= 32 && Screen::textW("GO", BIG_FONT) <= 32 && Screen::textW("30", BIG_FONT) <= 32, "big words fit");
    for (const char *s : {"0123456789", "SETGOLAP-"}) {
        for (const char *p = s; *p; p++) CHECK(segGlyph(*p) != 0, "seven-segment glyph for %c", *p);
    }
    for (const char *s : {"RACE", "SOLO 15", "SOLO 30", "LAP", "READY", "BLOCKED", "NO LIDAR", "WINDOW", "MODE", "BRIGHT", "LET GO", "ARMED", "GATE", "100%"}) {
        CHECK(Screen::smallW(s) <= 32, "'%s' fits one line (%d)", s, Screen::smallW(s));
        for (const char *p = s; *p; p++) CHECK(*p == ' ' || smallGlyph(*p) != 0, "small glyph for %c", *p);
    }
    // times: the decimal point sits on columns 15-16, where the panels meet
    for (const char *t : {"12.34", "9.87", "8.3", "45.6"}) {
        Screen d;
        d.clear();
        d.timeText(t, GREEN);
        bool dotOk = d.px[15][15] == GREEN && d.px[15][16] == GREEN && d.px[14][15] == GREEN && d.px[13][15] == BLACK;
        bool gaps = true;   // columns 14 and 17 are the gaps either side of the point
        for (int y = 0; y < H; y++) gaps &= d.px[y][14] == BLACK && d.px[y][17] == BLACK;
        CHECK(dotOk && gaps, "%s: point on the seam", t);
        int lo = W, hi = -1;
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++)
                if (!(d.px[y][x] == BLACK)) { lo = std::min(lo, x); hi = std::max(hi, x); }
        CHECK(lo >= 0 && hi <= W - 2, "%s stays clear of the status dot (%d..%d)", t, lo, hi);
    }
    {
        Screen d;
        d.clear();
        d.timeText("123.4", GREEN);
        CHECK(d.lit() > 100 && d.px[0][31] == BLACK, "123.4 is centred");
    }
    // every small glyph is distinct
    std::string all = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    for (size_t i = 0; i < all.size(); i++)
        for (size_t j = i + 1; j < all.size(); j++)
            CHECK(smallGlyph(all[i]) != smallGlyph(all[j]), "%c and %c look the same", all[i], all[j]);
    // digit 8 lights every segment: a full 6 x 16 outline with a 2-row bar across the middle
    Screen s;
    s.clear();
    s.segChar(0, 0, '8', TIME_FONT, WHITE);
    CHECK(s.lit() == 6 * 16 - 2 * 5 - 2 * 5, "8 lights %d pixels", s.lit());
    s.clear();
    s.segChar(0, 0, '1', TIME_FONT, WHITE);
    CHECK(s.lit() == 2 * 16 && s.px[0][5] == WHITE && s.px[15][4] == WHITE && s.px[0][0] == BLACK, "1 is the right-hand bars");
}

static void testRender() {
    printf("what the panels show\n");
    Screen s;
    Gate g;
    Lane lane; Scene sc;
    run(lane, sc, 0, 5000);
    render(s, g, lane, 5000, 0);
    CHECK(s.px[0][31] == GREEN, "status dot green when clear");
    bool green = false, cyan = false;
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W - 1; x++) { green |= s.px[y][x] == GREEN; cyan |= s.px[y][x] == CYAN; }
    CHECK(green && cyan, "RACE / READY");
    render(s, g, lane, 5700, 0);
    CHECK(s.px[0][31] == BLACK || s.px[0][31] == ORANGE, "status dot blinks orange when the sensor stops");
    render(s, g, lane, 5000, 1500);
    int lit = s.lit();
    CHECK(lit > 20, "holding the button previews the next mode (%d lit)", lit);

    g.button(SHORT, 6000);
    render(s, g, lane, 6100, 0);
    CHECK(s.px[0][11] == RED, "3 is red");
    render(s, g, lane, 8100, 0);
    CHECK(s.px[0][20] == YELLOW && s.px[0][11] == BLACK, "1 is yellow");
    step(g, 6000, 9001);
    render(s, g, lane, 9001, 0);
    CHECK(s.px[0][6] == AMBER, "SET");
    step(g, 9001, 9000 + 3000);
    CHECK(g.phase == RUN, "running");
    render(s, g, lane, g.startT + 100, 0);
    CHECK(s.px[15][6] == GREEN, "GO");
    render(s, g, lane, g.startT + 2500, 0);
    CHECK(s.px[0][31] == BLACK && s.lit() > 40, "running time, no status dot");
    g.crossing(g.startT + 7890);
    render(s, g, lane, g.last.at + 300, 0);
    CHECK(s.lit() <= 1, "result flashes");
    render(s, g, lane, g.last.at + 2000, 0);
    int goldPx = 0;
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W - 1; x++) goldPx += s.px[y][x] == YELLOW;
    CHECK(goldPx > 100, "first result is a best: gold (%d px)", goldPx);
}

static void testPanels() {
    printf("panels and power\n");
    for (int first = 0; first <= 1; first++)
        for (uint8_t L = 0; L < LAYOUTS; L++) {
            std::vector<int> seen(NLED + first, 0);
            bool ok = true;
            for (int y = 0; y < H; y++)
                for (int x = 0; x < W; x++) {
                    int i = pixelIndex(x, y, L, first);
                    if (i < first || i >= NLED + first || seen[i]++) ok = false;
                    if (((x < 16) != (i < first + 256)) != bool(L & 8)) ok = false;
                }
            CHECK(ok, "layout %u (booster %d): every pixel maps to its own LED on the right panel", L, first);
        }
    CHECK(pixelIndex(0, 0, 0) == 0 && pixelIndex(1, 0, 0) == 1 && pixelIndex(0, 1, 0) == 31 && pixelIndex(16, 0, 0) == 256, "rows serpentine");
    CHECK(pixelIndex(0, 1, 1) == 1 && pixelIndex(1, 0, 1) == 31 && pixelIndex(1, 15, 1) == 16, "columns serpentine");
    CHECK(pixelIndex(15, 0, 2) == 0 && pixelIndex(0, 15, 4) == 0 && pixelIndex(0, 0, 0, 1) == 1, "mirrors and booster");
    CHECK(pixelIndex(16, 0, 8) == 0 && pixelIndex(0, 0, 8) == 256, "first panel on the right");

    Screen s;
    s.clear();
    float k = frameScale(s, 1.0f, 2500, 14, 0.8f);
    CHECK(k == 1.0f, "dark frame: full level");
    s.rect(0, 0, W, H, WHITE);
    k = frameScale(s, 1.0f, 2500, 14, 0.8f);
    float ma = frameMilliamps(s, k, 14, 0.8f);
    CHECK(ma <= 2501 && ma > 2450, "all white held to the cap: %.0f mA at %.3f", ma, k);
    s.clear();
    s.segText("12.34", TIME_FONT, GREEN);
    float full = frameMilliamps(s, 1.0f, 14, 0.8f);
    k = frameScale(s, 1.0f, 2500, 14, 0.8f);
    printf("    a time in green: %d LEDs lit, %.0f mA uncapped, shown at %.0f %%\n", s.lit(), full, k * 100);
    CHECK(k > 0.6f && k <= 1.0f, "a time is shown at %.2f", k);
    s.clear();
    s.segText("GO", BIG_FONT, GREEN);
    k = frameScale(s, 1.0f, 2500, 14, 0.8f);
    printf("    GO: %d LEDs lit, shown at %.0f %%\n", s.lit(), k * 100);
    k = frameScale(s, 0.12f, 2500, 14, 0.8f);
    CHECK(k == 0.12f, "a low level is never raised");

    uint8_t out[(NLED + 1) * 3];
    s.clear();
    s.set(0, 0, RGB{200, 100, 50});
    toStrip(s, 0, 0.5f, out, 1);
    CHECK(out[0] == 0 && out[3] == 100 && out[4] == 50 && out[5] == 25, "strip bytes, scaled, after the booster LED");
}

// The whole timer, end to end: frames arrive in bursts while the panels update (every 40 ms
// the loop is busy for 15 ms), and are back-dated with frameTime(). Times must match the truth.
static void testEndToEnd() {
    printf("end to end\n");
    for (int trial = 0; trial < 40; trial++) {
        Gate g; Lane lane; Scene sc;
        g.seed(99 + trial);
        if (trial % 3 == 1) sc.wallCm = 230;
        uint32_t trueMs = 2500 + (uint32_t)(uni() * 20000);
        std::vector<uint32_t> pending;          // frame times not yet read
        uint32_t lastShow = 0, busyUntil = 0, goTruth = 0;
        bool pressed = false;
        for (uint32_t t = 0; t < 40000; t++) {
            if (t % 4 == 0) pending.push_back(t);                 // the sensor sends a frame
            if (!pressed && t >= 5000) { g.button(SHORT, t); pressed = true; }
            if (t < busyUntil) continue;                          // panels updating: nothing is read
            lane.learning = g.phase != RUN;
            for (size_t i = 0; i < pending.size(); i++) {
                uint16_t cm, amp;
                sc.read(pending[i], cm, amp);
                uint32_t ft = frameTime(t, (int)(pending.size() - 1 - i) * 9, 4);
                if (lane.update(ft, cm, amp)) g.crossing(lane.crossT);
            }
            pending.clear();
            g.tick(t);
            if (g.goPending || t - lastShow >= 40) {
                lastShow = t;
                busyUntil = t + 15;
                if (g.goPending) {
                    g.goShown(t + 15);
                    goTruth = t + 15;
                    sc.runners.push_back({goTruth + trueMs, 60, (uint16_t)(60 + uni() * 120)});
                }
            }
        }
        CHECK(g.last.have, "trial %d: finished", trial);
        int32_t err = (int32_t)g.last.ms - (int32_t)trueMs;
        CHECK(g.startT == goTruth && err >= 0 && err <= 8, "trial %d: %u ms vs truth %u (err %d)", trial, g.last.ms, trueMs, err);
    }
}

int main() {
    testParser();
    testLaneLearning();
    testCrossings();
    testButton();
    testRace();
    testSolo();
    testLap();
    testModesAndBrightness();
    testFormat();
    testFonts();
    testRender();
    testPanels();
    testEndToEnd();
    printf("\n%d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
