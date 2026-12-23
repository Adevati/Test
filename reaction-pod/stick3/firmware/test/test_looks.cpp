// Unit tests for looks.h (what the strip shows) with the v3 settings, run on a PC:
//   g++ -std=c++17 -O1 -Wall -Wextra -I../LightStick3 test_looks.cpp -o test_looks && ./test_looks
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <initializer_list>

#include "config.h"
#include "stick_core.h"
#include "looks.h"

using namespace ls;

static int failures = 0, checks = 0;
#define CHECK(cond, ...)                                                   \
    do {                                                                   \
        checks++;                                                          \
        if (!(cond)) {                                                     \
            failures++;                                                    \
            printf("  FAIL %s:%d: %s  ", __FILE__, __LINE__, #cond);       \
            printf(__VA_ARGS__);                                           \
            printf("\n");                                                  \
        }                                                                  \
    } while (0)

static const int N = NUM_LEDS, CAP = CAP_LEDS, GAP = GAP_LEDS, BODY = N - CAP - GAP;
static uint8_t buf[N * 3];
static Frame f(buf, N, CAP, GAP);

static bool lit(int i) { return buf[i * 3] || buf[i * 3 + 1] || buf[i * 3 + 2]; }
static int countLit(int a = 0, int b = N) {
    int k = 0;
    for (int i = a; i < b; i++) k += lit(i);
    return k;
}
static bool is(int i, Rgb c, float k) {
    const uint8_t *p = buf + i * 3;
    return p[0] == (uint8_t)(c.r * k) && p[1] == (uint8_t)(c.g * k) && p[2] == (uint8_t)(c.b * k);
}
// current after the firmware's cap, as the sketch sends it
static float cappedMa() {
    float k = powerScale(buf, N, LED_MAX_MA, LED_MA_PER_CH, LED_IDLE_MA);
    static uint8_t out[N * 3];
    for (int i = 0; i < N * 3; i++) out[i] = (uint8_t)(buf[i] * k);
    return frameMilliamps(out, N, LED_MA_PER_CH, LED_IDLE_MA);
}

static View base(Look l, uint32_t t) {
    View v;
    v.look = l;
    v.t = t;
    v.now = 100000 + t;
    return v;
}

static void testLayout() {
    printf("layout\n");
    CHECK(N == 144, "one 1 m strip of 144/m");
    CHECK(CAP == 13 && GAP == 2 && BODY == 129, "blade 0-128, dark 129-130, cap 131-143 (stick3.scad info)");
    // idle lights only the cap
    View v = base(L_IDLE, 0);
    for (uint32_t now = 0; now < 6000; now += 50) {
        v.now = now;
        render(f, v);
        CHECK(countLit(0, N - CAP) == 0, "idle: nothing below the cap at %u ms", now);
        CHECK(countLit(N - CAP, N) == CAP, "idle: the whole cap glows at %u ms", now);
    }
    // the cap's colour
    CHECK(DEFAULT_COLOR >= 0 && CAP_COLOR >= 0 && CAP_COLOR <= NTARGETS, "cap colour setting in range");
    Rgb x = {1, 2, 3};
    Rgb c3 = capColor(3, x), c5 = capColor(NTARGETS, x);
    CHECK(c3.r == TARGETS[3].c.r && c3.g == TARGETS[3].c.g && c3.b == TARGETS[3].c.b, "cap colour 3 is pink");
    CHECK(c5.r == 1 && c5.g == 2 && c5.b == 3, "cap colour 5 follows the blade");
}

static void testTarget() {
    printf("target\n");
    Rgb c = TARGETS[2].c;
    View v = base(L_TARGET, 0);
    v.target = c;
    v.cap = TARGETS[4].c;
    v.left = 1;
    render(f, v);
    CHECK(countLit() == N - GAP, "full time left: every LED lit but the dark gap (%d)", countLit());
    CHECK(countLit(BODY, N - CAP) == 0, "the gap at the disc stays dark");
    CHECK(is(0, c, 1) && is(BODY - 1, c, 1), "the blade in the target colour");
    CHECK(is(N - CAP, TARGETS[4].c, 1) && is(N - 1, TARGETS[4].c, 1), "the cap in its own colour");
    v.left = 0.5f;
    render(f, v);
    int body = BODY;
    CHECK(countLit(0, body) == (body + 1) / 2, "half the time: lower half of the blade (%d of %d)", countLit(0, body), body);
    CHECK(countLit(N - CAP, N) == CAP, "half the time: cap still lit");
    v.left = 0;
    render(f, v);
    CHECK(countLit(0, body) == 0 && countLit(N - CAP, N) == CAP, "no time left: only the cap");
    v.left = -0.3f;
    render(f, v);
    CHECK(countLit(0, body) == 0, "overdue: clamps");
    // it shrinks steadily: never grows as the time runs out
    int prev = N + 1;
    for (float l = 1; l >= 0; l -= 0.01f) {
        v.left = l;
        render(f, v);
        int k = countLit();
        CHECK(k <= prev, "drains, never grows (%d after %d)", k, prev);
        prev = k;
    }
}

static void testCountdown() {
    printf("countdown\n");
    int tops[3];
    for (int s = 0; s < 3; s++) {
        View v = base(L_COUNTDOWN, s * 1000 + 50);
        render(f, v);
        tops[s] = countLit(0, BODY);
        CHECK(countLit(tops[s], BODY) == 0 && countLit(BODY, N - CAP) == 0, "second %d: a solid bar from the bottom", s + 1);
        CHECK(is(0, WHITE, 1.0f - 50 / 600.0f), "second %d: white, bright at the start", s + 1);
        CHECK(countLit(N - CAP, N) == CAP && is(N - 1, WHITE, 1.0f - 50 / 600.0f), "second %d: the cap pulses too", s + 1);
        View d = base(L_COUNTDOWN, s * 1000 + 700);
        render(f, d);
        CHECK(countLit() == 0, "second %d: dark gap before the next count", s + 1);
    }
    CHECK(tops[0] == BODY && tops[1] == BODY - BODY / 3 && tops[2] == BODY - 2 * BODY / 3, "3, 2, 1: %d, %d, %d LEDs",
          tops[0], tops[1], tops[2]);
    CHECK(expire(L_COUNTDOWN, 2999, false) == L_COUNTDOWN && expire(L_COUNTDOWN, 3001, false) == L_IDLE,
          "lasts 3 s");
}

static void testFlashes() {
    printf("hit, miss and the rest\n");
    View v = base(L_HIT, 0);
    render(f, v);
    CHECK(countLit() == N - GAP && is(0, GREEN, 1) && is(N - 1, GREEN, 1), "hit: blade and cap green");
    // then it stays green, at half brightness, for 15 s, fading out over the last second
    for (uint32_t t : {450u, 1000u, 5000u, 13999u}) {
        v.t = t;
        render(f, v);
        CHECK(countLit() == N - GAP && is(0, GREEN, 0.5f), "hit: still green at %u ms", t);
    }
    v.t = 14500;
    render(f, v);
    CHECK(is(0, GREEN, 0.25f), "hit: fading at 14.5 s");
    CHECK(expire(L_HIT, 14999, false) == L_HIT && expire(L_HIT, 15001, false) == L_IDLE, "hit ends after 15 s");
    CHECK(expire(L_HIT, 15001, true) == L_TARGET, "back to the target if one is lit");
    // versus, second place: the team colour, held the same way
    v = base(L_SECOND, 0);
    v.target = TARGETS[TEAM[1]].c;
    render(f, v);
    CHECK(countLit() == N - GAP && is(0, TARGETS[TEAM[1]].c, 1), "second: its team colour");
    v.t = 8000;
    render(f, v);
    CHECK(is(0, TARGETS[TEAM[1]].c, 0.5f), "second: held");
    CHECK(expire(L_SECOND, 15001, false) == L_IDLE, "second ends after 15 s");
    // the end of a drill: green pulses, then green held
    v = base(L_DONE, 0);
    render(f, v);
    CHECK(countLit() == 0, "done: the first pulse starts dark");
    v.t = 2000;
    render(f, v);
    CHECK(is(0, GREEN, 1), "done: the last pulse at its brightest at 2 s");
    v.t = 9000;
    render(f, v);
    CHECK(is(0, GREEN, 0.5f), "done: then green held");
    CHECK(expire(L_DONE, 14999, false) == L_DONE && expire(L_DONE, 15001, false) == L_IDLE, "done ends after 15 s");
    v = base(L_MISS, 0);
    render(f, v);
    CHECK(countLit() == N - GAP && is(0, RED, 1), "miss: red");
    v.t = 150;
    render(f, v);
    CHECK(countLit() == 0, "miss: blinks");
    v = base(L_SHOW, 100);
    v.target = TARGETS[3].c;
    render(f, v);
    CHECK(countLit() == N - GAP && is(0, TARGETS[3].c, 0.8f), "colour preview shows the picked colour");
    CHECK(expire(L_SHOW, 1999, false) == L_SHOW && expire(L_SHOW, 2001, false) == L_IDLE, "preview lasts 2 s");
    v = base(L_IDLE, 0);
    v.imuOk = false;
    v.now = 301;
    render(f, v);
    CHECK(countLit() == N - GAP && is(0, MAGENTA, 0.15f), "no sensor: magenta blink");
    v.now = 0;
    v.look = L_TARGET;
    render(f, v);
    CHECK(countLit() == 0, "no sensor overrides any look");
}

static void testStates() {
    printf("standing states\n");
    View v = base(L_IDLE, 0);
    v.fallen = true;
    v.now = 400;
    render(f, v);
    CHECK(countLit() == N - GAP && is(0, RED, 0.25f), "fallen: red blink");
    v.stillFor = 31000;
    v.now = 6000;
    render(f, v);
    CHECK(countLit() == 0, "fallen and still for 30 s: dark...");
    v.now = 8100;
    render(f, v);
    CHECK(countLit() == 1 && lit(N - 1), "...but for a blip every 4 s");
    v.drill = true;
    v.now = 400;
    render(f, v);
    CHECK(countLit() == N - GAP, "in a drill it keeps asking to be stood up");
    v = base(L_IDLE, 0);
    v.moving = true;
    render(f, v);
    CHECK(countLit(0, N - CAP) == 0 && countLit(N - CAP, N) == CAP, "moving: dim cap only");
    v = base(L_IDLE, 0);
    v.leaning = true;
    v.now = 700;
    render(f, v);
    CHECK(countLit() == N - GAP && is(0, RED, 0.2f), "leaning: red blink");
}

static void testColors() {
    printf("target colours\n");
    for (int i = 0; i < NTARGETS; i++) {
        Rgb c = TARGETS[i].c;
        // far from the hit green and the miss red
        auto dist = [](Rgb a, Rgb b) {
            return std::sqrt(float((a.r - b.r) * (a.r - b.r) + (a.g - b.g) * (a.g - b.g) + (a.b - b.b) * (a.b - b.b)));
        };
        CHECK(dist(c, GREEN) > 120, "%s isn't hit green (%.0f)", TARGETS[i].name, dist(c, GREEN));
        CHECK(dist(c, RED) > 120, "%s isn't miss red (%.0f)", TARGETS[i].name, dist(c, RED));
        CHECK(dist(c, WHITE) > 120, "%s isn't countdown white (%.0f)", TARGETS[i].name, dist(c, WHITE));
        CHECK(pickColor(i, 3, 12345) == i, "a fixed choice sticks");
    }
    CHECK(strcmp(TARGETS[TEAM[0]].name, "Blue") == 0 && strcmp(TARGETS[TEAM[1]].name, "Orange") == 0, "team blue, team orange");
    int counts[NTARGETS] = {0};
    int last = -1;
    uint32_t r = 1;
    CHECK(MIX == NTARGETS && DEFAULT_COLOR >= 0 && DEFAULT_COLOR <= MIX, "colour settings in range");
    for (int i = 0; i < 5000; i++) {
        r = r * 1664525u + 1013904223u;
        int k = pickColor(MIX, last, r >> 8);
        CHECK(k >= 0 && k < NTARGETS, "mix gives a real colour (%d)", k);
        CHECK(k != last, "mix never repeats (%d)", k);
        counts[k]++;
        last = k;
    }
    for (int i = 0; i < NTARGETS; i++) CHECK(counts[i] > 700, "mix uses %s (%d times)", TARGETS[i].name, counts[i]);
}

static void testPower() {
    printf("power\n");
    // every look, at every moment: the strip stays under the cap
    const Look looks[] = {L_IDLE, L_TARGET, L_HIT, L_MISS, L_COUNTDOWN, L_DONE, L_FIND, L_CAL_OK, L_CAL_BAD, L_SHOW, L_SECOND};
    float worst = 0;
    for (Look l : looks)
        for (int ci = 0; ci < NTARGETS; ci++)
            for (uint32_t t = 0; t < 3000; t += 37) {
                View v = base(l, t);
                v.target = TARGETS[ci].c;
                v.left = 1;
                render(f, v);
                CHECK(countLit(BODY, N - CAP) == 0, "look %d: the gap stays dark", l);
                float ma = cappedMa();
                if (ma > worst) worst = ma;
                CHECK(ma <= LED_MAX_MA + 1, "look %d colour %d t %u: %.0f mA", l, ci, t, ma);
            }
    printf("  brightest frame after the cap: %.0f mA (cap %d)\n", worst, LED_MAX_MA);
    // the full cap: a lit target really is bright (not dimmed for nothing)
    View v = base(L_TARGET, 0);
    v.target = CYAN;
    render(f, v);
    float k = powerScale(buf, N, LED_MAX_MA, LED_MA_PER_CH, LED_IDLE_MA);
    CHECK(cappedMa() > LED_MAX_MA * 0.97f, "a lit target uses the whole budget (%.0f mA)", cappedMa());
    printf("  a lit cyan target runs at %.0f %% brightness\n", k * 100);
    // idle, averaged over a breath: small next to the radio's ~100 mA
    double sum = 0;
    int n = 0;
    for (uint32_t now = 0; now < 3000; now += 10, n++) {
        View w = base(L_IDLE, 0);
        w.now = now;
        render(f, w);
        sum += frameMilliamps(buf, N, LED_MA_PER_CH, LED_IDLE_MA);
    }
    float idle = (float)(sum / n);
    printf("  idle strip: %.0f mA average (%.0f mA of it the LEDs' own standby)\n", idle, N * LED_IDLE_MA);
    CHECK(idle < 150, "idle strip under 150 mA (%.0f)", idle);
    // bank: INIU Pocket Rocket P50, 10,000 mAh at 3.7 V, about 85 % to 5 V
    float bankMah = 10000 * 3.7f / 5 * 0.85f;
    float board = 110;   // ESP32 with the radio on, board LED, sensor
    printf("  power bank (about %.0f mAh at 5 V): idle %.1f h; drills (lit half the time) %.1f h\n", bankMah,
           bankMah / (idle + board), bankMah / (0.5f * LED_MAX_MA + 0.5f * idle + board));
    CHECK(bankMah / (idle + board) > 10, "idles for 10 h or more");
}

// ---------------------------------------------------------------- the halo ring
// Two turns of the same strip behind the bevel (bevel.scad strip_at): no cap, no gap.
static Frame ring(buf, N, 0, 0);
static bool nearTwelve(float c, float w) { return c < w || c > 1 - w; }

static void testRingMap() {
    printf("ring: where each LED is\n");
    for (int i = 0; i < N; i++) {
        float c = ringClock(i);
        CHECK(c >= 0 && c < 1, "LED %d clock %.3f in range", i, c);
    }
    // each level turn runs anticlockwise (seen from the front) without a break, and nearly all the way round
    for (int turn = 0; turn < 2; turn++) {
        int a = turn ? RING_JOG1 : 0, b = turn ? N : RING_JOG0;
        for (int i = a + 1; i < b; i++) {
            float d = ringClock(i - 1) - ringClock(i);
            CHECK(d > 0 && d < 5.5f / 360, "turn %d: LED %d is %.1f degrees on from LED %d", turn, i, d * 360, i - 1);
        }
        // it starts 10 degrees left of 12 and ends 18 degrees right: the climb bridges the gap
        CHECK(nearTwelve(ringClock(a), 0.035f) && nearTwelve(ringClock(b - 1), 0.06f),
              "turn %d starts and ends near 12 o'clock (%.3f, %.3f)", turn, ringClock(a), ringClock(b - 1));
    }
    // the two turns sit one above the other, LED for LED, so they glow as one
    for (int i = 0; i < RING_JOG0; i++) {
        float d = fabsf(ringAngle(i) - ringAngle(i + RING_JOG1));
        CHECK(d < 1, "LED %d and LED %d line up (%.2f degrees apart)", i, i + RING_JOG1, d);
    }
    // the climb crosses 12 o'clock
    for (int i = RING_JOG0; i < RING_JOG1; i++)
        CHECK(nearTwelve(ringClock(i), 0.05f), "climb LED %d at 12 o'clock (%.3f)", i, ringClock(i));
    // every half hour on the clock has LEDs from both turns
    for (int h = 0; h < 24; h++) {
        int k = 0;
        for (int i = 0; i < N; i++) {
            float c = ringClock(i) * 24;
            if (c >= h && c < h + 1) k++;
        }
        CHECK(k >= 4, "half hour %d has %d LEDs", h, k);
    }
}

static void testRingLooks() {
    printf("ring: target, countdown, the climb's boost\n");
    View v = base(L_TARGET, 0);
    v.target = TARGETS[2].c;
    v.left = 1;
    renderRing(ring, v);
    CHECK(countLit() == N, "full time left: the whole ring (%d)", countLit());
    v.left = 0.5f;
    renderRing(ring, v);
    int half = countLit();
    CHECK(abs(half - N / 2) <= 4, "half the time: half the ring (%d)", half);
    for (int i = 0; i < N; i++)
        if (lit(i)) CHECK(ringClock(i) < 0.5f, "half the time: LED %d at %.2f is on the right side", i, ringClock(i));
    v.left = 0.25f;
    renderRing(ring, v);
    CHECK(abs(countLit() - N / 4) <= 4, "a quarter left: 12 to 3 o'clock (%d)", countLit());
    v.left = 0;
    renderRing(ring, v);
    CHECK(countLit() == 0, "no time left: dark");
    int prev = N + 1;
    for (float l = 1; l >= 0; l -= 0.01f) {
        v.left = l;
        renderRing(ring, v);
        int k = countLit();
        CHECK(k <= prev, "drains like a clock, never grows (%d after %d)", k, prev);
        prev = k;
    }
    // the climb's LEDs are boosted: they light less of the bevel each
    View s = base(L_SHOW, 0);
    s.target = {100, 60, 20};
    renderRing(ring, s);
    for (int i = 0; i < N; i++) {
        float k = (i >= RING_JOG0 && i < RING_JOG1) ? RING_JOG_BOOST : 1;
        CHECK(abs(buf[i * 3] - (int)(80 * k)) <= 1, "LED %d red %d, expected %.0f", i, buf[i * 3], 80 * k);
    }
    // 3, 2, 1: the whole ring, two thirds, a third
    int counts[3];
    for (int sec = 0; sec < 3; sec++) {
        View c = base(L_COUNTDOWN, sec * 1000 + 50);
        renderRing(ring, c);
        counts[sec] = countLit();
        for (int i = 0; i < N; i++)
            if (lit(i)) CHECK(ringClock(i) <= 1.0f - sec / 3.0f + 0.001f, "second %d: LED %d inside the arc", sec + 1, i);
        View d = base(L_COUNTDOWN, sec * 1000 + 700);
        renderRing(ring, d);
        CHECK(countLit() == 0, "second %d: a dark gap before the next", sec + 1);
    }
    CHECK(counts[0] == N && abs(counts[1] - 2 * N / 3) <= 4 && abs(counts[2] - N / 3) <= 4, "3, 2, 1: %d, %d, %d LEDs",
          counts[0], counts[1], counts[2]);
}

static void testRingStates() {
    printf("ring: idle, face down, on its edge\n");
    // idle: a slow breath at 12 o'clock only
    double sum = 0;
    int n = 0, most = 0;
    for (uint32_t now = 0; now < 3000; now += 10, n++) {
        View w = base(L_IDLE, 0);
        w.now = now;
        renderRing(ring, w);
        for (int i = 0; i < N; i++)
            if (lit(i)) CHECK(nearTwelve(ringClock(i), 0.035f), "idle: LED %d at %.3f is near 12 o'clock", i, ringClock(i));
        if (countLit() > most) most = countLit();
        sum += frameMilliamps(buf, N, LED_MA_PER_CH, LED_IDLE_MA);
    }
    CHECK(most >= 5 && most <= 20, "idle: a dot of %d LEDs", most);
    float idle = (float)(sum / n), standby = N * LED_IDLE_MA;
    printf("  idle ring: %.0f mA average (%.0f mA of it the LEDs' own standby)\n", idle, standby);
    CHECK(idle - standby < 30, "the dot itself uses under 30 mA, like the stick's cap (%.0f)", idle - standby);
    // face down: blinks red; after 30 s left alone, only a faint wink every 4 s
    View fd = base(L_IDLE, 0);
    fd.fallen = true;
    int on = 0;
    for (uint32_t now = 0; now < 4000; now += 50) {
        fd.now = now;
        renderRing(ring, fd);
        on += countLit() == N;
    }
    CHECK(on > 20 && on < 60, "face down: the whole ring blinks red (%d of 80)", on);
    CHECK(is(0, RED, 0.25f) || countLit() == 0, "face down: red");
    fd.stillFor = 40000;
    double fsum = 0;
    int fn = 0;
    for (uint32_t now = 0; now < 8000; now += 10, fn++) {
        fd.now = now;
        renderRing(ring, fd);
        fsum += frameMilliamps(buf, N, LED_MA_PER_CH, LED_IDLE_MA);
    }
    CHECK(fsum / fn - standby < 5, "left face down: %.0f mA over standby", fsum / fn - standby);
    // on its edge: a red dot that blinks
    View e = base(L_IDLE, 0);
    e.leaning = true;
    int dots = 0;
    for (uint32_t now = 0; now < 2800; now += 50) {
        e.now = now;
        renderRing(ring, e);
        if (countLit()) dots++;
        for (int i = 0; i < N; i++) if (lit(i)) CHECK(nearTwelve(ringClock(i), 0.035f), "edge: only the dot");
    }
    CHECK(dots > 15 && dots < 45, "on its edge: the dot blinks (%d of 56)", dots);
}

static void testRingPower() {
    printf("ring: power\n");
    const Look looks[] = {L_IDLE, L_TARGET, L_HIT, L_MISS, L_COUNTDOWN, L_DONE, L_FIND, L_CAL_OK, L_CAL_BAD, L_SHOW, L_SECOND};
    float worst = 0;
    for (Look l : looks)
        for (int ci = 0; ci < NTARGETS; ci++)
            for (uint32_t t = 0; t < 3000; t += 37) {
                View v = base(l, t);
                v.target = TARGETS[ci].c;
                v.left = 1;
                renderRing(ring, v);
                float ma = cappedMa();
                if (ma > worst) worst = ma;
                CHECK(ma <= LED_MAX_MA + 1, "ring look %d colour %d t %u: %.0f mA", l, ci, t, ma);
            }
    printf("  brightest ring frame after the cap: %.0f mA (cap %d)\n", worst, LED_MAX_MA);
    View v = base(L_TARGET, 0);
    v.target = CYAN;
    renderRing(ring, v);
    float k = powerScale(buf, N, LED_MAX_MA, LED_MA_PER_CH, LED_IDLE_MA);
    printf("  a lit cyan ring runs at %.0f %% brightness\n", k * 100);
    CHECK(cappedMa() > LED_MAX_MA * 0.97f, "a lit ring uses the whole budget (%.0f mA)", cappedMa());
}

static void testInvite() {
    printf("no phone: slap me to start\n");
    // the ring: a comet round the clock, a fifth of the way round, once every 3 s
    View v = base(L_IDLE, 0);
    v.invite = true;
    v.cap = TARGETS[3].c;
    double sum = 0;
    int n = 0, fewest = N, most = 0;
    float prevHead = -1, moved = 0;
    bool dim = true;
    for (uint32_t now = 0; now < 3000; now += 10, n++) {
        v.now = now;
        renderRing(ring, v);
        int c = countLit();
        if (c < fewest) fewest = c;
        if (c > most) most = c;
        int hi = 0, hv = -1;
        for (int i = 0; i < N; i++) {
            int b = buf[i * 3] + buf[i * 3 + 1] + buf[i * 3 + 2];
            if (b > hv) { hv = b; hi = i; }
            if (i < RING_JOG0 || i >= RING_JOG1)
                dim = dim && buf[i * 3] <= (uint8_t)(255 * INVITE_K) + 1 && buf[i * 3 + 2] <= (uint8_t)(200 * INVITE_K) + 1;
        }
        float head = ringClock(hi);
        if (prevHead >= 0) { float d = head - prevHead; d -= floorf(d); if (d < 0.5f) moved += d; }
        prevHead = head;
        sum += frameMilliamps(buf, N, LED_MA_PER_CH, LED_IDLE_MA);
    }
    CHECK(fewest >= 22 && most <= 34, "a comet of %d-%d LEDs (a fifth of the ring is about 29)", fewest, most);
    CHECK(moved > 0.9f && moved < 1.1f, "it goes round once in 3 s (%.2f turns)", moved);
    CHECK(dim, "at most 30 %% brightness");
    float ma = (float)(sum / n) - N * LED_IDLE_MA;
    printf("  slap me to start: %.0f mA average over standby\n", ma);
    CHECK(ma < 200, "cheap enough to wait all day (%.0f mA)", ma);
    v.now = 750;
    renderRing(ring, v);
    int at = -1, best = -1;
    for (int i = 0; i < N; i++) { int b = buf[i * 3] + buf[i * 3 + 2]; if (b > best) { best = b; at = i; } }
    CHECK(fabsf(ringClock(at) - 0.25f) < 0.03f, "at 0.75 s its head is at 3 o'clock: clockwise (%.3f)", ringClock(at));
    // the warnings come first, and a running drill shows its usual dot
    View w = base(L_IDLE, 0);
    w.invite = true;
    w.fallen = true;
    w.now = 400;
    renderRing(ring, w);
    CHECK(countLit() == N && is(0, RED, 0.25f), "face down: still the red warning");
    w = base(L_IDLE, 0);
    w.invite = true;
    w.leaning = true;
    w.now = 700;
    renderRing(ring, w);
    for (int i = 0; i < N; i++) if (lit(i)) CHECK(nearTwelve(ringClock(i), 0.035f), "on its edge: the red dot, not the comet");
    w = base(L_IDLE, 0);
    w.invite = true;
    w.drill = true;
    renderRing(ring, w);
    CHECK(countLit() >= 5 && countLit() <= 20, "a drill running: the waiting dot (%d)", countLit());
    View hit = base(L_HIT, 5000);
    hit.invite = true;
    renderRing(ring, hit);
    CHECK(countLit() == N && is(0, GREEN, 0.5f), "a hit's green hold isn't cut short");
    // the stick: its cap breathes quicker and brighter
    View st = base(L_IDLE, 0);
    st.invite = true;
    st.now = 750;
    render(f, st);
    CHECK(countLit(0, N - CAP) == 0 && countLit(N - CAP, N) == CAP, "stick: the cap only");
    const uint8_t *cp = buf + (N - 1) * 3;
    CHECK(abs(cp[0] - (int)(st.cap.r * 0.3f)) <= 1 && abs(cp[1] - (int)(st.cap.g * 0.3f)) <= 1 && abs(cp[2] - (int)(st.cap.b * 0.3f)) <= 1,
          "stick: the cap at 30 %% at the top of its breath (%d %d %d)", cp[0], cp[1], cp[2]);
}

int main() {
    testLayout();
    testTarget();
    testCountdown();
    testFlashes();
    testStates();
    testColors();
    testPower();
    testRingMap();
    testRingLooks();
    testRingStates();
    testRingPower();
    testInvite();
    printf("\n%d checks, %d failed\n", checks, failures);
    return failures ? 1 : 0;
}
