// looks.h - what the Light Stick's strip shows. No Arduino code in it, so
// it is unit-tested on a PC (../test/test_looks.cpp).
//
// The strip is one uncut 1 m strip wound in a spiral with its input at the
// bottom: LED 0 is the lowest, the last LED the highest. From the bottom:
//   the blade:  every LED up to the disc between the blade and the cap
//   the gap:    the `gap` LEDs at the disc, always dark
//   the cap:    the top `cap` LEDs, the last part-turn of the spiral, inside the cap.
// The cap has a colour of its own (config.h CAP_COLOR).
#pragma once
#include <math.h>
#include <stdint.h>
#include <string.h>

namespace ls {

struct Rgb {
    uint8_t r, g, b;
};

// Green: a hit. Red: a miss, and "not ready" (face down, on its edge, fallen over). White: the countdown.
const Rgb CYAN = {47, 217, 255}, GREEN = {40, 255, 70}, RED = {255, 0, 30};
const Rgb ORANGE = {255, 120, 0}, WHITE = {232, 244, 255};
const Rgb MAGENTA = {255, 0, 200};

// ===================================================================== target colours
// The colours on the phone page. Green means a hit, red a miss (or not ready) and white the countdown, so none
// of them (nor yellow, too close to green and orange) is on the list. "Mix" picks one of these at random each
// time. In versus the two rings are team blue and team orange.
struct NamedColor {
    const char *name;
    Rgb c;
};
static const NamedColor TARGETS[] = {
    {"Cyan", {47, 217, 255}}, {"Blue", {40, 80, 255}}, {"Purple", {160, 50, 255}},
    {"Pink", {255, 40, 200}}, {"Orange", {255, 120, 0}},
};
const int NTARGETS = sizeof(TARGETS) / sizeof(TARGETS[0]);
const int MIX = NTARGETS;   // the colour choice that means "mix"
const int TEAM[2] = {1, 4}; // versus: team blue and team orange (TARGETS index)

// The cap's colour: one of the target colours, or (any other setting) the
// same as the blade's target colour.
inline Rgb capColor(int setting, Rgb target) {
    return setting >= 0 && setting < NTARGETS ? TARGETS[setting].c : target;
}

// The colour index for the next target. `last` is the previous one, so mix
// never shows the same colour twice in a row.
inline int pickColor(int choice, int last, uint32_t rnd) {
    if (choice >= 0 && choice < NTARGETS) return choice;
    if (last < 0 || last >= NTARGETS) return (int)(rnd % NTARGETS);
    int k = (int)(rnd % (NTARGETS - 1));
    return k >= last ? k + 1 : k;
}

// ===================================================================== looks
// L_SECOND: versus, hit but beaten: its team colour, held like a hit's green.
enum Look : uint8_t { L_IDLE, L_TARGET, L_HIT, L_MISS, L_COUNTDOWN, L_DONE, L_FIND, L_CAL_OK, L_CAL_BAD, L_SHOW, L_SECOND };

// A hit stays green this long, unless the next target, a new start or "reset lights" on the phone page
// comes first. So does the end of a drill, and second place in versus.
const uint32_t HOLD_MS = 15000;

// How long a look lasts before the stick goes back to idle (or to its
// target, if one is lit). 0: until something changes it.
inline uint32_t lookMs(Look l) {
    switch (l) {
    case L_HIT:
    case L_DONE:
    case L_SECOND: return HOLD_MS;
    case L_MISS: return 700;
    case L_COUNTDOWN: return 3000;
    case L_FIND: return 3000;
    case L_CAL_OK:
    case L_CAL_BAD: return 1200;
    case L_SHOW: return 2000;
    default: return 0;
    }
}

// A held glow: a bright flash starting at `from` ms that eases to half in 450 ms, holds, and fades out over
// the last second of HOLD_MS.
inline float holdK(uint32_t t, uint32_t from = 0) {
    if (t < from) return 0;
    if (t < from + 450) return 1.0f - 0.5f * (float)(t - from) / 450.0f;
    if (t + 1000 < HOLD_MS) return 0.5f;
    if (t >= HOLD_MS) return 0;
    return 0.5f * (float)(HOLD_MS - t) / 1000.0f;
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
    Rgb cap = TARGETS[3].c;  // the cap's own colour
    float left = 1;          // target: share of its time left, 1 at the start, 0 at the end
    bool imuOk = true;
    bool fallen = false;     // lying down when nobody hit it: stand me up
    bool moving = false;     // being carried or set out
    bool leaning = false;    // standing, but not level
    bool drill = false;      // a drill is running: waiting its turn
    bool invite = false;     // no drill, and a slap starts one: "slap me"
    uint32_t stillFor = 0;   // ms it has been still
};

const float RAD2DEG_LOOKS = 57.2957795f;
inline float clamp01(float v) { return v < 0 ? 0 : (v > 1 ? 1 : v); }
inline float pulse(uint32_t t, uint32_t period) {
    return 0.5f - 0.5f * cosf(6.2831853f * (float)(t % period) / (float)period);
}
// The end of a drill: three green pulses, the last at its brightest at 2 s, then the held glow.
inline float doneK(uint32_t t) { return t < 2000 ? pulse(t, 800) : holdK(t, 2000); }

// A frame: rgb triplets, LED 0 at the bottom of the spiral.
class Frame {
  public:
    uint8_t *rgb;
    int n, cap, gap;
    Frame(uint8_t *buf, int leds, int capLeds, int gapLeds) : rgb(buf), n(leds), cap(capLeds), gap(gapLeds) {}
    int blade() const { return n - cap - gap; }   // LEDs 0 .. blade()-1 light the blade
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
    void capRing(Rgb c, float k) { range(n - cap, n, c, k); }
    void darkGap() { range(blade(), n - cap, Rgb{0, 0, 0}, 0); }
};

inline void renderLook(Frame &f, const View &v) {
    const uint32_t t = v.t, now = v.now;
    const int body = f.blade();
    if (!v.imuOk) {                                   // no motion sensor: blink magenta
        if ((now / 300) % 2) f.fill(MAGENTA, 0.15f);
        return;
    }
    switch (v.look) {
    case L_TARGET: {
        // The blade drains from the top as the time runs out. The cap stays lit in its own colour.
        int lit = (int)ceilf(body * clamp01(v.left));
        f.range(0, lit, v.target, 1);
        f.capRing(v.cap, 1);
        break;
    }
    case L_HIT: f.fill(GREEN, holdK(t)); break;
    case L_SECOND: f.fill(v.target, holdK(t)); break;   // versus: hit, but the other team was faster
    case L_MISS:
        if ((t / 140) % 2 == 0) f.fill(RED, 1);
        break;
    case L_COUNTDOWN: {
        // 3, 2, 1: the whole blade, then its lower two thirds, then its lower third, each a fading
        // pulse. The cap pulses with each count.
        uint32_t s = t / 1000;
        if (s > 2) s = 2;
        int top = body - (int)(s * body / 3);
        uint32_t ms = t % 1000;
        float k = ms < 600 ? 1.0f - ms / 600.0f : 0;
        f.range(0, top, WHITE, k);
        f.capRing(WHITE, k);
        break;
    }
    case L_DONE: f.fill(GREEN, doneK(t)); break;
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
                if (now % 4000 < 200) f.set(f.n - 1, RED, 0.1f);   // lying still a long time: just a blip
            } else if ((now / 400) % 2) {
                f.fill(RED, 0.25f);                                  // stand me up
            }
        } else if (v.moving) {
            f.capRing(v.cap, 0.12f);                                 // being set out: no warning yet
        } else if (v.leaning) {
            if ((now / 700) % 2) f.fill(RED, 0.2f);
        } else if (v.drill) {
            f.capRing(v.cap, 0.10f);                                 // waiting its turn
        } else if (v.invite) {
            f.capRing(v.cap, 0.06f + 0.24f * pulse(now, 1500));      // slap me to start: a quicker, brighter breath
        } else {
            f.capRing(v.cap, 0.03f + 0.09f * pulse(now, 3000));      // idle: the cap breathes slowly
        }
    }
}

inline void render(Frame &f, const View &v) {
    f.clear();
    renderLook(f, v);
    f.darkGap();
}

// ===================================================================== the halo ring
// (disc/bevel.scad, config.h RING 1) The strip goes twice round the ring behind
// the bevel, starting just left of 12 o'clock and running anticlockwise (seen
// from the front): the bottom turn (LEDs 0-68), a climb of 6 LEDs at 12 o'clock
// (69-74), then the top turn (75-143). The two turns glow together through the
// diffuser, so the looks work round the clock, not along the strip.
const int RING_JOG0 = 69, RING_JOG1 = 75;     // the climb: LEDs 69-74
const float RING_JOG_BOOST = 1.65f;           // they light less of the bevel each (light model)

// An LED's angle, anticlockwise from 3 o'clock, as bevel.scad's strip_at().
inline float ringAngle(int i) {
    const float L1 = 336.0f / 360.0f * 6.2831853f * 81.7f;   // one level turn of the strip, mm
    const float LJ = 1000.0f - 2 * L1;                       // the climb
    float s = (i + 0.5f) * 1000.0f / 144.0f;                 // along the strip, mm
    float a;
    if (s < L1) a = 98 + s / 81.7f * RAD2DEG_LOOKS;
    else if (s < L1 + LJ) a = 74 + 24 * (s - L1) / LJ;
    else a = 98 + (s - L1 - LJ) / 81.7f * RAD2DEG_LOOKS;
    return fmodf(a, 360.0f);
}
// Where an LED is round the ring, as a clock: 0 at 12 o'clock, 0.25 at 3, 0.5 at 6, 0.75 at 9.
inline float ringClock(int i) {
    float c = (90.0f - ringAngle(i)) / 360.0f;
    return c - floorf(c);
}
// Light the LEDs from 12 o'clock clockwise round to `frac` of the way round.
inline void ringArc(Frame &f, float frac, Rgb c, float k) {
    for (int i = 0; i < f.n; i++) if (ringClock(i) < frac) f.set(i, c, k);
}
// A small glow at 12 o'clock (about 22 degrees across), so you can see it's on.
inline void ringDot(Frame &f, Rgb c, float k) {
    for (int i = 0; i < f.n; i++) {
        float d = ringClock(i);
        if (d < 0.03f || d > 0.97f) f.set(i, c, k);
    }
}
// "Slap me to start": a comet running clockwise round the ring once every INVITE_MS, its tail a fifth of
// the way round, fading behind it.
const uint32_t INVITE_MS = 3000;
const float INVITE_TAIL = 0.2f, INVITE_K = 0.3f;
inline void ringComet(Frame &f, uint32_t now, Rgb c) {
    float head = (float)(now % INVITE_MS) / (float)INVITE_MS;
    for (int i = 0; i < f.n; i++) {
        float d = head - ringClock(i);           // how far behind the head, round the clock
        d -= floorf(d);
        if (d < INVITE_TAIL) f.set(i, c, INVITE_K * (1.0f - d / INVITE_TAIL));
    }
}
// The climb's LEDs light less of the bevel each: drive them brighter.
inline void ringJog(Frame &f) {
    for (int i = RING_JOG0; i < RING_JOG1 && i < f.n; i++)
        for (int j = 0; j < 3; j++) {
            float v = f.rgb[i * 3 + j] * RING_JOG_BOOST;
            f.rgb[i * 3 + j] = (uint8_t)(v > 255 ? 255 : v);
        }
}

inline void renderRingLook(Frame &f, const View &v) {
    const uint32_t t = v.t, now = v.now;
    if (!v.imuOk) {
        if ((now / 300) % 2) f.fill(MAGENTA, 0.15f);
        return;
    }
    switch (v.look) {
    case L_TARGET: ringArc(f, clamp01(v.left), v.target, 1); break;   // drains back to 12 o'clock, like a clock
    case L_HIT: f.fill(GREEN, holdK(t)); break;
    case L_SECOND: f.fill(v.target, holdK(t)); break;   // versus: hit, but the other team was faster
    case L_MISS:
        if ((t / 140) % 2 == 0) f.fill(RED, 1);
        break;
    case L_COUNTDOWN: {
        // 3, 2, 1: the whole ring, then two thirds, then a third, each a fading pulse
        uint32_t s = t / 1000;
        if (s > 2) s = 2;
        uint32_t ms = t % 1000;
        ringArc(f, 1.0f - s / 3.0f + 0.001f, WHITE, ms < 600 ? 1.0f - ms / 600.0f : 0);
        break;
    }
    case L_DONE: f.fill(GREEN, doneK(t)); break;
    case L_FIND:
        if ((t / 200) % 2 == 0) f.fill(WHITE, 0.8f);
        break;
    case L_CAL_OK:
        if ((t / 250) % 2 == 0) f.fill(GREEN, 0.6f);
        break;
    case L_CAL_BAD:
        if ((t / 250) % 2 == 0) f.fill(RED, 0.6f);
        break;
    case L_SHOW: f.fill(v.target, 0.8f); break;
    default:
        if (v.fallen) {                                          // face down: turn me over
            if (!v.drill && v.stillFor > 30000) {
                if (now % 4000 < 200) ringDot(f, RED, 0.1f);
            } else if ((now / 400) % 2) {
                f.fill(RED, 0.25f);
            }
        } else if (v.moving) {
            ringDot(f, v.cap, 0.12f);
        } else if (v.leaning) {                                  // propped up on its edge, not lying or hanging
            if ((now / 700) % 2) ringDot(f, RED, 0.3f);
        } else if (v.drill) {
            ringDot(f, v.cap, 0.10f);
        } else if (v.invite) {
            ringComet(f, now, v.cap);                            // slap me to start
        } else {
            ringDot(f, v.cap, 0.03f + 0.09f * pulse(now, 3000));  // idle: 12 o'clock breathes slowly
        }
    }
}

inline void renderRing(Frame &f, const View &v) {
    f.clear();
    renderRingLook(f, v);
    ringJog(f);
}

}  // namespace ls
