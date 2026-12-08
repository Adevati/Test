// looks.h - what the Light Stick's strip shows. No Arduino code in it, so
// it is unit-tested on a PC (../test/test_looks.cpp).
//
// The strip is one uncut 1 m strip wound in a spiral with its input at the
// bottom: LED 0 is the lowest, the last LED the highest, and the last
// `crown` LEDs make the top turn of the spiral.
#pragma once
#include <math.h>
#include <stdint.h>
#include <string.h>

namespace ls {

struct Rgb {
    uint8_t r, g, b;
};

const Rgb CYAN = {47, 217, 255}, GREEN = {40, 255, 70}, RED = {255, 40, 60};
const Rgb ORANGE = {255, 138, 31}, AMBER = {255, 120, 0}, WHITE = {232, 244, 255};
const Rgb MAGENTA = {255, 0, 200};

// ===================================================================== target colours
// The colours on the phone page. Green means a hit, red a miss and orange
// the countdown, so none of them (nor yellow, too close to orange) is on the list. "Mix" picks one of these at
// random each time.
struct NamedColor {
    const char *name;
    Rgb c;
};
static const NamedColor TARGETS[] = {
    {"Cyan", {47, 217, 255}}, {"Blue", {40, 80, 255}}, {"Purple", {160, 50, 255}},
    {"Pink", {255, 40, 200}}, {"White", {232, 244, 255}},
};
const int NTARGETS = sizeof(TARGETS) / sizeof(TARGETS[0]);
const int MIX = NTARGETS;   // the colour choice that means "mix"

// The colour index for the next target. `last` is the previous one, so mix
// never shows the same colour twice in a row.
inline int pickColor(int choice, int last, uint32_t rnd) {
    if (choice >= 0 && choice < NTARGETS) return choice;
    if (last < 0 || last >= NTARGETS) return (int)(rnd % NTARGETS);
    int k = (int)(rnd % (NTARGETS - 1));
    return k >= last ? k + 1 : k;
}

// ===================================================================== looks
enum Look : uint8_t { L_IDLE, L_TARGET, L_HIT, L_MISS, L_COUNTDOWN, L_DONE, L_FIND, L_CAL_OK, L_CAL_BAD, L_SHOW };

// How long a look lasts before the stick goes back to idle (or to its
// target, if one is lit). 0: until something changes it.
inline uint32_t lookMs(Look l) {
    switch (l) {
    case L_HIT: return 450;
    case L_MISS: return 700;
    case L_COUNTDOWN: return 3000;
    case L_DONE: return 2400;
    case L_FIND: return 3000;
    case L_CAL_OK:
    case L_CAL_BAD:
    case L_SHOW: return 1200;
    default: return 0;
    }
}
inline Look expire(Look l, uint32_t t, bool lit) {
    uint32_t d = lookMs(l);
    if (d && t > d) return lit ? L_TARGET : L_IDLE;
    return l;
}

// Everything about the stick that the strip shows.
struct View {
    Look look = L_IDLE;
    uint32_t t = 0;          // ms since the look started
    uint32_t now = 0;        // ms clock, for the idle animations
    Rgb target = CYAN;
    float left = 1;          // target: share of its time left, 1 at the start, 0 at the end
    bool imuOk = true;
    bool fallen = false;     // lying down when nobody hit it: stand me up
    bool moving = false;     // being carried or set out
    bool leaning = false;    // standing, but not level
    bool drill = false;      // a drill is running: waiting its turn
    uint32_t stillFor = 0;   // ms it has been still
};

inline float clamp01(float v) { return v < 0 ? 0 : (v > 1 ? 1 : v); }
inline float pulse(uint32_t t, uint32_t period) {
    return 0.5f - 0.5f * cosf(6.2831853f * (float)(t % period) / (float)period);
}

// A frame: rgb triplets, LED 0 at the bottom of the spiral.
class Frame {
  public:
    uint8_t *rgb;
    int n, crown;
    Frame(uint8_t *buf, int leds, int crownLeds) : rgb(buf), n(leds), crown(crownLeds) {}
    void clear() { memset(rgb, 0, (size_t)n * 3); }
    void set(int i, Rgb c, float k) {
        if (i < 0 || i >= n) return;
        k = clamp01(k);
        uint8_t *p = rgb + i * 3;
        p[0] = (uint8_t)(c.r * k);
        p[1] = (uint8_t)(c.g * k);
        p[2] = (uint8_t)(c.b * k);
    }
    void range(int a, int b, Rgb c, float k) { for (int i = a; i < b; i++) set(i, c, k); }   // LEDs a to b-1
    void fill(Rgb c, float k) { range(0, n, c, k); }
    void crownRing(Rgb c, float k) { range(n - crown, n, c, k); }
};

inline void render(Frame &f, const View &v) {
    f.clear();
    const uint32_t t = v.t, now = v.now;
    const int body = f.n - f.crown;
    if (!v.imuOk) {                                   // no motion sensor: blink magenta
        if ((now / 300) % 2) f.fill(MAGENTA, 0.15f);
        return;
    }
    switch (v.look) {
    case L_TARGET: {
        // The spiral drains from the top as the time runs out. The top turn stays lit.
        int lit = (int)ceilf(body * clamp01(v.left));
        f.range(0, lit, v.target, 1);
        f.crownRing(v.target, 1);
        break;
    }
    case L_HIT: f.fill(GREEN, 1.0f - 0.5f * clamp01(t / 450.0f)); break;
    case L_MISS:
        if ((t / 140) % 2 == 0) f.fill(RED, 1);
        break;
    case L_COUNTDOWN: {
        // 3, 2, 1: the whole spiral, then the lower two thirds, then the lower third, each a fading pulse
        uint32_t s = t / 1000;
        if (s > 2) s = 2;
        int top = f.n - (int)(s * f.n / 3);
        uint32_t ms = t % 1000;
        f.range(0, top, ORANGE, ms < 600 ? 1.0f - ms / 600.0f : 0);
        break;
    }
    case L_DONE: f.fill(GREEN, pulse(t, 800)); break;
    case L_FIND:
        if ((t / 200) % 2 == 0) f.fill(WHITE, 0.8f);
        break;
    case L_CAL_OK:
        if ((t / 250) % 2 == 0) f.fill(GREEN, 0.6f);
        break;
    case L_CAL_BAD:
        if ((t / 250) % 2 == 0) f.fill(RED, 0.6f);
        break;
    case L_SHOW: f.fill(v.target, 0.8f); break;     // the colour just picked on the phone page
    default:
        if (v.fallen) {
            if (!v.drill && v.stillFor > 30000) {
                if (now % 4000 < 200) f.set(f.n - 1, AMBER, 0.1f);   // lying still a long time: just a blip
            } else if ((now / 400) % 2) {
                f.fill(AMBER, 0.25f);                                // stand me up
            }
        } else if (v.moving) {
            f.crownRing(CYAN, 0.08f);                                // being set out: no warning yet
        } else if (v.leaning) {
            if ((now / 700) % 2) f.fill(AMBER, 0.2f);
        } else if (v.drill) {
            f.crownRing(CYAN, 0.06f);                                // waiting its turn
        } else {
            f.crownRing(CYAN, 0.02f + 0.06f * pulse(now, 3000));     // idle: the top turn breathes slowly
        }
    }
}

}  // namespace ls
