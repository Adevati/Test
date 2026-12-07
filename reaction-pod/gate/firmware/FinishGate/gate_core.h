// gate_core.h - the finish gate's logic. No Arduino calls, so it runs in the PC tests too.
//
//   LunaParser  reads the TF-Luna's 9-byte serial frames
//   Lane        learns what the sensor sees with nobody there, and reports beam crossings
//   Button      one button: short press, long press (1 s), very long press (3 s)
//   Gate        the modes and the clock: RACE, SOLO 15, SOLO 30, LAP
//   Screen      a 32 x 16 picture, with a big seven-segment font and a small 3 x 5 font
//   render()    draws the gate's state onto the Screen
//   toStrip()   maps the picture onto the two serpentine panels, with the current cap
#pragma once
#include <stdint.h>
#include <stdio.h>
#include <string.h>

namespace fg {

// ---------------------------------------------------------------- colours
struct RGB { uint8_t r, g, b; };
inline bool operator==(RGB a, RGB b) { return a.r == b.r && a.g == b.g && a.b == b.b; }
// The times are pure green: per milliamp it's the brightest WS2812B colour (green ~700 mcd, red ~400,
// blue ~190), and the current cap makes milliamps the limit in sunlight.
const RGB BLACK{0, 0, 0}, CYAN{0, 200, 255}, GREEN{0, 255, 0}, RED{255, 0, 0}, ORANGE{255, 70, 0},
    YELLOW{255, 190, 0}, AMBER{255, 120, 0}, WHITE{200, 220, 255};

// ---------------------------------------------------------------- TF-Luna
// Frame: 0x59 0x59 distL distH ampL ampH tempL tempH sum, sum = low byte of the first 8 added.
// Distance in cm. Benewake: the distance is unreliable when amp < 100 or amp = 65535.
struct LunaParser {
    uint8_t buf[9];
    uint8_t n = 0;
    uint16_t dist = 0, amp = 0;
    uint32_t good = 0, bad = 0;
    bool feed(uint8_t b) {
        if (n == 0) { if (b == 0x59) buf[n++] = b; return false; }
        if (n == 1) { if (b == 0x59) buf[n++] = b; else n = 0; return false; }
        buf[n++] = b;
        if (n < 9) return false;
        n = 0;
        uint8_t sum = 0;
        for (int i = 0; i < 8; i++) sum += buf[i];
        if (sum != buf[8]) { bad++; return false; }
        dist = buf[2] | (buf[3] << 8);
        amp = buf[4] | (buf[5] << 8);
        good++;
        return true;
    }
};

// Command that sets the TF-Luna's frame rate (1-250 Hz): 0x5A len id data.. sum.
inline int lunaRateCmd(uint8_t *out, uint16_t hz) {
    out[0] = 0x5A; out[1] = 0x06; out[2] = 0x03; out[3] = hz & 0xFF; out[4] = hz >> 8;
    uint8_t sum = 0;
    for (int i = 0; i < 5; i++) sum += out[i];
    out[5] = sum;
    return 6;
}

// When a frame is read, later frames may already be waiting in the serial buffer.
// The frame being read arrived about one frame period earlier for each one behind it.
inline uint32_t frameTime(uint32_t now, int bytesWaiting, uint32_t periodMs) {
    return now - (uint32_t)(bytesWaiting / 9) * periodMs;
}

// ---------------------------------------------------------------- the lane
// The sensor looks across the lane. Anything nearer than the threshold "breaks the beam".
// threshold = the lane limit (LANE_MAX_CM), or 80 % of the nearest thing that stays in view
// (a fence, a wall), whichever is nearer. The background is learned in windows of a few seconds:
// the nearest distance seen in at least 20 % of a window's readings. A runner going past
// is in view for well under that, so only things that stay put count.
struct LaneCfg {
    uint16_t maxCm = 250;      // lane limit: the TF-Luna's range on dark clothes in full sun
    uint16_t minCm = 20;       // the TF-Luna can't measure nearer than this
    uint16_t badCm = 45;       // background nearer than this: the window is blocked
    uint32_t windowMs = 2500;  // learning window
    uint8_t presencePct = 20;  // share of a window's readings that makes a thing "background"
    uint16_t minAmp = 100;     // weaker returns are noise
    uint8_t confirm = 2;       // blocked readings in a row that make a crossing
    uint32_t clearMs = 150;    // beam must be clear this long before the next crossing
    uint32_t lostMs = 500;     // no frames for this long: sensor unplugged
};

class Lane {
  public:
    static const int BINS = 32;    // 10 cm bins out to 3.2 m: beyond that nothing limits the lane
    LaneCfg cfg;
    bool learning = true;          // false while the clock runs: the background stays put
    uint16_t bg = 0;               // learned background in cm (0: nothing in range)
    uint32_t crossT = 0;           // time of the first blocked reading of the last crossing

    uint16_t threshold() const {
        if (!bg) return cfg.maxCm;
        uint16_t t = (uint16_t)(bg * 8 / 10);
        return t < cfg.maxCm ? t : cfg.maxCm;
    }
    bool blocked() const { return inBeam; }
    bool laneBad() const { return bg && bg < cfg.badCm; }
    bool alive(uint32_t now) const { return seen && (int32_t)(now - lastT) < (int32_t)cfg.lostMs; }
    uint16_t lastCm() const { return last; }

    // One sensor reading. Returns true on a new crossing (time in crossT).
    bool update(uint32_t t, uint16_t cm, uint16_t amp) {
        bool valid = cm >= cfg.minCm && amp >= cfg.minAmp;
        if (!seen) { seen = true; winT = t; }
        lastT = t;
        last = valid ? cm : 0;
        learn(t, valid, cm);
        bool b = valid && cm < threshold();
        if (b) {
            if (run == 0) firstT = t;
            if (run < 255) run++;
            lastBlockT = t;
        } else {
            run = 0;
        }
        if (inBeam && !b && t - lastBlockT >= cfg.clearMs) inBeam = false;
        if (!inBeam && run >= cfg.confirm) {
            inBeam = true;
            crossT = firstT;
            return true;
        }
        return false;
    }

  private:
    bool seen = false, inBeam = false;
    uint8_t run = 0;
    uint32_t lastT = 0, firstT = 0, lastBlockT = 0, winT = 0;
    uint16_t last = 0, total = 0;
    uint16_t hist[BINS] = {};

    void learn(uint32_t t, bool valid, uint16_t cm) {
        if (!learning) { restart(t); return; }
        total++;
        if (valid && cm < BINS * 10) hist[cm / 10]++;
        if (t - winT < cfg.windowMs) return;
        if (total >= 20) {                        // a full window: update the background
            uint32_t need = (uint32_t)total * cfg.presencePct / 100, sum = 0;
            uint16_t found = 0;
            for (int i = 0; i < BINS && !found; i++) {
                sum += hist[i];
                if (sum >= need) found = (uint16_t)(i * 10 > 0 ? i * 10 : 1);   // the bin's near edge
            }
            bg = found;
        }
        restart(t);
    }
    void restart(uint32_t t) {
        memset(hist, 0, sizeof hist);
        total = 0;
        winT = t;
    }
};

// ---------------------------------------------------------------- the button
enum Btn : uint8_t { NONE = 0, SHORT, LONG, VLONG };

class Button {
  public:
    uint32_t debounceMs = 30, longMs = 1000, vlongMs = 3000;
    // pressed: the raw pin reading (true = pressed). Returns an event when the button is let go.
    Btn update(uint32_t now, bool pressed) {
        if (pressed != raw) { raw = pressed; rawT = now; }
        if (raw != down && now - rawT >= debounceMs) {
            down = raw;
            if (down) { downT = now; return NONE; }
            uint32_t held = now - downT;
            return held >= vlongMs ? VLONG : held >= longMs ? LONG : SHORT;
        }
        return NONE;
    }
    uint32_t held(uint32_t now) const { return down ? now - downT : 0; }
    bool isDown() const { return down; }

  private:
    bool raw = false, down = false;
    uint32_t rawT = 0, downT = 0;
};

// ---------------------------------------------------------------- the gate
enum Mode : uint8_t { RACE = 0, SOLO_SHORT, SOLO_LONG, LAP, MODES };
enum Phase : uint8_t { IDLE = 0, WALK, COUNT, HOLD, ARMED, RUN };
enum Banner : uint8_t { NO_BANNER = 0, MODE_BANNER, BRIGHT_BANNER };

struct GateCfg {
    uint16_t soloShortS = 15, soloLongS = 30;   // SOLO walk-back times
    uint32_t countMs = 3000;                    // 3-2-1
    uint32_t holdMinMs = 500, holdMaxMs = 1500; // SET is held this long, at random
    uint32_t minRunMs = 1000;                   // crossings sooner than this after GO are ignored
    uint32_t minLapMs = 3000;                   // LAP: the finish must be at least this long after the start
    uint32_t maxRunMs = 600000;                 // a run this long is cancelled
    uint32_t goShowMs = 1000;                   // GO stays up this long, then the running time
    uint32_t bannerMs = 2000;
};

const uint8_t BRIGHT_LEVELS = 4;
const uint8_t BRIGHT_PCT[BRIGHT_LEVELS] = {100, 60, 30, 12};

struct Result {
    bool have = false;
    uint32_t ms = 0, at = 0;
    bool best = false, manual = false;
};

class Gate {
  public:
    GateCfg cfg;
    Mode mode = RACE;
    Phase phase = IDLE;
    uint8_t bright = 0;          // index into BRIGHT_PCT
    uint32_t phaseT = 0, holdMs = 0, startT = 0;
    bool goPending = false;      // GO decided: the clock starts when GO is on the panels
    Result last;
    uint32_t bestMs = 0;
    Banner banner = NO_BANNER;
    uint32_t bannerT = 0;
    bool newResult = false;      // set when a run ends; the sketch prints it and clears this

    void seed(uint32_t s) { rnd = s ? s : 1; }

    uint32_t walkMs() const {
        return 1000u * (mode == SOLO_LONG ? cfg.soloLongS : cfg.soloShortS) - cfg.countMs;
    }
    uint32_t elapsed(uint32_t now) const {
        return phase == RUN && !goPending ? now - startT : 0;
    }
    bool bannerOn(uint32_t now) const { return banner && now - bannerT < cfg.bannerMs; }

    void button(Btn b, uint32_t now) {
        if (b == NONE) return;
        switch (phase) {
        case IDLE:
            if (b == SHORT) {
                if (mode == RACE) enter(COUNT, now);
                else if (mode == LAP) enter(ARMED, now);
                else enter(WALK, now);
                last.have = false;
            } else if (b == LONG) {
                mode = (Mode)((mode + 1) % MODES);
                last.have = false;
                bestMs = 0;
                banner = MODE_BANNER;
                bannerT = now;
            } else {
                bright = (bright + 1) % BRIGHT_LEVELS;
                banner = BRIGHT_BANNER;
                bannerT = now;
            }
            break;
        case RUN:
            if (b == SHORT && !goPending) finish(now - startT, now, true);
            else enter(IDLE, now);
            break;
        default:   // any press during the countdown, or while armed, cancels
            enter(IDLE, now);
        }
    }

    void tick(uint32_t now) {
        switch (phase) {
        case WALK:
            if (now - phaseT >= walkMs()) enter(COUNT, phaseT + walkMs());
            break;
        case COUNT:
            if (now - phaseT >= cfg.countMs) {
                uint32_t span = cfg.holdMaxMs - cfg.holdMinMs;
                holdMs = cfg.holdMinMs + (span ? next() % (span + 1) : 0);
                enter(HOLD, phaseT + cfg.countMs);
            }
            break;
        case HOLD:
            if (now - phaseT >= holdMs) {
                enter(RUN, now);
                goPending = true;      // startT is set by goShown()
                startT = now;
            }
            break;
        case RUN:
            if (!goPending && now - startT >= cfg.maxRunMs) enter(IDLE, now);
            break;
        default:
            break;
        }
    }

    // The sketch calls this right after the panels show GO: that is when the clock starts.
    void goShown(uint32_t t) {
        if (goPending) { goPending = false; startT = t; }
    }

    // A beam crossing at time t (the first blocked reading).
    void crossing(uint32_t t) {
        if (phase == ARMED) {
            enter(RUN, t);
            startT = t;
        } else if (phase == RUN && !goPending) {
            int32_t ms = (int32_t)(t - startT);
            int32_t minMs = (int32_t)(mode == LAP ? cfg.minLapMs : cfg.minRunMs);
            if (ms >= minMs) finish((uint32_t)ms, t, false);
        }
    }

  private:
    uint32_t rnd = 1;
    uint32_t next() { rnd ^= rnd << 13; rnd ^= rnd >> 17; rnd ^= rnd << 5; return rnd; }

    void enter(Phase p, uint32_t t) {
        phase = p;
        phaseT = t;
        goPending = false;
    }
    void finish(uint32_t ms, uint32_t now, bool manual) {
        last.have = true;
        last.ms = ms;
        last.at = now;
        last.manual = manual;
        last.best = !manual && (bestMs == 0 || ms < bestMs);
        if (last.best) bestMs = ms;
        newResult = true;
        enter(IDLE, now);
    }
};

inline const char *modeName(Mode m, const GateCfg &c, char *buf) {
    switch (m) {
    case RACE: return "RACE";
    case LAP: return "LAP";
    default: snprintf(buf, 12, "SOLO %u", (unsigned)(m == SOLO_LONG ? c.soloLongS : c.soloShortS)); return buf;
    }
}

// "12.34" (hundredths) or "12.3" (tenths) below 100 s, "123.4" above. Times are cut, not rounded.
inline void formatTime(char *buf, uint32_t ms, bool tenths) {
    if (ms > 999999) ms = 999999;
    uint32_t s = ms / 1000;
    if (s >= 100 || tenths) snprintf(buf, 12, "%u.%u", (unsigned)s, (unsigned)(ms % 1000 / 100));
    else snprintf(buf, 12, "%u.%02u", (unsigned)s, (unsigned)(ms % 1000 / 10));
}

// ---------------------------------------------------------------- the picture
const int W = 32, H = 16;

// Seven-segment glyphs: bit 0..6 = segments a..g, bit 7 = a centre stem (for T and I).
inline uint8_t segGlyph(char c) {
    static const uint8_t digits[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};
    if (c >= '0' && c <= '9') return digits[c - '0'];
    switch (c) {
    case 'A': return 0x77; case 'C': return 0x39; case 'E': return 0x79; case 'G': return 0x3D;
    case 'H': return 0x76; case 'L': return 0x38; case 'O': return 0x3F; case 'P': return 0x73;
    case 'S': return 0x6D; case 'T': return 0x81; case 'U': return 0x3E; case 'I': return 0x80;
    case '-': return 0x40;
    default: return 0;
    }
}

// 3 x 5 glyphs: one octal digit per row, top row first, bit 2 = left column.
inline uint16_t smallGlyph(char c) {
    static const uint16_t digits[10] = {075557, 026227, 071747, 071717, 055711, 074717, 074757, 071122, 075757, 075717};
    static const uint16_t letters[26] = {
        025755, 065656, 034443, 065556, 074647, 074644, 034553, 055755, 072227, 011152, 055655, 044447, 057755,
        065555, 025552, 065644, 025563, 065655, 034216, 072222, 055557, 055552, 055775, 055255, 055222, 071247};
    if (c >= '0' && c <= '9') return digits[c - '0'];
    if (c >= 'a' && c <= 'z') c -= 32;
    if (c >= 'A' && c <= 'Z') return letters[c - 'A'];
    switch (c) {
    case '.': return 000002; case '-': return 000700; case ':': return 002020;
    case '%': return 051245; case '/': return 011244;
    default: return 0;
    }
}

struct Font {            // a seven-segment font: w x h, strokes t thick, gap between glyphs
    int w, h, t, gap;
};
const Font TIME_FONT{6, 16, 2, 1};    // 4 digits and a point fit 32 columns
const Font BIG_FONT{10, 16, 3, 2};    // countdown numbers and GO

class Screen {
  public:
    RGB px[H][W];
    void clear() { memset(px, 0, sizeof px); }
    void set(int x, int y, RGB c) {
        if (x >= 0 && x < W && y >= 0 && y < H) px[y][x] = c;
    }
    void rect(int x, int y, int w, int h, RGB c) {
        for (int j = y; j < y + h; j++)
            for (int i = x; i < x + w; i++) set(i, j, c);
    }
    int lit() const {
        int n = 0;
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++) n += !(px[y][x] == BLACK);
        return n;
    }

    // ---- seven-segment text
    static int charW(char c, const Font &f) { return c == '.' ? f.t : f.w; }
    static int textW(const char *s, const Font &f) {
        int w = 0;
        for (const char *p = s; *p; p++) w += charW(*p, f) + (p[1] ? f.gap : 0);
        return w;
    }
    void segChar(int x, int y, char c, const Font &f, RGB col) {
        if (c == '.') { rect(x, y + f.h - f.t, f.t, f.t, col); return; }
        uint8_t m = segGlyph(c);
        int mid = (f.h - f.t) / 2;
        if (m & 0x01) rect(x, y, f.w, f.t, col);                            // a
        if (m & 0x02) rect(x + f.w - f.t, y, f.t, mid + f.t, col);          // b
        if (m & 0x04) rect(x + f.w - f.t, y + mid, f.t, f.h - mid, col);    // c
        if (m & 0x08) rect(x, y + f.h - f.t, f.w, f.t, col);                // d
        if (m & 0x10) rect(x, y + mid, f.t, f.h - mid, col);                // e
        if (m & 0x20) rect(x, y, f.t, mid + f.t, col);                      // f
        if (m & 0x40) rect(x, y + mid, f.w, f.t, col);                      // g
        if (m & 0x80) rect(x + (f.w - f.t) / 2, y, f.t, f.h, col);          // centre stem
    }
    void segText(const char *s, const Font &f, RGB col, int x = -1) {
        if (x < 0) x = (W - textW(s, f)) / 2;
        for (const char *p = s; *p; p++) {
            segChar(x, 0, *p, f, col);
            x += charW(*p, f) + f.gap;
        }
    }
    // A time, with its decimal point on columns 15-16, where the two panels meet: like a
    // scoreboard, the point stays put, and no digit is split by the seam. Three-digit
    // seconds don't fit that way and are centred instead.
    void timeText(const char *s, RGB col) {
        const char *dot = strchr(s, '.');
        int whole = dot ? (int)(dot - s) : 0;
        if (!dot || whole > 2) { segText(s, TIME_FONT, col); return; }
        int x = W / 2 - 1 - TIME_FONT.gap - whole * (TIME_FONT.w + TIME_FONT.gap) + TIME_FONT.gap;
        segText(s, TIME_FONT, col, x);
    }

    // ---- small text, 3 x 5 with 1 column between letters: 8 letters fit a line
    static int smallW(const char *s) { int n = (int)strlen(s); return n ? n * 4 - 1 : 0; }
    void smallText(const char *s, int y, RGB col, int x = -1) {
        if (x < 0) x = (W - smallW(s)) / 2;
        for (const char *p = s; *p; p++, x += 4) {
            uint16_t g = smallGlyph(*p);
            for (int r = 0; r < 5; r++)
                for (int c = 0; c < 3; c++)
                    if ((g >> ((4 - r) * 3 + (2 - c))) & 1) set(x + c, y + r, col);
        }
    }
    void twoLines(const char *a, RGB ca, const char *b, RGB cb) {
        smallText(a, 2, ca);
        smallText(b, 9, cb);
    }
};

// ---------------------------------------------------------------- what the panels show
inline RGB scaled(RGB c, float k) {
    return RGB{(uint8_t)(c.r * k), (uint8_t)(c.g * k), (uint8_t)(c.b * k)};
}

// heldMs: how long the button has been held (0 when it's up), to preview what letting go will do.
inline void render(Screen &s, const Gate &g, const Lane &lane, uint32_t now, uint32_t heldMs,
                   uint32_t longMs = 1000, uint32_t vlongMs = 3000) {
    char buf[16], name[12];
    s.clear();
    switch (g.phase) {
    case IDLE: {
        if (heldMs >= vlongMs || (heldMs < longMs && g.bannerOn(now) && g.banner == BRIGHT_BANNER)) {
            uint8_t lvl = heldMs >= vlongMs ? (g.bright + 1) % BRIGHT_LEVELS : g.bright;
            snprintf(buf, sizeof buf, "%u%%", (unsigned)BRIGHT_PCT[lvl]);
            s.twoLines("BRIGHT", AMBER, buf, AMBER);
        } else if (heldMs >= longMs) {
            s.twoLines(modeName((Mode)((g.mode + 1) % MODES), g.cfg, name), CYAN, "LET GO", WHITE);
        } else if (g.bannerOn(now)) {
            s.twoLines("MODE", WHITE, modeName(g.mode, g.cfg, name), CYAN);
        } else if (g.last.have) {
            formatTime(buf, g.last.ms, false);
            RGB c = g.last.manual ? ORANGE : g.last.best ? YELLOW : GREEN;   // gold for the session best
            bool flash = now - g.last.at < 1200 && (now - g.last.at) / 200 % 2;
            if (!flash) s.timeText(buf, c);
        } else {
            const char *state = !lane.alive(now) ? "NO LIDAR" : lane.laneBad() ? "WINDOW" : lane.blocked() ? "BLOCKED" : "READY";
            RGB c = !lane.alive(now) || lane.laneBad() ? ORANGE : lane.blocked() ? RED : GREEN;
            s.twoLines(modeName(g.mode, g.cfg, name), CYAN, state, c);
        }
        // status dot, top right: green = beam clear, red = something in the beam, orange blink = no sensor
        RGB dot = !lane.alive(now) ? ((now / 300) % 2 ? ORANGE : BLACK) : lane.blocked() ? RED : GREEN;
        s.set(W - 1, 0, dot);
        break;
    }
    case WALK: {
        uint32_t left = g.walkMs() + g.cfg.countMs - (now - g.phaseT);
        snprintf(buf, sizeof buf, "%u", (unsigned)((left + 999) / 1000));
        s.segText(buf, BIG_FONT, CYAN);
        break;
    }
    case COUNT: {
        uint32_t k = (now - g.phaseT) / 1000;
        if (k > 2) k = 2;
        const RGB cols[3] = {RED, ORANGE, YELLOW};
        buf[0] = (char)('3' - k);
        buf[1] = 0;
        s.segText(buf, BIG_FONT, cols[k]);
        break;
    }
    case HOLD:
        s.segText("SET", TIME_FONT, AMBER);
        break;
    case ARMED:
        s.twoLines("LAP", CYAN, (now / 500) % 2 ? "ARMED" : "", GREEN);
        break;
    case RUN:
        if (g.goPending || (g.mode != LAP && now - g.startT < g.cfg.goShowMs)) {
            s.segText("GO", BIG_FONT, GREEN);
        } else {
            formatTime(buf, g.elapsed(now), true);
            s.timeText(buf, GREEN);
        }
        break;
    }
}

// ---------------------------------------------------------------- panels and power
// The two 16 x 16 panels sit side by side, both the same way round, which puts the first panel's
// OUT next to the second panel's IN. layout (0-15), as picked on the board at setup:
//   bit 0: data runs along columns (else rows)   bit 1: mirror left-right
//   bit 2: mirror top-bottom                     bit 3: the first panel in the chain is the right one
const int PANEL = 16, NPANEL = 2, NLED = PANEL * PANEL * NPANEL, LAYOUTS = 16;

inline int pixelIndex(int x, int y, uint8_t layout, int first = 0) {
    int p = x / PANEL, lx = x % PANEL, ly = y;
    if (layout & 8) p = NPANEL - 1 - p;
    if (layout & 2) lx = PANEL - 1 - lx;
    if (layout & 4) ly = PANEL - 1 - ly;
    int i;
    if (layout & 1) i = lx * PANEL + ((lx & 1) ? PANEL - 1 - ly : ly);
    else i = ly * PANEL + ((ly & 1) ? PANEL - 1 - lx : lx);
    return first + p * PANEL * PANEL + i;
}

// Current for one frame (mA): each colour channel draws up to maPerCh, each LED idleMa even when dark.
inline float frameMilliamps(const Screen &s, float k, float maPerCh, float idleMa) {
    float sum = 0;
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) sum += s.px[y][x].r + s.px[y][x].g + s.px[y][x].b;
    return NLED * idleMa + sum * k * maPerCh / 255.0f;
}

// Brightness for this frame: the chosen level, lowered if needed so the panels stay under capMa.
inline float frameScale(const Screen &s, float level, float capMa, float maPerCh, float idleMa) {
    float idle = NLED * idleMa;
    float ma = frameMilliamps(s, level, maPerCh, idleMa);
    if (ma <= capMa || ma <= idle) return level;
    return level * (capMa - idle) / (ma - idle);
}

// Fill out[] (3 bytes per LED, R G B, `first` spare LEDs at the start) from the picture.
inline void toStrip(const Screen &s, uint8_t layout, float k, uint8_t *out, int first = 0) {
    memset(out, 0, (size_t)(NLED + first) * 3);
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            RGB c = scaled(s.px[y][x], k);
            int i = pixelIndex(x, y, layout, first) * 3;
            out[i] = c.r; out[i + 1] = c.g; out[i + 2] = c.b;
        }
}

}  // namespace fg
