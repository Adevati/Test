// Unit tests for stick_core.h, run on a PC:
//   g++ -std=c++17 -O1 -Wall -Wextra -I../LightStick3 test_core.cpp -o test_core && ./test_core
// (the same tests as the v2 stick: v3 keeps its hit detection unchanged)
// The IMU is simulated: a standing stick that tips, and a hanging stick that
// swings as a pendulum, with sensor noise, gyro bias and the MPU-6050's 42 Hz filter.
// Build with -DSENSOR_LSM6DS to simulate the LSM6DSOX / LSM6DS3TR-C instead:
// its gyro filter is wider (about 67 Hz), so more of a knock gets through.
#include <cstdio>
#include <cstdlib>
#include <random>
#include <vector>

#include "stick_core.h"

using namespace ls;

static int failures = 0, checks = 0;
#define CHECK(cond, ...)                                     \
    do {                                                     \
        checks++;                                            \
        if (!(cond)) {                                       \
            failures++;                                      \
            printf("  FAIL %s:%d: %s  ", __FILE__, __LINE__, #cond); \
            printf(__VA_ARGS__);                             \
            printf("\n");                                    \
        }                                                    \
    } while (0)

static std::mt19937 rng(12345);
static float noise(float sd) { return std::normal_distribution<float>(0, sd)(rng); }
static const float D2R = 1 / RAD2DEG;
static const V3 BIAS = v3(2.5f, -1.8f, 0.9f);   // a typical MPU-6050 gyro bias, deg/s

// ---------------------------------------------------------------- sensor model
struct Sensor {
    V3 lp;   // gyro after the sensor's filter
    // tilt about X: theta (deg), rate (deg/s). hanging flips the stick upside down.
    Sample read(uint32_t t, float theta, float rate, bool hanging, V3 extraAcc = V3()) {
        float th = theta * D2R;
        Sample s;
        s.t = t;
        // specific force in sensor axes (up = +Z): standing reads +1 g on Z, hanging -1 g
        s.acc = hanging ? v3(0, sinf(th), -cosf(th)) : v3(0, sinf(th), cosf(th));
        s.acc = s.acc + extraAcc + v3(noise(0.003f), noise(0.003f), noise(0.003f));
        V3 g = v3(rate, 0, 0);
#ifdef SENSOR_LSM6DS
        lp = lp + (g - lp) * 0.88f;                     // first-order 67 Hz at 200 Hz
#else
        lp = lp + (g - lp) * 0.57f;                     // first-order 42 Hz at 200 Hz
#endif
        s.gyro = lp + BIAS + v3(noise(0.3f), noise(0.3f), noise(0.3f));
        return s;
    }
};

// A hanging stick: pendulum at f Hz with light damping. Impulses change the rate.
struct Pendulum {
    float phi = 0, rate = 0;    // deg, deg/s
    float f = 0.93f, damp = 0.05f;
    void step(float dt) {
        float W = 2 * 3.14159265f * f;
        float acc = -W * W * sinf(phi * D2R) * RAD2DEG - damp * rate;
        rate += acc * dt;
        phi += rate * dt;
    }
};

// ---------------------------------------------------------------- helpers
struct Stick {
    Motion m;
    Ground g;
    Rig r;
    Sensor s;
    Stick() { m.bias = BIAS; }
    Event feed(const Sample &x) {
        m.update(x);
        return m.hanging() ? r.update(m) : g.update(m);
    }
};

static void testBiasCal() {
    printf("bias calibration\n");
    BiasCal c;
    Sensor s;
    for (int i = 0; i < 100; i++) c.add(s.read(i * 5, 0, 0, false));
    CHECK(c.ok(), "still stick should calibrate");
    CHECK(len(c.result() - BIAS) < 0.3f, "bias error %.2f", len(c.result() - BIAS));
    BiasCal c2;
    Sensor s2;
    for (int i = 0; i < 100; i++) c2.add(s2.read(i * 5, 10 * sinf(i * 0.2f), 40 * cosf(i * 0.2f), false));
    CHECK(!c2.ok(), "a moving stick must not calibrate");
}

static void testGroundReadyAndHit() {
    printf("ground: ready, slap, reaction time\n");
    Stick k;
    uint32_t t = 0;
    for (; t < 1500; t += 5) k.feed(k.s.read(t, 0, 0, false));
    CHECK(k.g.ready(k.m), "upright and still for 1.5 s: ready (tilt %.1f, still %u ms)", k.m.tilt, k.m.stillFor());
    CHECK(k.g.level(k.m), "level");
    k.g.light(t);
    uint32_t lit = t, slapAt = t + 350;
    // inverted pendulum about the foot edge after a slap of 2.2 rad/s
    float th = 0, w = 0;
    Event hit;
    for (; t < lit + 2000; t += 5) {
        if (t == slapAt) w = 2.2f;
        if (t >= slapAt) { w += 45 * sinf(th) * 0.005f; th += w * 0.005f; if (th > 1.58f) { th = 1.58f; w = 0; } }
        Event e = k.feed(k.s.read(t, th * RAD2DEG, w * RAD2DEG, false));
        if (e.kind != Ev::None) hit = e;
    }
    CHECK(hit.kind == Ev::Hit, "a slap must count");
    CHECK(abs((int)hit.reactionMs - 350) <= 15, "reaction %u ms, slap at 350 ms", hit.reactionMs);
    CHECK(k.g.down && !k.g.ready(k.m), "lying: not ready");
}

static void testGroundBumpThenSlap() {
    printf("ground: a bump that settles doesn't count, and doesn't spoil the time\n");
    Stick k;
    uint32_t t = 0;
    for (; t < 1500; t += 5) k.feed(k.s.read(t, 0, 0, false));
    k.g.light(t);
    uint32_t lit = t;
    Event got;
    // a kid lands on the mat nearby: it rocks to 6 degrees and back over 0.6 s
    for (; t < lit + 1600; t += 5) {
        float u = (t - lit) / 600.0f;
        float th = (u < 1) ? 6 * sinf(3.14159f * u) : 0;
        float rate = (u < 1) ? 6 * 3.14159f / 0.6f * cosf(3.14159f * u) : 0;
        Event e = k.feed(k.s.read(t, th, rate, false));
        if (e.kind != Ev::None) got = e;
    }
    CHECK(got.kind == Ev::None, "a 6 degree rock is not a hit");
    // then the real slap at 1600 ms
    float th = 0, w = 2.0f;
    for (; t < lit + 3000; t += 5) {
        w += 45 * sinf(th) * 0.005f;
        th += w * 0.005f;
        if (th > 1.58f) { th = 1.58f; w = 0; }
        Event e = k.feed(k.s.read(t, th * RAD2DEG, w * RAD2DEG, false));
        if (e.kind != Ev::None) got = e;
    }
    CHECK(got.kind == Ev::Hit && abs((int)got.reactionMs - 1600) <= 15, "reaction %u, expected 1600", got.reactionMs);
}

static void testGroundWindAndLevel() {
    printf("ground: blown over while dark, stood up again, leaning\n");
    Stick k;
    uint32_t t = 0;
    for (; t < 1200; t += 5) k.feed(k.s.read(t, 0, 0, false));
    Event got;
    float th = 0, w = 0.3f;
    for (; t < 2500; t += 5) {
        w += 45 * sinf(th) * 0.005f;
        th += w * 0.005f;
        if (th > 1.58f) { th = 1.58f; w = 0; }
        Event e = k.feed(k.s.read(t, th * RAD2DEG, w * RAD2DEG, false));
        if (e.kind != Ev::None) got = e;
    }
    CHECK(got.kind == Ev::FellUnlit, "falling while dark is reported, not counted");
    for (; t < 3000; t += 5) k.feed(k.s.read(t, 0, 0, false));   // stood up, still for 0.5 s
    CHECK(!k.g.ready(k.m), "needs 1 s still");
    for (; t < 3700; t += 5) k.feed(k.s.read(t, 0, 0, false));
    CHECK(k.g.ready(k.m), "ready again");
    Stick lean;
    for (t = 0; t < 1500; t += 5) lean.feed(lean.s.read(t, 6, 0, false));
    CHECK(!lean.g.level(lean.m) && !lean.g.ready(lean.m), "a 6 degree lean isn't level (tilt %.1f)", lean.m.tilt);
}

// Run a hanging stick. slaps: (time, delta deg/s). Returns the event, if any.
struct RigRun {
    Stick k;
    Pendulum p;
    uint32_t t = 0;
    Event ev;
    uint32_t evAt = 0;
    void run(uint32_t until, const std::vector<std::pair<uint32_t, float>> &kicks, float knockAt = -1) {
        for (; t < until; t += 5) {
            for (auto &q : kicks) if (q.first == t) p.rate += q.second;
            p.step(0.005f);
            float rate = p.rate;
            if (knockAt >= 0 && t >= knockAt && t < knockAt + 40) {
                float u = (t - knockAt) / 1000.0f;   // a knock rings at 60 Hz and dies in 20 ms
                rate += 150 * expf(-u / 0.010f) * sinf(2 * 3.14159f * 60 * u + 1.2f);
            }
            Event e = k.feed(k.s.read(t, p.phi, rate, true));
            if (e.kind != Ev::None && ev.kind == Ev::None) { ev = e; evAt = t; }
        }
    }
};

static void testRigSlap() {
    printf("rig: hanging, ready, slap\n");
    RigRun r;
    r.k.r.jumpDps = 45;
    r.run(1000, {});
    CHECK(r.k.m.hanging(), "hanging (tilt %.0f)", r.k.m.tilt);
    CHECK(r.k.r.ready(r.k.m), "still for 0.5 s: ready");
    r.k.r.light(r.t);
    uint32_t lit = r.t;
    r.run(lit + 1500, {{lit + 420, 70.0f}});
    CHECK(r.ev.kind == Ev::Hit, "a 70 deg/s slap counts at 45");
    CHECK(abs((int)r.ev.reactionMs - 420) <= 12, "reaction %u, slap at 420", r.ev.reactionMs);
    CHECK(r.evAt - (lit + 420) <= 160, "decided %u ms after the slap", r.evAt - (lit + 420));
    CHECK(!r.k.r.ready(r.k.m), "swinging right after a hit: not ready yet");
}

static void testRigThresholdEdge() {
    printf("rig: just over and just under the threshold\n");
    for (float kick : {52.0f, 36.0f}) {
        RigRun r;
        r.k.r.jumpDps = 45;
        r.run(1000, {});
        r.k.r.light(r.t);
        r.run(r.t + 1500, {{r.t + 300, kick}});
        if (kick > 45) CHECK(r.ev.kind == Ev::Hit, "%.0f deg/s counts at 45", kick);
        else CHECK(r.ev.kind == Ev::None, "%.0f deg/s doesn't count at 45", kick);
    }
}

static void testRigAlreadySwinging() {
    printf("rig: already swinging 30 degrees\n");
    RigRun r;
    r.k.r.jumpDps = 70;
    r.p.phi = 30;
    r.run(4000, {});
    r.k.r.light(r.t);
    uint32_t lit = r.t;
    r.run(lit + 20000, {});
    CHECK(r.ev.kind == Ev::None, "20 s of smooth swinging is never a hit");
    CHECK(r.k.r.peak2s < 10, "smooth swing jump %.1f should be tiny", r.k.r.peak2s);
    CHECK(r.k.r.ready(r.k.m), "swinging, but ready after the shake time");
    uint32_t slap = r.t + 135;   // on a 5 ms sample
    r.run(r.t + 1500, {{slap, 110.0f}});
    CHECK(r.ev.kind == Ev::Hit, "a slap on a swinging stick counts");
    CHECK(abs((int)(r.ev.reactionMs - (slap - lit))) <= 12, "reaction %u vs %u", r.ev.reactionMs, slap - lit);
}

static void testRigJoltAndKnock() {
    printf("rig: bar jolt and a knock\n");
    RigRun a;
    a.k.r.jumpDps = 45;
    a.run(1000, {});
    a.k.r.light(a.t);
    a.run(a.t + 1500, {{a.t + 300, 20.0f}});
    CHECK(a.ev.kind == Ev::None, "a 0.1 m/s bar jolt (20 deg/s) is not a hit at 45");
    RigRun b;
    b.k.r.jumpDps = 45;
    b.run(1000, {});
    b.k.r.light(b.t);
    b.run(b.t + 1500, {}, b.t + 300);
    CHECK(b.ev.kind == Ev::None, "a knock that rings out is not a hit");
    CHECK(b.k.r.lastReject == 1, "rejected because it didn't persist (got %d)", b.k.r.lastReject);
}

static void testRigVeto() {
    printf("rig: both sticks jump together = the bar moved\n");
    RigRun a, b;
    a.k.r.jumpDps = b.k.r.jumpDps = 45;
    a.run(1000, {});
    b.run(1000, {});
    a.k.r.light(a.t);
    uint32_t jolt = a.t + 300;
    // step both in lock-step so B's announcements reach A on time (3 ms radio)
    std::vector<std::pair<uint32_t, float>> pending;
    for (uint32_t t = a.t; t < jolt + 1500; t += 5) {
        a.run(t + 5, {{jolt, 75.0f}});
        b.run(t + 5, {{jolt + 10, 70.0f}});
        float mag;
        if (b.k.r.takeAnnounce(mag)) a.k.r.peerJump(t + 3, mag);
    }
    CHECK(a.ev.kind == Ev::None, "vetoed by the other stick");
    CHECK(a.k.r.lastReject == 2, "reason: veto (got %d)", a.k.r.lastReject);

    // the same slap on A alone still counts, even if B twitches a little
    RigRun c, d;
    c.k.r.jumpDps = d.k.r.jumpDps = 45;
    c.run(1000, {});
    d.run(1000, {});
    c.k.r.light(c.t);
    uint32_t slap = c.t + 300;
    for (uint32_t t = c.t; t < slap + 1500; t += 5) {
        c.run(t + 5, {{slap, 90.0f}});
        d.run(t + 5, {{slap + 15, 14.0f}});
        float mag;
        if (d.k.r.takeAnnounce(mag)) c.k.r.peerJump(t + 3, mag);
    }
    CHECK(c.ev.kind == Ev::Hit, "a real slap with a small twitch on the other stick counts");
}

static void testRigShakingRaisesThreshold() {
    printf("rig: a shaking rig raises the threshold\n");
    RigRun r;
    r.k.r.jumpDps = 45;
    std::vector<std::pair<uint32_t, float>> kicks;
    for (uint32_t t = 100; t < 12000; t += 100) kicks.push_back({t, (rng() % 2 ? 1 : -1) * (12.0f + rng() % 10)});
    r.run(12000, kicks);
    CHECK(r.k.r.bg > 10, "background %.1f", r.k.r.bg);
    CHECK(r.k.r.thr() > 45, "threshold raised to %.0f", r.k.r.thr());
    CHECK(r.k.r.ready(r.k.m), "ready despite the shaking (after the shake time)");
    r.k.r.light(r.t);
    uint32_t lit = r.t;
    std::vector<std::pair<uint32_t, float>> more;
    for (uint32_t t = lit + 50; t < lit + 3000; t += 100) more.push_back({t, (rng() % 2 ? 1 : -1) * (12.0f + rng() % 10)});
    auto withSlap = more;
    withSlap.push_back({lit + 1205, 160.0f});
    r.run(lit + 3000, withSlap);
    CHECK(r.ev.kind == Ev::Hit, "a hard slap still counts on a shaking rig");
}

static void testTuner() {
    printf("rig tuning\n");
    Tuner tu;
    tu.startQuiet(0);
    for (uint32_t t = 0; t < 61000; t += 5) tu.update(t, (t % 1000 == 0) ? 22.0f : 3.0f);
    CHECK(tu.mode == Tuner::Off && fabsf(tu.quietMax - 22) < 0.01f, "quiet max %.1f", tu.quietMax);
    tu.startSlaps();
    float peaks[5] = {120, 95, 140, 88, 101};
    uint32_t t = 0;
    for (float pk : peaks) {
        for (int i = 0; i < 40; i++, t += 5) tu.update(t, i < 4 ? pk * (i + 1) / 4 : 2);
        t += 500;
    }
    CHECK(tu.slaps == 5 && fabsf(tu.slapMin - 88) < 0.01f, "slaps %d, weakest %.1f", tu.slaps, tu.slapMin);
    CHECK(fabsf(tu.suggestion() - 55) < 0.01f, "suggestion %.1f", tu.suggestion());
}

static void testPower() {
    printf("LED current cap\n");
    std::vector<uint8_t> f(105 * 3, 255);
    float k = powerScale(f.data(), 105, 1200, 13, 0.6f);
    for (auto &c : f) c = (uint8_t)(c * k);
    float ma = frameMilliamps(f.data(), 105, 13, 0.6f);
    CHECK(ma <= 1200.5f && ma > 1100, "full white scaled to %.0f mA (k %.2f)", ma, k);
    std::vector<uint8_t> dim(105 * 3, 10);
    CHECK(powerScale(dim.data(), 105, 1200, 13, 0.6f) == 1.0f, "a dim frame isn't scaled");
}

static void setRings(StickView *s, int n, bool ready) {
    for (int i = 0; i < n; i++) {
        s[i] = StickView();
        s[i].id = (uint16_t)(10 * (i + 1));
        s[i].online = true;
        s[i].ready = ready;
    }
}

// Runs a one-at-a-time drill (random or in turn), hitting each light after `react` ms. Returns the rings lit.
static std::vector<int> runSingle(Drill &d, DrillMode m, int nHits, StickView *s, int n, uint32_t &t) {
    std::vector<int> order;
    Drill::Outs o = d.start(t, m, nHits, 0, false, PROFILES[1]);
    CHECK(o.n == 1 && o.o[0].kind == Drill::Out::Countdown, "starts with the countdown");
    while (d.st != Drill::Done && t < 200000) {
        t += 10;
        o = d.tick(t, s, n);
        const Drill::Out *l = o.find(Drill::Out::Light);
        if (!l) continue;
        CHECK(o.count(Drill::Out::Light) == 1, "one ring at a time");
        CHECK(t >= 3000, "nothing lights during the countdown");
        CHECK(l->timeoutMs == PROFILES[1].timeoutMs && l->team < 0, "a reaction target: the age's time, no team");
        order.push_back(l->stick);
        Drill::Outs r = d.result(l->stick, l->litSeq, true, 400 + (uint32_t)order.size() * 10, t + 400);
        CHECK(d.result(l->stick, l->litSeq, true, 999, t + 410).n == 0, "a repeated result is ignored");
        if ((int)order.size() == nHits) CHECK(r.find(Drill::Out::Finish) && r.find(Drill::Out::Finish)->celebrate,
                                              "finishes after %d, and every ring celebrates", nHits);
        else CHECK(r.n == 0, "no orders between targets (%d)", r.n);
        t += 400;
    }
    return order;
}

static void testDrill() {
    StickView s[3];
    setRings(s, 2, true);
    uint32_t t = 0;

    printf("drill, random: either ring, the same one at most 3 times running\n");
    Drill d;
    d.seed(7);
    std::vector<int> order = runSingle(d, DM_RANDOM, 30, s, 2, t);
    int run = 1, longest = 1, repeats = 0, uses[2] = {0, 0};
    for (size_t i = 0; i < order.size(); i++) {
        uses[order[i]]++;
        if (i && order[i] == order[i - 1]) { run++; repeats++; } else run = 1;
        if (run > longest) longest = run;
    }
    CHECK(order.size() == 30 && d.hits == 30 && d.misses == 0, "lights %zu hits %d", order.size(), d.hits);
    CHECK(longest <= 3, "never the same ring 4 times in a row (longest run %d)", longest);
    CHECK(repeats > 3, "but it does repeat, so you can't guess the next (%d repeats)", repeats);
    CHECK(uses[0] > 8 && uses[1] > 8, "both rings get used (%d, %d)", uses[0], uses[1]);
    CHECK(d.best() == 410 && d.average() == 555, "best %u average %u", d.best(), d.average());

    printf("drill, in turn: 1, 2, 1, 2, skipping one that isn't ready\n");
    Drill q;
    q.seed(5);
    t = 0;
    order = runSingle(q, DM_SEQUENCE, 6, s, 2, t);
    CHECK(order.size() == 6, "6 lights (%zu)", order.size());
    for (size_t i = 0; i < order.size(); i++) CHECK(order[i] == (int)(i % 2), "light %zu on ring %d", i, order[i]);
    setRings(s, 3, true);
    s[1].ready = false;
    t = 0;
    order = runSingle(q, DM_SEQUENCE, 4, s, 3, t);
    CHECK(order.size() == 4 && order[0] == 0 && order[1] == 2 && order[2] == 0 && order[3] == 2,
          "3 rings, the middle one not ready: 1, 3, 1, 3");
    setRings(s, 2, true);
    // ring 2 is still settling when its turn comes: it waits for it, rather than lighting ring 1 again
    Drill w;
    w.seed(2);
    t = 0;
    w.start(t, DM_SEQUENCE, 4, 0, false, PROFILES[1]);
    int firstLit = -1, nextLit = -1;
    uint32_t hitAt = 0, nextAt = 0;
    for (; t < 30000 && nextLit < 0; t += 10) {
        Drill::Outs ow = w.tick(t, s, 2);
        const Drill::Out *l = ow.find(Drill::Out::Light);
        if (l && firstLit < 0) {
            firstLit = l->stick;
            w.result(l->stick, l->litSeq, true, 500, t + 500);
            t += 500;
            hitAt = t;
            s[1].ready = false;
        } else if (l) {
            nextLit = l->stick;
            nextAt = t;
        }
        if (firstLit >= 0 && t >= hitAt + 2500) s[1].ready = true;
    }
    CHECK(firstLit == 0 && nextLit == 1 && nextAt >= hitAt + 2500, "in turn waits for ring 2 (lit %d at +%u ms)", nextLit,
          nextAt - hitAt);
    setRings(s, 2, true);

    printf("drill: waits for a ready ring, and a lost result is a miss\n");
    Drill e;
    e.seed(3);
    setRings(s, 2, false);
    t = 0;
    e.start(t, DM_RANDOM, 2, 0, false, PROFILES[0]);
    bool any = false;
    for (; t < 6000; t += 10) any |= e.tick(t, s, 2).n > 0;
    CHECK(!any, "nothing ready: nothing lights");
    CHECK(e.waitingForStick, "says it's waiting");
    s[1].ready = true;
    Drill::Outs o = e.tick(t, s, 2);
    CHECK(o.find(Drill::Out::Light, 1), "lights the ready one");
    bool off = false;
    for (t += 10; t < 20000 && e.st == Drill::Lit; t += 10) off |= e.tick(t, s, 2).find(Drill::Out::Off, 1) != nullptr;
    CHECK(e.misses == 1 && off, "no answer within the timeout: a miss, and it's turned off");

    printf("drill, beat the clock: both light at once and run down together\n");
    setRings(s, 2, true);
    Drill c;
    c.seed(9);
    t = 0;
    c.start(t, DM_CLOCK, 10, 20000, false, PROFILES[1]);
    for (t = 10; t < 2990; t += 10) CHECK(c.tick(t, s, 2).n == 0, "countdown first");
    for (; t < 3100 && c.st != Drill::Lit; t += 10) o = c.tick(t, s, 2);
    CHECK(t <= 3010 && o.count(Drill::Out::Light) == 2, "both light on \"go\" (%d at %u)", o.count(Drill::Out::Light), t);
    CHECK(o.o[0].timeoutMs == 20000 && o.o[1].timeoutMs == 20000, "each runs for the whole 20 s");
    CHECK(o.o[0].team < 0 && o.o[1].team < 0, "no teams");
    uint16_t a = o.o[0].litSeq, b = o.o[1].litSeq;
    CHECK(a != b, "each lighting has its own number");
    CHECK(c.sinceLit(t - 10 + 5000) == 5000 && c.sinceLit(t - 10) == 0, "time lit so far, for the phone page");
    Drill::Outs r1 = c.result(1, b, true, 4200, t + 4200);
    CHECK(r1.n == 0 && c.st == Drill::Lit, "one hit: the other keeps running");
    CHECK(c.clockTime() == 0, "not beaten yet");
    Drill::Outs r2 = c.result(0, a, true, 7300, t + 7300);
    const Drill::Out *fin = r2.find(Drill::Out::Finish);
    CHECK(fin && !fin->celebrate && c.st == Drill::Done, "both hit: done, and the hits stay green");
    CHECK(c.clockTime() == 7300 && c.hits == 2, "beat the clock in %u ms", c.clockTime());

    Drill c2;
    c2.seed(4);
    t = 0;
    c2.start(t, DM_CLOCK, 10, 10000, false, PROFILES[1]);
    for (; t < 3100 && c2.st != Drill::Lit; t += 10) o = c2.tick(t, s, 2);
    a = o.o[0].litSeq;
    b = o.o[1].litSeq;
    c2.result(0, a, true, 3000, t + 3000);
    CHECK(c2.result(1, b, false, 0, t + 10000).find(Drill::Out::Finish) && c2.clockTime() == 0 && c2.misses == 1,
          "one ran out: the clock won");
    Drill c3;
    c3.seed(4);
    t = 0;
    c3.start(t, DM_CLOCK, 10, 10000, false, PROFILES[1]);
    for (; t < 3100 && c3.st != Drill::Lit; t += 10) o = c3.tick(t, s, 2);
    uint32_t lit = t;
    int offs = 0;
    for (; t < lit + 13000 && c3.st == Drill::Lit; t += 10) offs += c3.tick(t, s, 2).count(Drill::Out::Off);
    CHECK(offs == 2 && c3.misses == 2 && c3.st == Drill::Done && t >= lit + 11500, "no word from either: both missed");

    printf("drill, versus: blue and orange race, the faster hit wins\n");
    Drill v;
    v.seed(11);
    t = 0;
    v.start(t, DM_VERSUS, 10, 15000, false, PROFILES[1]);
    for (; t < 3100 && v.st != Drill::Lit; t += 10) o = v.tick(t, s, 2);
    CHECK(o.count(Drill::Out::Light) == 2, "both light at once");
    const Drill::Out *blue = nullptr, *orange = nullptr;
    for (int i = 0; i < o.n; i++) {
        if (o.o[i].team == 0) blue = &o.o[i];
        if (o.o[i].team == 1) orange = &o.o[i];
    }
    CHECK(blue && orange && blue->stick == 0 && orange->stick == 1, "ring 1 blue, ring 2 orange");
    CHECK(blue->timeoutMs == 15000 && orange->timeoutMs == 15000, "both run for 15 s");
    CHECK(v.teamStick(0) == 0 && v.teamStick(1) == 1, "the page can tell which is which");
    a = blue->litSeq;
    b = orange->litSeq;
    // orange's message comes in first, but blue's ring measured the faster time
    Drill::Outs p1 = v.result(1, b, true, 1500, t + 1520);
    const Drill::Out *po = p1.find(Drill::Out::Place, 1), *pb = p1.find(Drill::Out::Place, 0);
    CHECK(po && po->place == 1 && pb && pb->place == 2 && v.winner == 1, "orange hit first: orange leads");
    CHECK(v.st == Drill::Lit, "blue still has to hit");
    Drill::Outs p2 = v.result(0, a, true, 1480, t + 1530);
    po = p2.find(Drill::Out::Place, 1);
    pb = p2.find(Drill::Out::Place, 0);
    CHECK(pb && pb->place == 1 && po && po->place == 2, "blue's time was faster: blue wins after all");
    CHECK(p2.find(Drill::Out::Finish) && !p2.find(Drill::Out::Finish)->celebrate, "the race is over");
    CHECK(v.winner == 0 && v.score[0] == 1 && v.score[1] == 0, "blue 1, orange 0 (winner %d)", v.winner);

    // the next race, teams swapped: ring 2 is blue now
    t = 0;
    v.start(t, DM_VERSUS, 10, 15000, true, PROFILES[1]);
    for (; t < 3100 && v.st != Drill::Lit; t += 10) o = v.tick(t, s, 2);
    CHECK(v.teamStick(0) == 1 && v.teamStick(1) == 0, "swapped: ring 2 blue, ring 1 orange");
    for (int i = 0; i < o.n; i++)
        if (o.o[i].kind == Drill::Out::Light) CHECK(o.o[i].team == (o.o[i].stick == 1 ? 0 : 1), "team colours follow");
    uint16_t sq[2] = {0, 0};
    for (int i = 0; i < o.n; i++) if (o.o[i].kind == Drill::Out::Light) sq[o.o[i].stick] = o.o[i].litSeq;
    Drill::Outs p3 = v.result(0, sq[0], true, 900, t + 900);   // ring 1, orange now, is faster
    CHECK(p3.find(Drill::Out::Place, 0)->place == 1 && v.winner == 1, "orange leads");
    Drill::Outs p4 = v.result(1, sq[1], false, 0, t + 15000);   // blue ran out of time
    CHECK(p4.find(Drill::Out::Finish) && p4.count(Drill::Out::Place) == 0, "blue missed: no change of places");
    CHECK(v.score[0] == 1 && v.score[1] == 1, "1 all");
    // a tie
    t = 0;
    v.start(t, DM_VERSUS, 10, 15000, false, PROFILES[1]);
    for (; t < 3100 && v.st != Drill::Lit; t += 10) o = v.tick(t, s, 2);
    v.result(0, o.o[0].litSeq, true, 777, t + 777);
    Drill::Outs p5 = v.result(1, o.o[1].litSeq, true, 777, t + 778);
    CHECK(v.winner == 2 && p5.find(Drill::Out::Place, 0)->place == 1 && p5.find(Drill::Out::Place, 1)->place == 1,
          "the same time: a tie, both green");
    CHECK(v.score[0] == 1 && v.score[1] == 1, "a tie scores nothing");
    v.resetScore();
    CHECK(v.score[0] == 0 && v.score[1] == 0, "score reset");
    // both missed
    t = 0;
    v.start(t, DM_VERSUS, 10, 15000, false, PROFILES[1]);
    for (; t < 3100 && v.st != Drill::Lit; t += 10) o = v.tick(t, s, 2);
    v.result(0, o.o[0].litSeq, false, 0, t + 15000);
    Drill::Outs p6 = v.result(1, o.o[1].litSeq, false, 0, t + 15000);
    CHECK(p6.find(Drill::Out::Finish) && v.winner == -1 && v.score[0] == 0 && v.score[1] == 0, "nobody hit: no winner");

    // it waits for both racers: the first two rings, even if a third is ready
    setRings(s, 3, true);
    s[1].ready = false;
    t = 0;
    v.start(t, DM_VERSUS, 10, 15000, false, PROFILES[1]);
    bool lights = false;
    for (; t < 8000; t += 10) lights |= v.tick(t, s, 3).count(Drill::Out::Light) > 0;
    CHECK(!lights && v.waitingForStick, "ring 2 isn't ready: the race waits for it");
    s[1].ready = true;
    o = v.tick(t, s, 3);
    CHECK(o.count(Drill::Out::Light) == 2 && o.find(Drill::Out::Light, 0) && o.find(Drill::Out::Light, 1),
          "then rings 1 and 2 race, not ring 3");
    Drill::Outs st = v.stop();
    CHECK(st.count(Drill::Out::Off) == 2 && v.st == Drill::Idle, "stop turns both off");
}

static void testMsg() {
    printf("messages\n");
    CHECK(sizeof(Msg) <= 250, "fits an ESP-NOW frame (%zu)", sizeof(Msg));
    Dedupe dd;
    CHECK(dd.fresh(5, 1) && !dd.fresh(5, 1) && dd.fresh(5, 2) && dd.fresh(6, 2), "drops repeats only");
}

// ---------------------------------------------------------------- halo ring
// The ring's sensor lies chip-up on the bay floor: Z is the face's normal.
// Lying face up it reads +1 g on Z. Hung by its eye the face is vertical:
// +Y points up at the eye, X lies across the face. A slap on a lying ring
// squashes its TPU feet and it rings: a damped wobble at about 18 Hz.
// The accelerometer is filtered (44 Hz on the MPU-6050, about 52 Hz on the
// LSM6DS) and clips at 4 g.
struct RingSensor {
    V3 lpG, lpA;
    bool started = false;
    // lying: tilt about X (deg). hanging: swing front to back phi (deg) at rate (deg/s),
    // and rock in the face's plane psi (deg) at rockRate (deg/s).
    Sample read(uint32_t t, bool hanging, float ang, float rate, V3 extraAcc = V3(), float psi = 0, float rockRate = 0) {
        float a = ang * D2R, p = psi * D2R;
        V3 acc = hanging ? v3(sinf(p) * cosf(a), cosf(p) * cosf(a), sinf(a)) : v3(0, sinf(a), cosf(a));
        acc = acc + extraAcc;
        V3 g = v3(rate, 0, rockRate);
        if (!started) { lpA = acc; started = true; }
#ifdef SENSOR_LSM6DS
        lpG = lpG + (g - lpG) * 0.88f;
        lpA = lpA + (acc - lpA) * 0.80f;                // about 52 Hz at 200 Hz
#else
        lpG = lpG + (g - lpG) * 0.57f;
        lpA = lpA + (acc - lpA) * 0.75f;                // 44 Hz at 200 Hz
#endif
        Sample s;
        s.t = t;
        s.acc = lpA + v3(noise(0.003f), noise(0.003f), noise(0.003f));
        s.acc = v3(clampf(s.acc.x, -4, 4), clampf(s.acc.y, -4, 4), clampf(s.acc.z, -4, 4));
        s.gyro = lpG + BIAS + v3(noise(0.3f), noise(0.3f), noise(0.3f));
        return s;
    }
    // Hung and swinging front to back, with the swing's own acceleration. The sensor sits
    // 182 mm below the bar (52 mm above the ring's centre, which hangs 234 mm below it), so
    // along the swing it mostly feels the swing, not gravity, and the string pulls it toward
    // the bar. ang (deg), rate (deg/s), angAcc (deg/s^2): a slap is a spike in angAcc.
    Sample readSwing(uint32_t t, float ang, float rate, float angAcc) {
        const float R = 0.182f, G = 9.81f;
        float a = ang * D2R, w = rate * D2R;
        V3 acc = v3(0, cosf(a) + R * w * w / G, sinf(a) + R * angAcc * D2R / G);
        V3 g = v3(rate, 0, 0);
        if (!started) { lpA = acc; started = true; }
#ifdef SENSOR_LSM6DS
        lpG = lpG + (g - lpG) * 0.88f;
        lpA = lpA + (acc - lpA) * 0.80f;
#else
        lpG = lpG + (g - lpG) * 0.57f;
        lpA = lpA + (acc - lpA) * 0.75f;
#endif
        Sample s;
        s.t = t;
        s.acc = lpA + v3(noise(0.003f), noise(0.003f), noise(0.003f));
        s.acc = v3(clampf(s.acc.x, -4, 4), clampf(s.acc.y, -4, 4), clampf(s.acc.z, -4, 4));
        s.gyro = lpG + BIAS + v3(noise(0.3f), noise(0.3f), noise(0.3f));
        return s;
    }
};

// A jolt on Z that peaks at amp g (before the sensor's filter): f Hz, dying
// away with time constant tau ms, starting at t0
static float wobble(uint32_t t, uint32_t t0, float amp, float f = 18, float tau = 25) {
    if (t < t0) return 0;
    float W = 2 * 3.14159265f * f, T = tau / 1000.0f;
    float up = atanf(W * T) / W;                       // when the first peak comes
    float peak = expf(-up / T) * sinf(W * up);
    float u = (t - t0) / 1000.0f;
    return amp / peak * expf(-u / T) * sinf(W * u);
}

struct Ring {
    Motion m;
    Tap tap;
    Rig r;
    RingSensor s;
    uint32_t t = 0;
    Event ev;
    uint32_t evAt = 0;
    Ring() { m.ring = true; m.bias = BIAS; }
    void feed(const Sample &x) {
        m.update(x);
        Event e = m.hanging() ? r.update(m) : tap.update(m, x);
        if (e.kind != Ev::None && ev.kind == Ev::None) { ev = e; evAt = x.t; }
    }
    // lying at tilt ang; jolts: (time, g)
    void lie(uint32_t until, const std::vector<std::pair<uint32_t, float>> &jolts = {}, float ang = 0, float f = 18) {
        for (; t < until; t += 5) {
            float z = 0;
            for (auto &j : jolts) z += wobble(t, j.first, j.second, f);
            feed(s.read(t, false, ang, 0, v3(0, 0, z)));
        }
    }
};

static void testRingLying() {
    printf("ring: lying face up, face down, on its edge\n");
    Ring k;
    k.lie(400);
    CHECK(k.tap.lying(k.m) && !k.m.hanging(), "lying face up (tilt %.1f)", k.m.tilt);
    CHECK(!k.tap.ready(k.m), "not ready before 0.6 s still");
    k.lie(1000);
    CHECK(k.tap.ready(k.m), "still for 0.6 s: ready (still %u ms)", k.m.stillFor());
    Ring d;
    d.lie(1000, {}, 180);
    CHECK(d.tap.faceDown(d.m) && !d.tap.ready(d.m) && !d.m.hanging(), "face down: not ready (tilt %.0f)", d.m.tilt);
    Ring e;
    e.lie(1000, {}, 45);
    CHECK(!e.tap.lying(e.m) && !e.tap.faceDown(e.m) && !e.m.hanging(), "propped at 45: not lying, not hanging");
    Ring g;
    g.lie(1000, {}, 20);
    CHECK(g.tap.lying(g.m), "on grass, tipped 20 degrees: still lying");
}

static void testRingSlap() {
    printf("ring: a slap on the striker\n");
    for (int age = 0; age < 3; age++) {
        Ring k;
        k.tap.tapG = PROFILES[age].tapCg / 100.0f;
        k.lie(1000);
        k.tap.light(k.t);
        uint32_t lit = k.t;
        float amp = 2.5f * k.tap.tapG;
        k.lie(lit + 1500, {{lit + 420, amp}});
        CHECK(k.ev.kind == Ev::Hit, "%s: a %.1f g slap counts at %.1f g", PROFILES[age].name, amp, k.tap.tapG);
        CHECK(abs((int)k.ev.reactionMs - 420) <= 10, "reaction %u, slap at 420", k.ev.reactionMs);
        CHECK(k.evAt - (lit + 420) <= 25, "decided %u ms after the slap", k.evAt - (lit + 420));
        CHECK(!k.tap.lit, "goes dark after the hit");
    }
    // just over and just under, at 9-14
    for (float amp : {1.5f, 0.9f}) {
        Ring k;
        k.tap.tapG = 1.2f;
        k.lie(1000);
        k.tap.light(k.t);
        k.lie(k.t + 1500, {{k.t + 300, amp}});
        if (amp > 1.2f) CHECK(k.ev.kind == Ev::Hit, "%.1f g counts at 1.2", amp);
        else CHECK(k.ev.kind == Ev::None, "%.1f g doesn't count at 1.2 (peak %.2f)", amp, k.tap.peak2s);
    }
    // a slap harder than the sensor's 4 g range still counts, from its first sample
    Ring h;
    h.lie(1000);
    h.tap.light(h.t);
    h.lie(h.t + 1500, {{h.t + 600, 9.0f}});
    CHECK(h.ev.kind == Ev::Hit && abs((int)h.ev.reactionMs - 600) <= 10, "a 9 g slap: reaction %u", h.ev.reactionMs);
}

static void testRingFloor() {
    printf("ring: kids landing nearby, a dark ring, the phone's jolt reading\n");
    Ring k;
    k.tap.tapG = 0.8f;   // ages 6-8, the most sensitive
    k.lie(1000);
    k.tap.light(k.t);
    uint32_t lit = k.t;
    // a kid lands on the gym floor next to it: a 0.3 g thud at 30 Hz
    k.lie(lit + 2000, {{lit + 300, 0.3f}, {lit + 1100, 0.35f}}, 0, 30);
    CHECK(k.ev.kind == Ev::None, "thuds of 0.3 g don't count at 0.8");
    CHECK(k.tap.peak2s > 0.15f && k.tap.peak2s < 0.5f, "the phone shows the thud: %.2f g", k.tap.peak2s);
    Ring d;
    d.lie(1000);
    d.lie(1400, {{1300, 3.0f}});
    CHECK(d.ev.kind == Ev::None, "slapping a dark ring does nothing");
    CHECK(!d.tap.ready(d.m), "but it isn't ready straight after");
    d.lie(2200);
    CHECK(d.tap.ready(d.m), "ready again once it's still");
}

static void testRingBackground() {
    printf("ring: a bouncing floor raises the threshold\n");
    Ring k;
    k.tap.tapG = 0.8f;
    std::vector<std::pair<uint32_t, float>> thuds;
    for (uint32_t t = 200; t < 14000; t += 400) thuds.push_back({t, 0.45f + (rng() % 10) * 0.01f});
    k.lie(10000, thuds, 0, 30);
    CHECK(k.tap.bg > 0.3f, "background %.2f g", k.tap.bg);
    CHECK(k.tap.thr() > 1.0f, "threshold raised to %.2f g", k.tap.thr());
    k.tap.light(k.t);
    uint32_t lit = k.t;
    auto soft = thuds;
    soft.push_back({lit + 1100, 1.0f});   // between two thuds
    Ring k2 = k;
    k.lie(lit + 2000, soft, 0, 30);
    CHECK(k.ev.kind == Ev::None, "a 1 g tap that counts on a quiet floor doesn't count here");
    auto hard = thuds;
    hard.push_back({lit + 1100, 2.5f});
    k2.lie(lit + 2000, hard, 0, 30);
    CHECK(k2.ev.kind == Ev::Hit, "a 2.5 g slap still counts");
    CHECK(abs((int)k2.ev.reactionMs - 1100) <= 10, "reaction %u, slap at 1100", k2.ev.reactionMs);
}

static void testRingLockout() {
    printf("ring: one slap, one hit\n");
    Ring k;
    k.tap.tapG = 1.2f;
    k.lie(1000);
    k.tap.light(k.t);
    uint32_t lit = k.t;
    // a double slap: the second hand lands 120 ms later
    k.lie(lit + 200, {{lit + 50, 3.0f}, {lit + 170, 3.0f}});
    CHECK(k.ev.kind == Ev::Hit, "first slap counts");
    k.tap.light(k.t);   // the hub lights it again at once (it wouldn't, but just in case)
    k.ev = Event();
    k.lie(lit + 600, {{lit + 50, 3.0f}, {lit + 170, 3.0f}, {lit + 400, 3.0f}});
    CHECK(k.ev.kind == Ev::None, "nothing more within the 0.8 s lockout");
    CHECK(!k.tap.ready(k.m), "not ready during the lockout");
    k.lie(lit + 2500, {{lit + 2000, 3.0f}});
    CHECK(k.ev.kind == Ev::Hit, "after the lockout it counts again");
}

static void testRingHanging() {
    printf("ring: hung by its eye on the rig\n");
    Stick stick;
    Ring k;
    for (uint32_t t = 0; t < 1000; t += 5) {
        Sample x = k.s.read(t, true, 0, 0);
        k.feed(x);
        stick.m.update(x);
    }
    CHECK(k.m.hanging() && fabsf(k.m.tilt - 90) < 3, "the ring hangs face sideways (tilt %.0f)", k.m.tilt);
    CHECK(!stick.m.hanging(), "the same reading on a stick is not hanging");

    // swinging front to back at 1.03 Hz; a slap on the face kicks the swing
    Ring r;
    r.r.jumpDps = 45;
    Pendulum p;
    p.f = 1.03f;
    auto run = [&](Ring &u, Pendulum &q, uint32_t until, uint32_t kickAt, float kick, float rockAmp) {
        for (; u.t < until; u.t += 5) {
            if (u.t == kickAt) q.rate += kick;
            q.step(0.005f);
            // rocking in the face's plane on the eye: a pendulum too, that the rig ignores
            float w = 2 * 3.14159265f * 0.9f, ph = w * u.t / 1000.0f;
            u.feed(u.s.read(u.t, true, q.phi, q.rate, V3(), rockAmp * sinf(ph), rockAmp * w * cosf(ph)));
        }
    };
    run(r, p, 1500, 0, 0, 0);
    CHECK(r.r.ready(r.m), "hanging still: ready");
    r.r.light(r.t);
    uint32_t lit = r.t;
    run(r, p, lit + 1500, lit + 420, 70, 0);
    CHECK(r.ev.kind == Ev::Hit, "a 70 deg/s slap on the face counts at 45");
    CHECK(abs((int)r.ev.reactionMs - 420) <= 12, "reaction %u, slap at 420", r.ev.reactionMs);

    // a kid bumps its edge: it rocks hard in the face's plane, and that is not a hit
    Ring q;
    q.r.jumpDps = 45;
    Pendulum p2;
    p2.f = 1.03f;
    run(q, p2, 1500, 0, 0, 0);
    q.r.light(q.t);
    run(q, p2, q.t + 3000, 0, 0, 25);
    CHECK(q.ev.kind == Ev::None, "rocking 25 degrees in the face's plane is not a hit (jump %.1f)", q.r.peak2s);
}

// Kids on the rig keep the bar moving, and the hung ring swings with it: here 45 degrees each
// way, for 20 s, with no damping. The rig looks for the slap's kick (a sudden change in swing
// rate), not the size of the swing, so a smooth swing of any size never counts, and the
// smallest slap for ages 6-8 still does.
static void testRingBusyRig() {
    printf("ring: on a busy rig, swinging 45 degrees each way\n");
    for (float amp : {20.0f, 45.0f}) {
        Ring r;
        r.r.jumpDps = 45;                // ages 6-8: the lowest threshold
        Pendulum p;
        p.f = 1.03f;
        p.damp = 0;
        p.phi = amp;
        bool hung = true;
        float tMin = 180, tMax = 0, jMax = 0;
        auto run = [&](uint32_t until, uint32_t kickAt, float kick) {
            for (; r.t < until; r.t += 5) {
                float before = p.rate;
                if (r.t == kickAt) p.rate += kick;
                p.step(0.005f);
                r.feed(r.s.readSwing(r.t, p.phi, p.rate, (p.rate - before) / 0.005f));
                if (r.t >= 300 && kickAt == 0) {
                    hung = hung && r.m.hanging();
                    if (r.m.tilt < tMin) tMin = r.m.tilt;
                    if (r.m.tilt > tMax) tMax = r.m.tilt;
                    if (r.r.jump > jMax) jMax = r.r.jump;
                }
            }
        };
        run(4000, 0, 0);
        r.r.light(r.t);
        uint32_t lit = r.t;
        run(lit + 20000, 0, 0);
        CHECK(hung, "swinging %.0f deg it stays in rig mode (tilt %.0f to %.0f)", amp, tMin, tMax);
        CHECK(r.ev.kind == Ev::None, "20 s swinging %.0f deg is never a hit (biggest jump %.1f deg/s)", amp, jMax);
        CHECK(r.r.ready(r.m), "swinging %.0f deg, but ready after the shake time", amp);
        uint32_t slap = r.t + 135;       // on a 5 ms sample
        run(r.t + 1500, slap, 55);
        CHECK(r.ev.kind == Ev::Hit, "a 55 deg/s slap on a ring swinging %.0f deg counts", amp);
        CHECK(abs((int)(r.ev.reactionMs - (slap - lit))) <= 12, "reaction %u vs %u", r.ev.reactionMs, slap - lit);
        printf("  swinging %2.0f deg: tilt %.0f to %.0f, biggest jump %.1f deg/s (threshold 45)\n", amp, tMin, tMax, jMax);
    }
}

// ---------------------------------------------------------------- one ring on its own
static void testSingleRing() {
    printf("drill: one ring on its own\n");
    StickView s[1];
    setRings(s, 1, true);
    uint32_t t = 0;
    Drill d;
    d.seed(5);
    std::vector<int> order = runSingle(d, DM_RANDOM, 12, s, 1, t);
    bool all0 = true;
    for (int k : order) all0 = all0 && k == 0;
    CHECK(order.size() == 12 && all0, "random: the one ring, 12 times running (no limit of 3 with nothing else to pick)");
    Drill q;
    t = 0;
    order = runSingle(q, DM_SEQUENCE, 5, s, 1, t);
    CHECK(order.size() == 5, "in turn: the one ring, every time");
    Drill c;
    c.seed(3);
    t = 0;
    c.start(t, DM_CLOCK, 10, 10000, false, PROFILES[1]);
    Drill::Outs o;
    for (t = 10; t < 4000 && c.st != Drill::Lit; t += 10) o = c.tick(t, s, 1);
    CHECK(o.count(Drill::Out::Light) == 1, "beat the clock: the one ring lights");
    o = c.result(0, o.o[0].litSeq, true, 2500, t + 2500);
    CHECK(c.st == Drill::Done && c.clockTime() == 2500, "and beats the clock in 2.5 s");
    Drill v;
    t = 0;
    v.start(t, DM_VERSUS, 10, 10000, false, PROFILES[1]);
    bool any = false;
    for (t = 10; t < 10000; t += 10) any |= v.tick(t, s, 1).n > 0;
    CHECK(!any && v.waitingForStick, "versus waits for a second ring (a slap or a repeat plays random instead)");
}

// ---------------------------------------------------------------- play without the phone
static void testAutoPlay() {
    printf("no phone: when a slap starts a run, and the repeats\n");
    AutoPlay a;
    CHECK(a.setting == PLAY_REPEAT, "slap + repeat is the default");
    CHECK(a.takesPoke(Drill::Idle, 0), "switched on: a slap starts a run");
    for (uint8_t st : {Drill::Countdown, Drill::Gap, Drill::Lit})
        CHECK(!a.takesPoke(st, 50000), "not during a run (state %d)", st);
    a.finished(10000, true);
    CHECK(!a.takesPoke(Drill::Done, 11999), "not in the 2 s after a run ends (the last slap's follow-through)");
    CHECK(a.takesPoke(Drill::Done, 12000), "then a slap starts the next one early");
    CHECK(a.repeating(Drill::Done) && a.nextIn(12000) == 13000, "the next starts by itself 15 s after the end");
    CHECK(!a.due(Drill::Done, 24999) && a.due(Drill::Done, 25000), "at 15 s, not before");
    a.cancel();
    CHECK(!a.repeating(Drill::Done) && !a.due(Drill::Done, 30000), "stopped (or started again): no repeat waiting");
    a.finished(40000, false);
    CHECK(!a.repeating(Drill::Done) && !a.due(Drill::Done, 60000), "a run nobody hit: no repeat");
    CHECK(a.takesPoke(Drill::Done, 42000), "but a slap still starts one");
    a.setting = PLAY_SLAP;
    a.finished(50000, true);
    CHECK(!a.repeating(Drill::Done) && a.takesPoke(Drill::Done, 52000), "slap a ring: no repeat, a slap starts one");
    a.setting = PLAY_PHONE;
    CHECK(!a.takesPoke(Drill::Idle, 0) && !a.takesPoke(Drill::Done, 60000) && !a.repeating(Drill::Done),
          "phone only: no slap starts, no repeat");
    a.setting = 9;
    CHECK(!a.takesPoke(Drill::Idle, 0), "a bad setting starts nothing");

    // the hub's loop: run, rest, run, until a run nobody hits
    StickView s[2];
    setRings(s, 2, true);
    AutoPlay h;
    Drill d;
    d.seed(11);
    uint32_t t = 0;
    runSingle(d, DM_RANDOM, 5, s, 2, t);
    CHECK(d.st == Drill::Done, "first run done");
    h.finished(t, d.hits > 0);
    uint32_t end = t, started = 0;
    for (; t < end + 20000 && !started; t += 10)
        if (h.due(d.st, t)) { d.start(t, DM_RANDOM, 5, 0, false, PROFILES[1]); h.cancel(); started = t; }
    CHECK(started == end + 15000, "the next run starts by itself 15 s later (%u)", started - end);
    // nobody hits: every target runs out
    for (; d.st != Drill::Done && t < end + 200000; t += 10) d.tick(t, s, 2);
    CHECK(d.st == Drill::Done && d.hits == 0 && d.misses == 5, "nobody playing: 5 misses");
    h.finished(t, d.hits > 0);
    bool again = false;
    for (uint32_t u = t; u < t + 60000; u += 100) again |= h.due(d.st, u);
    CHECK(!again, "and then it waits for a slap");
}

static void testPoke() {
    printf("no phone: a ring's slap to start\n");
    Poke p;
    CHECK(p.update(true, MODE_DOWN, true) == 0 && !p.armed, "on its edge or face down: not armed");
    CHECK(p.update(true, MODE_STAND, false) == 0 && !p.armed, "not ready yet: not armed");
    CHECK(p.update(false, MODE_STAND, true) == 0 && !p.armed, "the hub isn't taking a slap: not armed");
    CHECK(p.update(true, MODE_STAND, true) == 1 && p.armed, "lying, ready: armed");
    CHECK(p.update(true, MODE_STAND, false) == 0 && p.armed, "stays armed while it moves (the slap itself)");
    CHECK(p.update(true, MODE_HANG, true) == -1 && !p.armed, "lifted onto the rig: disarmed");
    CHECK(p.update(true, MODE_HANG, true) == 1 && p.pose == MODE_HANG, "hanging, ready: armed again");
    CHECK(p.update(false, MODE_HANG, true) == -1, "the hub stops taking slaps: disarmed");
    p.update(true, MODE_STAND, true);
    p.hit(1000);
    CHECK(!p.armed && p.pending, "a hit: waiting to confirm it");
    CHECK(p.update(true, MODE_STAND, true) == 0 && !p.armed, "not armed again meanwhile");
    CHECK(!p.confirm(1699, MODE_STAND, true), "waits 0.7 s");
    CHECK(p.confirm(1700, MODE_STAND, true) && !p.pending, "still lying and still: start");
    CHECK(!p.confirm(1800, MODE_STAND, true), "once");
    p.update(true, MODE_STAND, true);
    p.hit(2000);
    CHECK(!p.confirm(2700, MODE_DOWN, true), "picked up (not lying any more): no start");
    p.update(true, MODE_STAND, true);
    p.hit(3000);
    CHECK(!p.confirm(3700, MODE_STAND, false), "still moving (carried flat): no start");
    p.update(true, MODE_STAND, true);
    p.hit(4000);
    p.cancel();
    CHECK(!p.armed && !p.pending && !p.confirm(5000, MODE_STAND, true), "the countdown started meanwhile: nothing to send");
    Poke q;
    q.hit(5);
    CHECK(!q.pending, "a hit while not armed is nothing");
}

// A ring that does what the sketch's pokeLoop() does, every 5 ms, on the simulated sensor
struct PokeRing : Ring {
    Poke p;
    bool want = true;
    int sent = 0;
    uint32_t sentAt = 0;
    uint8_t pose() { return m.hanging() ? (uint8_t)MODE_HANG : (tap.lying(m) ? (uint8_t)MODE_STAND : (uint8_t)MODE_DOWN); }
    void step(const Sample &x) {
        m.update(x);
        Event e = m.hanging() ? r.update(m) : tap.update(m, x);
        if (e.kind == Ev::Hit && p.armed) p.hit(x.t);
        uint8_t ps = pose();
        bool rdy = ps == MODE_HANG ? r.ready(m) : (ps == MODE_STAND && tap.ready(m));
        int a = p.update(want, ps, rdy);
        if (a > 0) { if (ps == MODE_HANG) r.light(x.t); else tap.light(x.t); }
        else if (a < 0) { r.unlight(); tap.unlight(); }
        if (p.confirm(x.t, ps, ps == MODE_HANG || m.still)) { sent++; sentAt = x.t; }
    }
    // lying at tilt ang(t), rotating at rate(t); jolts: (time, g)
    template <class A, class R>
    void lieP(uint32_t until, const std::vector<std::pair<uint32_t, float>> &jolts, A ang, R rate) {
        for (; t < until; t += 5) {
            float z = 0;
            for (auto &j : jolts) z += wobble(t, j.first, j.second);
            step(s.read(t, false, ang(t), rate(t), v3(0, 0, z)));
        }
    }
    void lieP(uint32_t until, const std::vector<std::pair<uint32_t, float>> &jolts = {}) {
        lieP(until, jolts, [](uint32_t) { return 0.0f; }, [](uint32_t) { return 0.0f; });
    }
};

static void testPokeRing() {
    printf("no phone: slapping a ring that isn't lit\n");
    PokeRing k;
    k.tap.tapG = 1.2f;
    k.lieP(1000);
    CHECK(k.p.armed, "lying still: armed");
    k.lieP(3000, {{1500, 3.0f}});
    CHECK(k.sent == 1 && k.sentAt >= 2200 && k.sentAt <= 2250, "a slap: start, %u ms later", k.sentAt - 1500);
    CHECK(k.p.armed, "it arms again once it's ready");
    k.lieP(5000, {{4000, 0.4f}});
    CHECK(k.sent == 1, "a kid landing nearby (0.4 g) doesn't start one");

    PokeRing u;
    u.tap.tapG = 1.2f;
    u.lieP(1000);
    // picked up to be hung: a 2.5 g grab, then it tips up to 80 degrees over 0.4 s
    auto ang = [](uint32_t t) { return t < 1550 ? 0.0f : (t < 1950 ? (t - 1550) * 0.2f : 80.0f); };
    auto rate = [](uint32_t t) { return t >= 1550 && t < 1950 ? 200.0f : 0.0f; };
    u.lieP(1600, {{1500, 2.5f}}, ang, rate);
    CHECK(u.p.pending, "the grab counts as a slap...");
    u.lieP(3000, {{1500, 2.5f}}, ang, rate);
    CHECK(u.sent == 0 && !u.p.pending, "...but it's tipped up by the time it's checked: no start (tilt %.0f)", u.m.tilt);

    PokeRing w;
    w.want = false;
    w.lieP(1000);
    w.lieP(3000, {{1500, 3.0f}});
    CHECK(!w.p.armed && w.sent == 0, "while a run is on (or phone only): a slap does nothing");

    // hung on the rig: a slap on the face
    PokeRing h;
    h.r.jumpDps = 45;
    Pendulum pd;
    pd.f = 1.03f;
    auto run = [&](uint32_t until, uint32_t kickAt, float kick) {
        for (; h.t < until; h.t += 5) {
            if (h.t == kickAt) pd.rate += kick;
            pd.step(0.005f);
            h.step(h.s.read(h.t, true, pd.phi, pd.rate));
        }
    };
    run(1500, 0, 0);
    CHECK(h.p.armed && h.p.pose == MODE_HANG, "hanging still: armed");
    run(3500, 2000, 70);
    CHECK(h.sent == 1 && h.sentAt - 2000 < 900, "a slap on the hung ring: start, %u ms later", h.sentAt - 2000);
}

int main() {
#ifdef SENSOR_LSM6DS
    printf("sensor model: LSM6DS (67 Hz gyro filter)\n");
#else
    printf("sensor model: MPU-6050 (42 Hz gyro filter)\n");
#endif
    testBiasCal();
    testGroundReadyAndHit();
    testGroundBumpThenSlap();
    testGroundWindAndLevel();
    testRigSlap();
    testRigThresholdEdge();
    testRigAlreadySwinging();
    testRigJoltAndKnock();
    testRigVeto();
    testRigShakingRaisesThreshold();
    testTuner();
    testPower();
    testDrill();
    testMsg();
    testRingLying();
    testRingSlap();
    testRingFloor();
    testRingBackground();
    testRingLockout();
    testRingHanging();
    testRingBusyRig();
    testSingleRing();
    testAutoPlay();
    testPoke();
    testPokeRing();
    printf("\n%d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
