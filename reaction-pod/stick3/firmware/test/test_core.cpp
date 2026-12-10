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

static void testDrill() {
    printf("drill: countdown, alternating sticks, results\n");
    Drill d;
    d.seed(7);
    StickView s[2];
    s[0].id = 10; s[1].id = 20;
    s[0].online = s[1].online = true;
    s[0].ready = s[1].ready = true;
    uint32_t t = 0;
    Drill::Out o = d.start(t, 6, PROFILES[1]);
    CHECK(o.kind == Drill::Out::Countdown, "starts with the countdown");
    int lights = 0, prev = -1, repeats = 0;
    while (d.st != Drill::Done && t < 60000) {
        t += 10;
        o = d.tick(t, s, 2);
        if (o.kind == Drill::Out::Light) {
            lights++;
            if (o.stick == prev) repeats++;
            prev = o.stick;
            CHECK(t >= 3000, "nothing lights during the countdown");
            Drill::Out r = d.result(o.stick, o.litSeq, true, 400 + lights * 10, t + 400);
            Drill::Out dup = d.result(o.stick, o.litSeq, true, 999, t + 410);
            CHECK(dup.kind == Drill::Out::None, "a repeated result is ignored");
            if (lights == 6) CHECK(r.kind == Drill::Out::Finish, "finishes after 6");
            t += 400;
        }
    }
    CHECK(lights == 6 && d.hits == 6 && d.misses == 0, "lights %d hits %d", lights, d.hits);
    CHECK(repeats == 0, "never the same stick twice in a row when both are ready (%d)", repeats);
    CHECK(d.best() == 410 && d.average() == 435, "best %u average %u", d.best(), d.average());

    printf("drill: waits for a ready stick, and a lost result is a miss\n");
    Drill e;
    e.seed(3);
    s[0].ready = s[1].ready = false;
    t = 0;
    e.start(t, 2, PROFILES[0]);
    for (; t < 6000; t += 10) {
        o = e.tick(t, s, 2);
        CHECK(o.kind == Drill::Out::None, "nothing ready: nothing lights");
    }
    CHECK(e.waitingForStick, "says it's waiting");
    s[1].ready = true;
    o = e.tick(t, s, 2);
    CHECK(o.kind == Drill::Out::Light && o.stick == 1, "lights the ready one");
    for (t += 10; t < 20000 && e.st == Drill::Lit; t += 10) o = e.tick(t, s, 2);
    CHECK(e.misses == 1, "no answer within the timeout: a miss");
}

static void testMsg() {
    printf("messages\n");
    CHECK(sizeof(Msg) <= 250, "fits an ESP-NOW frame (%zu)", sizeof(Msg));
    Dedupe dd;
    CHECK(dd.fresh(5, 1) && !dd.fresh(5, 1) && dd.fresh(5, 2) && dd.fresh(6, 2), "drops repeats only");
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
    printf("\n%d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
