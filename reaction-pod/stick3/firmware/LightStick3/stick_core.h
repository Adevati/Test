// stick_core.h - the Light Stick's logic, with no Arduino code in it, so the
// same file is unit-tested on a PC (see ../test/test_core.cpp).
//
//   Motion  - gyro bias, gravity, tilt and stillness from the motion sensor (LSM6DS or MPU-6050)
//   Ground  - standing stick: a hit is a fall past 30 degrees
//   Rig     - hanging stick (or hanging halo ring): a hit is a sudden change in swing rate
//   Tap     - the halo ring lying on its feet: a hit is a sudden jolt
//   Drill   - the hub's game: countdown, pick a stick, time it, results
//   AutoPlay, Poke - play without the phone: slap any ring to start, and the next run starts by itself
//   power   - keep the LEDs under the current cap
//   Msg     - the ESP-NOW messages between sticks
//
// Units: time in ms, angles in degrees, rates in deg/s, acceleration in g.
#pragma once
#include <math.h>
#include <stdint.h>
#include <string.h>

namespace ls {

// ===================================================================== maths
struct V3 {
    float x = 0, y = 0, z = 0;
};
inline V3 v3(float x, float y, float z) { V3 v; v.x = x; v.y = y; v.z = z; return v; }
inline V3 operator+(V3 a, V3 b) { return v3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline V3 operator-(V3 a, V3 b) { return v3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline V3 operator*(V3 a, float k) { return v3(a.x * k, a.y * k, a.z * k); }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float len(V3 a) { return sqrtf(dot(a, a)); }
inline V3 unit(V3 a) { float l = len(a); return l > 1e-6f ? a * (1.0f / l) : v3(0, 0, 1); }
inline float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
const float RAD2DEG = 57.2957795f;

// One IMU reading: time, acceleration (g) and rotation rate (deg/s, raw).
struct Sample {
    uint32_t t;
    V3 acc;
    V3 gyro;
};

// ===================================================================== age profiles
struct Profile {
    const char *name;
    uint16_t rigDps;      // rig: smallest swing-rate jump that counts as a hit
    uint16_t timeoutMs;   // how long a stick stays lit before it's a miss
    uint16_t gapMin, gapMax;   // random wait before the next stick lights
    uint16_t tapCg;       // halo ring on the ground: smallest jolt that counts as a hit, in 1/100 g
};
static const Profile PROFILES[3] = {
    {"Ages 6-8", 45, 4000, 1000, 2500, 80},
    {"Ages 9-14", 70, 3000, 800, 2200, 120},
    {"Adults", 100, 2000, 600, 2000, 160},
};

// ===================================================================== motion
// Tracks gravity, gyro bias and stillness. "up" is the stick's axis in the
// sensor's frame: +Z when the sensor board lies chip-up on its shelf, and
// set exactly by "Calibrate level" on the phone page.
// In the halo ring, "up" is the face's normal: +Z, as the sensor lies chip-up
// on the bay's floor. Tilt is then 0 lying face up, 90 hanging, 180 face down.
class Motion {
  public:
    bool ring = false;       // the halo ring, not a stick
    V3 up = v3(0, 0, 1);
    V3 bias;                 // gyro bias, deg/s
    V3 grav = v3(0, 0, 1);   // low-passed acceleration
    V3 w;                    // bias-corrected rotation rate
    float tilt = 0;          // angle between the stick axis and vertical: 0 standing, 180 hanging
    bool still = false;
    uint32_t stillSince = 0;
    uint32_t now = 0;
    bool started = false;

    float stillDps = 8;      // still: turning slower than this...
    float stillG = 0.06f;    // ...and |a| within this of 1 g, steady

    void update(const Sample &s) {
        if (!started) { grav = s.acc; started = true; }
        now = s.t;
        w = s.gyro - bias;
        grav = grav + (s.acc - grav) * 0.15f;                 // about 30 ms at 200 Hz
        float a = len(s.acc);
        bool quietAcc = fabsf(a - 1.0f) < stillG && len(s.acc - grav) < 0.05f;
        bool q = quietAcc && len(w) < stillDps;
        if (q && !still) stillSince = s.t;
        still = q;
        // follow slow bias drift (temperature) while the stick is at rest
        if (quietAcc && len(w) < 25 && still && s.t - stillSince > 300)
            bias = bias + (s.gyro - bias) * 0.002f;
        tilt = acosf(clampf(dot(unit(grav), up), -1, 1)) * RAD2DEG;
    }
    uint32_t stillFor() const { return still ? now - stillSince : 0; }
    // a stick hangs upside down; the ring hangs on edge, its face sideways
    bool hanging() const { return ring ? (tilt > 55 && tilt < 125) : tilt > 120; }
    // rotation about the stick's own axis is ignored on the rig. For the ring that's rotation in the
    // plane of its face: it rocks in that plane on its eye, but a slap on the face swings it front to back.
    V3 swingRate() const { return w - up * dot(w, up); }
};

// Average a still stick's gyro at power-up to get the bias.
class BiasCal {
  public:
    V3 sum;
    int n = 0;
    bool spoiled = false;
    void add(const Sample &s) {
        if (fabsf(len(s.acc) - 1) > 0.08f) spoiled = true;
        if (n > 0 && len(s.gyro - sum * (1.0f / n)) > 10) spoiled = true;
        sum = sum + s.gyro;
        n++;
    }
    bool ok() const { return n >= 50 && !spoiled; }
    V3 result() const { return sum * (1.0f / (n ? n : 1)); }
};

enum class Ev : uint8_t { None, Hit, FellUnlit, Miss };
struct Event {
    Ev kind = Ev::None;
    uint32_t reactionMs = 0;
};

// ===================================================================== ground
// Standing stick. A slap tips it past 11.7 degrees, from where it can't come
// back, so a fall past 30 degrees is a hit. The reaction time is taken from
// the first sudden turn (onset), not from the moment it passes 30 degrees.
class Ground {
  public:
    float fallDeg = 30;
    float uprightDeg = 12;
    float levelDeg = 4;       // ready only if leaning less than this
    float onsetDps = 25;
    uint32_t readyMs = 1000;

    bool lit = false;
    uint32_t litAt = 0, onset = 0;
    bool onsetSet = false;
    bool down = false;        // lying, until someone stands it up

    bool upright(const Motion &m) const { return !down && m.tilt < uprightDeg; }
    bool level(const Motion &m) const { return m.tilt < levelDeg; }
    bool ready(const Motion &m) const { return upright(m) && level(m) && m.stillFor() >= readyMs; }

    void light(uint32_t now) { lit = true; litAt = now; onsetSet = false; }
    void unlight() { lit = false; }

    Event update(const Motion &m) {
        Event e;
        uint32_t now = m.now;
        float rate = len(m.w);
        if (lit && !onsetSet && rate > onsetDps) { onset = now; onsetSet = true; }
        // a bump that rocked it and settled again isn't the start of the hit
        if (lit && onsetSet && !down && rate < onsetDps * 0.4f && m.tilt < uprightDeg && now - onset > 400)
            onsetSet = false;
        if (!down && m.tilt > fallDeg && !m.hanging()) {
            down = true;
            if (lit) {
                lit = false;
                uint32_t t = (onsetSet && now - onset < 1500) ? onset : now;
                e.kind = Ev::Hit;
                e.reactionMs = t - litAt;
            } else {
                e.kind = Ev::FellUnlit;
            }
        }
        if (down && m.tilt < uprightDeg) down = false;    // stood back up
        return e;
    }
};

// ===================================================================== rig
// Hanging stick. A slap changes its swing rate within about 10 ms. A moving
// bar or a smooth swing changes it slowly. The "jump" is a second difference
// of the swing rate over 20 ms steps, w(t) - 2 w(t-20) + w(t-40): a smooth
// swing cancels out, a step from a slap doesn't.
class Rig {
  public:
    // settings
    float jumpDps = 70;          // from the age profile, or tuned
    float bgFactor = 3;          // shaking rig: threshold at least 3 x background
    float floorDps = 15;         // "still" on the rig
    uint32_t armMs = 500;        // still this long before it's ready...
    uint32_t shakeMs = 2500;     // ...or ready anyway after this, with the raised threshold
    uint32_t vetoMs = 80;        // another stick jumping within +-80 ms means the bar moved
    float vetoFrac = 0.5f;       // ...if its jump was at least half of ours
    uint32_t lockoutMs = 1000;
    uint32_t peerDelayMs = 45;   // a peer announces 40 ms after its jump starts, plus radio time

    // live values
    float jump = 0;              // latest jump, deg/s
    float peak2s = 0;            // biggest jump in the last 2 s (shown on the phone)
    float bg = 0;                // background: median of the last 8 one-second peaks
    bool lit = false;
    uint32_t litAt = 0, lastHit = 0;
    bool hitOnce = false;

    float thr() const { return jumpDps > bgFactor * bg ? jumpDps : bgFactor * bg; }

    bool ready(const Motion &m) const {
        if (hitOnce && m.now - lastHit < lockoutMs) return false;
        bool settled = m.now - lastLoud >= armMs;
        bool shaking = !settled && m.now - busySince >= shakeMs;
        return settled || shaking;
    }

    void light(uint32_t now) { lit = true; litAt = now; cand = false; }
    void unlight() { lit = false; cand = false; }

    // Another stick announced a jump; t is when the message arrived.
    void peerJump(uint32_t t, float mag) {
        peerT[peerHead] = t;
        peerMag[peerHead] = mag;
        peerHead = (peerHead + 1) % PEERS;
        if (peerN < PEERS) peerN++;
    }

    // Set when this stick should tell the others about a jump (and cleared by reading).
    bool takeAnnounce(float &mag) {
        if (!announce) return false;
        announce = false;
        mag = announceMag;
        return true;
    }

    Event update(const Motion &m) {
        Event e;
        uint32_t now = m.now;
        V3 w = m.swingRate();
        push(now, w);
        // settled: turning slower than the floor for armMs. busySince: when it last stopped being settled
        if (len(w) >= floorDps) lastLoud = now;
        bool settled = now - lastLoud >= armMs;
        if (wasSettled && !settled) busySince = now;
        wasSettled = settled;

        // jump: second difference over 20 ms steps
        V3 w20, w40;
        jump = 0;
        if (at(now - 20, w20) && at(now - 40, w40)) jump = len(w - w20 * 2 + w40);

        // background and the 2 s peak, from 1 s windows
        if (now - winStart >= 1000) {
            if (!winHadCand) addBgWindow(winMax);
            prevWinMax = winMax;
            winMax = 0;
            winHadCand = false;
            winStart = now;
        }
        if (jump > winMax) winMax = jump;
        peak2s = winMax > prevWinMax ? winMax : prevWinMax;

        float T = thr();
        // excursions: from the first sample above 25 % of the threshold until it falls back
        if (!inExc && jump > 0.25f * T) {
            inExc = true;
            excStart = now;
            excPeak = 0;
            announced = false;
            quiet = 0;
            V3 pre;
            wRef = at(now - 5, pre) ? pre : w;
            if (at(now - 45, pre)) slope = (wRef - pre) * (1.0f / 40);   // deg/s per ms
            else slope = V3();
        }
        if (inExc) {
            if (jump > excPeak) excPeak = jump;
            if (!announced && (now - excStart >= 40) && excPeak > 0.3f * T) {
                announced = true;
                announce = true;
                announceMag = excPeak;
            }
            if (jump < 0.15f * T) { if (++quiet >= 3) inExc = false; }
            else quiet = 0;
        }

        // a candidate: lit, a jump over the threshold, not locked out
        bool locked = hitOnce && now - lastHit < lockoutMs;
        if (lit && !cand && !locked && inExc && excPeak > T) {
            cand = true;
            t0 = excStart;
            candPeak = excPeak;
            persistSum = 0;
            persistN = 0;
            winHadCand = true;
        }
        if (cand) {
            if (excPeak > candPeak) candPeak = excPeak;
            uint32_t dt = now - t0;
            // persistence: 30-80 ms after the start, the rate still differs from
            // where the old swing was heading. A knock on the bar rings out sooner.
            if (dt >= 30 && dt <= 80) {
                V3 pred = wRef + slope * (float)dt;
                persistSum += len(w - pred);
                persistN++;
            }
            if (dt >= 130) {
                cand = false;
                bool persists = persistN > 0 && persistSum / persistN >= 0.5f * candPeak;
                bool vetoed = false;
                for (int i = 0; i < peerN; i++) {
                    int32_t ps = (int32_t)(peerT[i] - peerDelayMs);
                    int32_t d = ps - (int32_t)t0;
                    if (d < 0) d = -d;
                    if ((uint32_t)d <= vetoMs && peerMag[i] >= vetoFrac * candPeak) vetoed = true;
                }
                lastReject = !persists ? 1 : (vetoed ? 2 : 0);
                if (persists && !vetoed) {
                    lit = false;
                    hitOnce = true;
                    lastHit = now;
                    e.kind = Ev::Hit;
                    e.reactionMs = t0 - litAt;
                }
            }
        }
        return e;
    }

    // for tests and the tuning page: why the last candidate didn't count
    int lastReject = 0;      // 0 counted, 1 didn't persist (knock), 2 vetoed (bar)

  private:
    static const int N = 40;      // 200 ms of samples at 200 Hz
    uint32_t bt[N] = {0};
    V3 bw[N];
    int head = 0, count = 0;
    void push(uint32_t t, V3 w) {
        bt[head] = t;
        bw[head] = w;
        head = (head + 1) % N;
        if (count < N) count++;
    }
    // the newest sample at or before time t
    bool at(uint32_t t, V3 &out) const {
        for (int i = 1; i <= count; i++) {
            int k = (head - i + N) % N;
            if ((int32_t)(bt[k] - t) <= 0) {
                if (t - bt[k] > 8) return false;     // gap in the data
                out = bw[k];
                return true;
            }
        }
        return false;
    }

    static const int PEERS = 8;
    uint32_t peerT[PEERS] = {0};
    float peerMag[PEERS] = {0};
    int peerHead = 0, peerN = 0;

    float bgWin[8] = {0};
    int bgN = 0, bgHead = 0;
    void addBgWindow(float v) {
        bgWin[bgHead] = v;
        bgHead = (bgHead + 1) % 8;
        if (bgN < 8) bgN++;
        float s[8];
        for (int i = 0; i < bgN; i++) s[i] = bgWin[i];
        for (int i = 1; i < bgN; i++)
            for (int j = i; j > 0 && s[j - 1] > s[j]; j--) { float x = s[j]; s[j] = s[j - 1]; s[j - 1] = x; }
        bg = bgN ? (bgN % 2 ? s[bgN / 2] : 0.5f * (s[bgN / 2 - 1] + s[bgN / 2])) : 0;
    }

    uint32_t lastLoud = 0, busySince = 0;
    bool wasSettled = true;
    uint32_t winStart = 0;
    float winMax = 0, prevWinMax = 0;
    bool winHadCand = false;
    bool inExc = false, announced = false, announce = false;
    uint32_t excStart = 0;
    float excPeak = 0, announceMag = 0;
    int quiet = 0;
    V3 wRef, slope;
    bool cand = false;
    uint32_t t0 = 0;
    float candPeak = 0, persistSum = 0;
    int persistN = 0;
};

// ===================================================================== tap
// The halo ring lying face up on its 4 TPU feet. A slap pushes it down into its
// feet and it springs back: a jolt of a few g lasting 10-40 ms. The jolt is the
// acceleration minus its own slow average (about 0.25 s), in g. A hit is a jolt
// over the threshold while it's lit; the reaction time starts at the jolt's onset
// (its first sample over a quarter of the threshold). Feet landing on the floor
// nearby and bouncing balls make small jolts; a busy floor raises the threshold
// to 3 x the background, as on the rig.
class Tap {
  public:
    float tapG = 1.2f;            // from the age profile
    float bgFactor = 3;
    float lyingDeg = 35;          // face up: tilted less than this
    float faceDownDeg = 145;
    uint32_t readyMs = 600;       // still this long before it's ready
    uint32_t lockoutMs = 800;

    float jolt = 0;               // latest jolt, g
    float peak2s = 0;             // biggest in the last 2 s (shown on the phone)
    float bg = 0;                 // background: median of the last 8 one-second peaks
    bool lit = false;
    uint32_t litAt = 0, lastHit = 0;
    bool hitOnce = false;

    float thr() const { return tapG > bgFactor * bg ? tapG : bgFactor * bg; }
    bool lying(const Motion &m) const { return m.tilt < lyingDeg; }
    bool faceDown(const Motion &m) const { return m.tilt > faceDownDeg; }
    bool ready(const Motion &m) const {
        if (hitOnce && m.now - lastHit < lockoutMs) return false;
        return lying(m) && m.stillFor() >= readyMs;
    }
    void light(uint32_t now) { lit = true; litAt = now; }
    void unlight() { lit = false; }

    Event update(const Motion &m, const Sample &s) {
        Event e;
        uint32_t now = m.now;
        if (!started) { avg = s.acc; started = true; winStart = now; }
        jolt = len(s.acc - avg);
        avg = avg + (s.acc - avg) * 0.02f;
        if (now - winStart >= 1000) {
            if (!winHadHit) addBgWindow(winMax);
            prevWinMax = winMax;
            winMax = 0;
            winHadHit = false;
            winStart = now;
        }
        if (jolt > winMax) winMax = jolt;
        peak2s = winMax > prevWinMax ? winMax : prevWinMax;
        float T = thr();
        if (!inExc && jolt > 0.25f * T) { inExc = true; excStart = now; quiet = 0; }
        if (inExc) {
            if (jolt < 0.15f * T) { if (++quiet >= 4) inExc = false; }
            else quiet = 0;
        }
        bool locked = hitOnce && now - lastHit < lockoutMs;
        if (lit && !locked && jolt > T) {
            lit = false;
            hitOnce = true;
            lastHit = now;
            winHadHit = true;
            uint32_t t0 = (inExc && now - excStart < 100) ? excStart : now;
            e.kind = Ev::Hit;
            e.reactionMs = t0 > litAt ? t0 - litAt : 0;
        }
        return e;
    }

  private:
    bool started = false;
    V3 avg;
    uint32_t winStart = 0, excStart = 0;
    float winMax = 0, prevWinMax = 0;
    bool winHadHit = false, inExc = false;
    int quiet = 0;
    float bgWin[8] = {0};
    int bgN = 0, bgHead = 0;
    void addBgWindow(float v) {
        bgWin[bgHead] = v;
        bgHead = (bgHead + 1) % 8;
        if (bgN < 8) bgN++;
        float s[8];
        for (int i = 0; i < bgN; i++) s[i] = bgWin[i];
        for (int i = 1; i < bgN; i++)
            for (int j = i; j > 0 && s[j - 1] > s[j]; j--) { float x = s[j]; s[j] = s[j - 1]; s[j - 1] = x; }
        bg = bgN ? (bgN % 2 ? s[bgN / 2] : 0.5f * (s[bgN / 2 - 1] + s[bgN / 2])) : 0;
    }
};

// ===================================================================== rig tuning
// "Record quiet": the biggest jump while kids use the rig without touching
// the sticks. "Record slaps": the smallest of up to 10 real slaps. The
// suggested threshold sits halfway between.
class Tuner {
  public:
    enum Mode : uint8_t { Off, Quiet, Slaps };
    Mode mode = Off;
    float quietMax = 0;
    float slapMin = 0;
    uint8_t slaps = 0;
    uint32_t until = 0;

    void startQuiet(uint32_t now) { mode = Quiet; quietMax = 0; until = now + 60000; }
    void startSlaps() { mode = Slaps; slapMin = 0; slaps = 0; inSlap = false; }
    void stop() { mode = Off; }

    void update(uint32_t now, float jump) {
        if (mode == Quiet) {
            if (jump > quietMax) quietMax = jump;
            if ((int32_t)(now - until) >= 0) mode = Off;
        } else if (mode == Slaps) {
            // a slap: a burst above 25 deg/s; its peak counts once it has fallen back
            if (!inSlap && jump > 25) { inSlap = true; peak = 0; }
            if (inSlap) {
                if (jump > peak) peak = jump;
                if (jump < 10) {
                    inSlap = false;
                    slapMin = slaps == 0 ? peak : (peak < slapMin ? peak : slapMin);
                    if (++slaps >= 10) mode = Off;
                }
            }
        }
    }
    // 0 if there isn't enough data yet
    float suggestion() const {
        if (slaps == 0 || quietMax <= 0 || slapMin <= quietMax) return 0;
        return 0.5f * (quietMax + slapMin);
    }

  private:
    bool inSlap = false;
    float peak = 0;
};

// ===================================================================== LED power
// Estimated current of a frame (rgb triplets), in mA.
inline float frameMilliamps(const uint8_t *rgb, int leds, float maPerCh, float idleMa) {
    uint32_t sum = 0;
    for (int i = 0; i < leds * 3; i++) sum += rgb[i];
    return sum * maPerCh / 255.0f + leds * idleMa;
}
// Brightness scale (0..1) that keeps the frame under the cap.
inline float powerScale(const uint8_t *rgb, int leds, float capMa, float maPerCh, float idleMa) {
    float ma = frameMilliamps(rgb, leds, maPerCh, idleMa);
    float idle = leds * idleMa;
    if (ma <= capMa || ma <= idle) return 1.0f;
    float s = (capMa - idle) / (ma - idle);
    return s < 0 ? 0 : s;
}

// ===================================================================== messages
enum MsgType : uint8_t { M_BEACON = 1, M_STATUS, M_CMD, M_RESULT, M_JUMP,
    M_POKE     // a ring was slapped while not lit: "start", if the hub takes a slap as start now
};
enum Cmd : uint8_t {
    C_LIGHT = 1, C_OFF, C_COUNTDOWN, C_DONE, C_FIND, C_CAL_LEVEL, C_TUNE_QUIET, C_TUNE_SLAPS, C_TUNE_STOP,
    C_PLACE,   // versus: 1 you won (green), 2 you came second (your team colour), shown when you're hit
    C_SHOW     // show this colour for a moment: the colour just picked, or a ring's team in versus
};
enum Mode : uint8_t { MODE_STAND = 0, MODE_DOWN = 1, MODE_HANG = 2 };
enum StatusFlags : uint8_t {
    F_READY = 1, F_LEVEL = 2, F_LOWBATT = 4, F_FELL = 8, F_CAL = 16, F_TUNING = 32, F_RING = 64
};
const uint16_t TO_ALL = 0xFFFF;
const uint8_t MAGIC = 0x5A;

struct __attribute__((packed)) Msg {
    uint8_t magic;
    uint8_t type;
    uint16_t from;    // sender's id (from its MAC address)
    uint16_t to;      // TO_ALL or one stick's id
    uint16_t seq;     // sender's message number; repeats keep the same one
    union {
        struct __attribute__((packed)) {
            uint8_t drill;      // 1 while a drill runs
            uint8_t age;
            uint16_t thrDps;    // rig threshold for every stick
            uint8_t poke;       // 1: a slap on any ring starts a run now (no phone needed)
        } beacon;
        struct __attribute__((packed)) {
            uint8_t mode;
            uint8_t flags;
            int16_t tilt10;     // tilt x 10
            uint16_t battMv;
            uint16_t peak2s;    // rig: biggest jump in the last 2 s (ring lying down: biggest jolt, 1/100 g)
            uint16_t bg;        // rig: background
            uint16_t quietMax;  // tuning results
            uint16_t slapMin;
            uint8_t slaps;
        } status;
        struct __attribute__((packed)) {
            uint8_t cmd;
            uint8_t r, g, b;
            uint32_t timeoutMs; // up to minutes: beat the clock and versus light for the whole run
            uint16_t litSeq;    // which lighting this is, echoed in the result
            uint8_t place;      // C_PLACE: 1 first, 2 second
        } cmd;
        struct __attribute__((packed)) {
            uint16_t litSeq;
            uint8_t hit;        // 1 hit, 0 miss
            uint32_t ms;        // reaction time, or the run's time
        } result;
        struct __attribute__((packed)) {
            uint16_t mag;       // jump, deg/s
        } jump;
    } u;
};

// Drops repeats: remembers the last sequence number per sender.
class Dedupe {
  public:
    bool fresh(uint16_t from, uint16_t seq) {
        for (int i = 0; i < n; i++)
            if (id[i] == from) {
                if (last[i] == seq) return false;
                last[i] = seq;
                return true;
            }
        int k = n < 16 ? n++ : (int)(from % 16);
        id[k] = from;
        last[k] = seq;
        return true;
    }

  private:
    uint16_t id[16] = {0}, last[16] = {0};
    int n = 0;
};

// ===================================================================== drill (hub only)
struct StickView {
    uint16_t id = 0;
    bool online = false;
    bool ready = false;      // standing level and still, or hanging and settled
    uint8_t mode = MODE_STAND;
};

// The game: countdown, then light a random ready stick, wait for its hit or
// miss, wait a random gap, and repeat until the round is done.
// The drills. The hub runs one; each ring (or stick) only lights, detects and reports.
//   Random:     one lit at a time, any ready ring, the same one at most 3 times in a row
//   Sequence:   one lit at a time, in turn: ring 1, 2, 1, 2... It waits for the next ring to be ready, and
//               skips it only if it still isn't after 3 s (knocked face down, say)
//   Clock:      beat the clock: every ready ring lights at once and they all drain together over the
//               total time. Hit each before it runs out; a hit one stays green.
//   Versus:     a side-by-side race: two rings light at once, one blue, one orange, draining over the total
//               time. The faster hit wins (green); the other shows its team colour when it's hit.
enum DrillMode : uint8_t { DM_RANDOM = 0, DM_SEQUENCE, DM_CLOCK, DM_VERSUS, DM_COUNT };

class Drill {
  public:
    enum State : uint8_t { Idle, Countdown, Gap, Lit, Done };
    struct Out {
        enum Kind : uint8_t { None, Countdown, Light, Off, Place, Finish } kind = None;
        int stick = -1;
        uint16_t litSeq = 0;
        uint32_t timeoutMs = 0;   // Light: how long it stays lit
        int8_t team = -1;         // Light in versus: 0 blue, 1 orange
        uint8_t place = 0;        // Place: 1 first, 2 second
        bool celebrate = false;   // Finish: every ring shows "done" (random and sequence)
    };
    struct Outs {
        static const int CAP = 12;
        Out o[CAP];
        int n = 0;
        void add(const Out &x) { if (n < CAP) o[n++] = x; }
        int count(Out::Kind k) const {
            int c = 0;
            for (int i = 0; i < n; i++) c += o[i].kind == k;
            return c;
        }
        const Out *find(Out::Kind k, int stick = -1) const {
            for (int i = 0; i < n; i++) if (o[i].kind == k && (stick < 0 || o[i].stick == stick)) return &o[i];
            return nullptr;
        }
    };
    static const int MAXHITS = 30, MAXLIT = 8, MAX_STREAK = 3;
    static const uint32_t SKIP_MS = 3000;   // in turn: how long to wait for the next ring before skipping it
    struct Slot {
        int stick = -1;
        uint16_t seq = 0;
        uint8_t res = 0;          // 0 lit, 1 hit, 2 miss
        uint32_t ms = 0;
    };

    State st = Idle;
    DrillMode mode = DM_RANDOM;
    uint8_t hitsWanted = 10;
    uint32_t totalMs = 30000;     // clock and versus
    bool swap = false;            // versus: the first ring is orange, not blue
    Profile prof = PROFILES[1];
    uint8_t done = 0, hits = 0, misses = 0;
    uint32_t times[MAXHITS] = {0};
    int8_t who[MAXHITS] = {0};
    Slot slot[MAXLIT];
    int nLit = 0;
    int winner = -1;              // versus: the winning slot (0 blue, 1 orange), 2 a tie, -1 none
    uint16_t score[2] = {0, 0};   // versus wins, blue and orange, until reset
    uint16_t litSeq = 0;
    bool waitingForStick = false;

    void seed(uint32_t s) { rng = s ? s : 1; }
    bool multi() const { return mode == DM_CLOCK || mode == DM_VERSUS; }

    Outs start(uint32_t now, DrillMode m, uint8_t nHits, uint32_t total, bool sw, const Profile &p) {
        Outs r;
        prof = p;
        mode = m < DM_COUNT ? m : DM_RANDOM;
        hitsWanted = nHits > MAXHITS ? MAXHITS : (nHits ? nHits : 1);
        totalMs = total < 3000 ? 3000 : total;
        swap = sw;
        done = hits = misses = 0;
        nLit = 0;
        winner = -1;
        last = -1;
        streak = 0;
        waitingForStick = false;
        st = Countdown;
        tState = now;
        Out o;
        o.kind = Out::Countdown;
        r.add(o);
        return r;
    }
    Outs stop() {
        Outs r;
        if (st == Lit)
            for (int k = 0; k < nLit; k++)
                if (!slot[k].res) {
                    Out o;
                    o.kind = Out::Off;
                    o.stick = slot[k].stick;
                    o.litSeq = slot[k].seq;
                    r.add(o);
                }
        st = Idle;
        nLit = 0;
        return r;
    }
    void resetScore() { score[0] = score[1] = 0; }

    Outs tick(uint32_t now, const StickView *s, int n) {
        Outs r;
        if (st == Countdown && now - tState >= 3000) {
            st = Gap;
            tState = now;
            gap = multi() ? 0 : 300 + rnd(700);      // a race starts on "go"; a reaction drill after a random wait
        }
        if (st == Gap && now - tState >= gap) {
            if (multi()) lightAll(now, s, n, r);
            else lightOne(now, s, n, r);
        } else if (st == Lit && now - tState >= (multi() ? totalMs : (uint32_t)prof.timeoutMs) + 1500) {
            // no result came back from some: count a miss and turn them off
            for (int k = 0; k < nLit && st == Lit; k++)
                if (!slot[k].res) {
                    Out o;
                    o.kind = Out::Off;
                    o.stick = slot[k].stick;
                    o.litSeq = slot[k].seq;
                    r.add(o);
                    resolve(k, false, 0, now, r);
                }
        }
        return r;
    }

    // A ring reported a hit or a miss. Stale or repeated results are ignored.
    Outs result(int stick, uint16_t seq, bool hit, uint32_t ms, uint32_t now) {
        Outs r;
        if (st != Lit) return r;
        for (int k = 0; k < nLit; k++)
            if (slot[k].stick == stick && slot[k].seq == seq && !slot[k].res) {
                resolve(k, hit, ms, now, r);
                break;
            }
        return r;
    }

    uint32_t best() const {
        uint32_t b = 0;
        for (int i = 0; i < done && i < MAXHITS; i++) if (times[i] && (!b || times[i] < b)) b = times[i];
        return b;
    }
    uint32_t average() const {
        uint32_t s = 0, k = 0;
        for (int i = 0; i < done && i < MAXHITS; i++) if (times[i]) { s += times[i]; k++; }
        return k ? s / k : 0;
    }
    // beat the clock: the time the last ring was hit, if every one was; 0 if any ran out
    uint32_t clockTime() const {
        uint32_t m = 0;
        for (int k = 0; k < nLit; k++) {
            if (slot[k].res != 1) return 0;
            if (slot[k].ms > m) m = slot[k].ms;
        }
        return m;
    }
    // how long the rings have been lit (beat the clock, versus): 0 when none is
    uint32_t sinceLit(uint32_t now) const { return st == Lit ? now - tState : 0; }
    // versus: which ring is which team in the current or last race (-1: none)
    int teamStick(int team) const { return mode == DM_VERSUS && nLit == 2 && (team == 0 || team == 1) ? slot[team].stick : -1; }

  private:
    uint32_t rng = 1, tState = 0, gap = 0;
    int last = -1, streak = 0;
    uint32_t rnd(uint32_t n) {
        rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
        return n ? rng % n : 0;
    }
    static bool ok(const StickView &v) { return v.online && v.ready; }
    int chooseRandom(const StickView *s, int n) {
        int ready[16], k = 0;
        for (int i = 0; i < n && k < 16; i++) if (ok(s[i])) ready[k++] = i;
        if (!k) return -1;
        if (k > 1 && last >= 0 && streak >= MAX_STREAK) {   // not the same one a 4th time running
            int m = 0;
            for (int i = 0; i < k; i++) if (ready[i] != last) ready[m++] = ready[i];
            k = m;
        }
        return ready[rnd(k)];
    }
    // the next ring in turn after the last one: the next that is ready, or (online) the next that's on at all
    int chooseNext(const StickView *s, int n, bool online) {
        for (int j = 0; j < n; j++) {
            int i = last < 0 ? j : (last + 1 + j) % n;
            if (online ? s[i].online : ok(s[i])) return i;
        }
        return -1;
    }
    Out light(int k, int stick, uint32_t timeout, int8_t team) {
        slot[k] = Slot();
        slot[k].stick = stick;
        slot[k].seq = ++litSeq;
        Out o;
        o.kind = Out::Light;
        o.stick = stick;
        o.litSeq = slot[k].seq;
        o.timeoutMs = timeout;
        o.team = team;
        return o;
    }
    void lightOne(uint32_t now, const StickView *s, int n, Outs &r) {
        int pick;
        if (mode == DM_SEQUENCE) {
            int nx = chooseNext(s, n, true);
            if (nx >= 0 && ok(s[nx])) pick = nx;
            else if (now - tState >= gap + SKIP_MS) pick = chooseNext(s, n, false);   // still not ready: skip it
            else pick = -1;
        } else {
            pick = chooseRandom(s, n);
        }
        waitingForStick = pick < 0;
        if (pick < 0) return;
        st = Lit;
        tState = now;
        nLit = 1;
        r.add(light(0, pick, prof.timeoutMs, -1));
    }
    void lightAll(uint32_t now, const StickView *s, int n, Outs &r) {
        int ready[MAXLIT], k = 0;
        if (mode == DM_VERSUS) {
            // the first two rings switched on (by id), so the teams stay put; wait until both are ready
            for (int i = 0; i < n && k < 2; i++) if (s[i].online) ready[k++] = i;
            waitingForStick = k < 2 || !ok(s[ready[0]]) || !ok(s[ready[1]]);
            if (waitingForStick) return;
            if (swap) { int t = ready[0]; ready[0] = ready[1]; ready[1] = t; }
        } else {
            for (int i = 0; i < n && k < MAXLIT; i++) if (ok(s[i])) ready[k++] = i;
            waitingForStick = k < 1;
            if (waitingForStick) return;
        }
        st = Lit;
        tState = now;
        nLit = k;
        winner = -1;
        for (int i = 0; i < k; i++) r.add(light(i, ready[i], totalMs, mode == DM_VERSUS ? (int8_t)i : (int8_t)-1));
    }
    void resolve(int k, bool hit, uint32_t ms, uint32_t now, Outs &r) {
        Slot &sl = slot[k];
        sl.res = hit ? 1 : 2;
        sl.ms = hit ? ms : 0;
        if (done < MAXHITS) { times[done] = sl.ms; who[done] = (int8_t)sl.stick; }
        done++;
        if (hit) hits++; else misses++;
        if (!multi()) {
            streak = sl.stick == last ? streak + 1 : 1;
            last = sl.stick;
            nLit = 0;
            if (done >= hitsWanted) { finish(r, true); return; }
            st = Gap;
            tState = now;
            gap = prof.gapMin + rnd(prof.gapMax - prof.gapMin + 1);
            return;
        }
        if (mode == DM_VERSUS) placeVersus(r);
        for (int i = 0; i < nLit; i++) if (!slot[i].res) return;
        if (mode == DM_VERSUS && (winner == 0 || winner == 1)) score[winner]++;
        finish(r, false);
    }
    // The faster hit wins, by the times the rings measured, not by whose message came first. If a slower
    // result arrived first, the places are swapped when the faster one comes in.
    void placeVersus(Outs &r) {
        int w = -1;
        if (slot[0].res == 1 && slot[1].res == 1) w = slot[0].ms < slot[1].ms ? 0 : (slot[1].ms < slot[0].ms ? 1 : 2);
        else if (slot[0].res == 1) w = 0;
        else if (slot[1].res == 1) w = 1;
        if (w < 0 || w == winner) return;
        winner = w;
        for (int i = 0; i < 2; i++) {
            Out o;
            o.kind = Out::Place;
            o.stick = slot[i].stick;
            o.place = (w == 2 || w == i) ? 1 : 2;
            r.add(o);
        }
    }
    void finish(Outs &r, bool celebrate) {
        st = Done;
        Out o;
        o.kind = Out::Finish;
        o.celebrate = celebrate;
        r.add(o);
    }
};

// ===================================================================== play without the phone
// The hub's side. The setting (phone page, kept when switched off):
//   PLAY_PHONE:  only the phone page starts a run
//   PLAY_SLAP:   a slap on any ring that isn't lit starts one too
//   PLAY_REPEAT: as PLAY_SLAP, and after each run the next one starts by itself REST_MS later (the default).
//                A run with no hits at all means nobody's playing: the repeats stop until the next slap.
enum PlaySetting : uint8_t { PLAY_PHONE = 0, PLAY_SLAP, PLAY_REPEAT, PLAY_COUNT };

class AutoPlay {
  public:
    static const uint32_t SETTLE_MS = 2000;   // after a run ends, a slap doesn't start one for this long
    static const uint32_t REST_MS = 15000;    // repeat: from the end of one run to the next one's countdown
    uint8_t setting = PLAY_REPEAT;

    // a run just ended; anyHits: somebody played
    void finished(uint32_t now, bool anyHits) { doneAt = now; again = anyHits; }
    // a run started or was stopped: no repeat waiting
    void cancel() { again = false; }
    // does a slap start a run now? (st: the drill's state)
    bool takesPoke(uint8_t st, uint32_t now) const {
        if (setting == PLAY_PHONE || setting >= PLAY_COUNT) return false;
        if (st == Drill::Idle) return true;
        return st == Drill::Done && now - doneAt >= SETTLE_MS;
    }
    // a repeat is waiting: the next run will start by itself
    bool repeating(uint8_t st) const { return setting == PLAY_REPEAT && st == Drill::Done && again; }
    // while repeating: ms until the next run starts (0: now)
    uint32_t nextIn(uint32_t now) const { uint32_t e = now - doneAt; return e >= REST_MS ? 0 : REST_MS - e; }
    bool due(uint8_t st, uint32_t now) const { return repeating(st) && nextIn(now) == 0; }

  private:
    uint32_t doneAt = 0;
    bool again = false;
};

// The ring's side. While the hub takes a slap as "start" (its beacon says so), a ring that isn't lit arms its
// detector as if it were, once it's ready (lying flat and still, or hanging and settled). A hit then is a
// poke. It goes to the hub only if, a moment later, the ring is in the same pose (and, lying, still), so
// lifting a ring off the floor to hang it, or carrying it, doesn't start a run.
class Poke {
  public:
    uint32_t confirmMs = 700;
    bool armed = false, pending = false;
    uint8_t pose = MODE_DOWN;   // the pose it was armed in: MODE_STAND (a ring lying flat) or MODE_HANG
    uint32_t at = 0;

    // Each loop. want: the hub takes a slap as start, and this ring is neither lit nor counting down.
    // poseNow: MODE_STAND lying flat, MODE_HANG hanging, MODE_DOWN anything else (on its edge, face down, or
    // a standing stick). ready: its detector is ready. Returns +1: arm the detector, -1: disarm it, 0: leave it.
    int update(bool want, uint8_t poseNow, bool ready) {
        if (armed && (!want || poseNow != pose)) { armed = false; return -1; }
        if (!armed && !pending && want && ready && poseNow != MODE_DOWN) { armed = true; pose = poseNow; return 1; }
        return 0;
    }
    // the armed detector counted a hit
    void hit(uint32_t now) {
        if (!armed) return;
        armed = false;
        pending = true;
        at = now;
    }
    // Each loop: true once, when the poke should go to the hub. calm: lying, it's still again (a hanging ring
    // still swings from the slap, so pass true)
    bool confirm(uint32_t now, uint8_t poseNow, bool calm) {
        if (!pending || now - at < confirmMs) return false;
        pending = false;
        return poseNow == pose && calm;
    }
    // the hub lit it, or the countdown started: the detector isn't the poke's any more
    void cancel() { armed = pending = false; }
};

}  // namespace ls
