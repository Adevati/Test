// LightStick.ino - firmware for the Light Stick (Seeed XIAO ESP32-C3).
//
// Every stick runs this same sketch. The first stick switched on becomes the
// hub: it makes the "LightSticks" Wi-Fi network with the phone page and runs
// the drills. The others find it by ESP-NOW and take orders from it.
//
// Needs (Arduino IDE): board package "esp32" by Espressif (3.x), board
// "XIAO_ESP32C3", and the library "Adafruit NeoPixel". Everything else comes
// with the board package. The logic lives in stick_core.h, which is unit-tested
// on a PC (../test).
#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <esp_sleep.h>
#include <Adafruit_NeoPixel.h>

#include "config.h"
#include "stick_core.h"
#include "web_page.h"

using namespace ls;

// ===================================================================== state
static const int NLED = LEDS_PER_STRIP;
Adafruit_NeoPixel strip1(NLED, PIN_STRIP_1, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel strip2(NLED, PIN_STRIP_2, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel strip3(NLED, PIN_STRIP_3, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel *strips[3] = {&strip1, &strip2, &strip3};
uint8_t frame[3 * NLED * 3];          // what all three strips show

Motion motion;
Ground ground;
Rig rig;
Tuner tuner;
BiasCal biasCal;
bool biasDone = false;
bool imuOk = false;
bool calibrated = false;
Preferences prefs;

uint16_t myId = 0;
bool isHub = false;
uint16_t hubId = 0;
uint32_t lastBeacon = 0;
bool drillRunning = false;            // from the hub's beacon

// the stick's own lighting, as ordered by the hub
struct Lighting {
    bool on = false;
    bool pending = false;             // waiting for the first frame to show
    uint16_t seq = 0, lastSeq = 0xFFFF;
    uint8_t r = 0, g = 0, b = 0;
    uint32_t litAt = 0;
    uint16_t timeoutMs = 3000;
} lightCmd;

enum Look : uint8_t { L_IDLE, L_TARGET, L_HIT, L_MISS, L_COUNTDOWN, L_DONE, L_FIND, L_CAL_OK, L_CAL_BAD };
Look look = L_IDLE;
uint32_t lookAt = 0;
bool fellUnlit = false;

// battery
float battV = 0;
bool battGauge = false, lowBatt = false;
uint32_t lowSince = 0, cutSince = 0;

// ===================================================================== radio
static const uint8_t BCAST[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
struct InMsg {
    Msg m;
    uint32_t t;
};
static const int INQ = 24;
InMsg inq[INQ];
volatile uint8_t inHead = 0, inTail = 0;
Dedupe dedupe;
uint16_t mySeq = 0;

struct OutMsg {
    Msg m;
    uint8_t left = 0;
    uint32_t next = 0;
};
static const int OUTQ = 12;
OutMsg outq[OUTQ];

static void queueIn(const uint8_t *data, int n) {
    if (n != (int)sizeof(Msg) || data[0] != MAGIC) return;
    uint8_t h = inHead, nh = (h + 1) % INQ;
    if (nh == inTail) return;           // full: drop
    memcpy(&inq[h].m, data, sizeof(Msg));
    inq[h].t = millis();
    inHead = nh;
}
#if ESP_IDF_VERSION_MAJOR >= 5
static void onRecv(const esp_now_recv_info_t *info, const uint8_t *data, int n) { queueIn(data, n); }
#else
static void onRecv(const uint8_t *mac, const uint8_t *data, int n) { queueIn(data, n); }
#endif

// Send a message, repeated (broadcast frames aren't acknowledged).
void radioSend(Msg &m, uint8_t repeats) {
    m.magic = MAGIC;
    m.from = myId;
    m.seq = ++mySeq;
    esp_now_send(BCAST, (const uint8_t *)&m, sizeof(Msg));
    if (repeats <= 1) return;
    for (int i = 0; i < OUTQ; i++)
        if (!outq[i].left) {
            outq[i].m = m;
            outq[i].left = repeats - 1;
            outq[i].next = millis() + 8;
            return;
        }
}

void radioLoop(uint32_t now) {
    for (int i = 0; i < OUTQ; i++)
        if (outq[i].left && (int32_t)(now - outq[i].next) >= 0) {
            esp_now_send(BCAST, (const uint8_t *)&outq[i].m, sizeof(Msg));
            outq[i].left--;
            outq[i].next = now + 12;
        }
}

void radioInit() {
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    esp_wifi_set_ps(WIFI_PS_NONE);
    esp_wifi_set_promiscuous(true);
    esp_wifi_set_channel(WIFI_CHANNEL, WIFI_SECOND_CHAN_NONE);
    esp_wifi_set_promiscuous(false);
    uint8_t mac[6];
    WiFi.macAddress(mac);
    myId = ((uint16_t)mac[4] << 8) | mac[5];
    if (myId == 0 || myId == TO_ALL) myId = 1;
    esp_now_init();
    esp_now_register_recv_cb(onRecv);
    esp_now_peer_info_t peer;
    memset(&peer, 0, sizeof(peer));
    memcpy(peer.peer_addr, BCAST, 6);
    peer.channel = 0;
    peer.ifidx = WIFI_IF_STA;
    peer.encrypt = false;
    esp_now_add_peer(&peer);
}

// ===================================================================== MPU-6050
static const uint8_t MPU = 0x68;
bool mpuWrite(uint8_t reg, uint8_t v) {
    Wire.beginTransmission(MPU);
    Wire.write(reg);
    Wire.write(v);
    return Wire.endTransmission() == 0;
}
bool mpuRead(uint8_t reg, uint8_t *buf, int n) {
    Wire.beginTransmission(MPU);
    Wire.write(reg);
    if (Wire.endTransmission(false) != 0) return false;
    if (Wire.requestFrom((int)MPU, n) != n) return false;
    for (int i = 0; i < n; i++) buf[i] = Wire.read();
    return true;
}
void mpuFifoReset() {
    mpuWrite(0x6A, 0x04);   // reset the FIFO
    mpuWrite(0x6A, 0x40);   // and enable it
}
bool mpuInit() {
    Wire.begin(PIN_SDA, PIN_SCL);
    Wire.setClock(400000);
    if (!mpuWrite(0x6B, 0x80)) return false;   // reset
    delay(100);
    mpuWrite(0x6B, 0x01);   // wake, clock from the X gyro
    delay(10);
    mpuWrite(0x19, 4);      // 1 kHz / (1 + 4) = 200 samples a second
    mpuWrite(0x1A, 3);      // low-pass filter: 44 Hz accel, 42 Hz gyro
    mpuWrite(0x1B, 0x10);   // gyro +-1000 deg/s
    mpuWrite(0x1C, 0x08);   // accel +-4 g
    mpuWrite(0x23, 0x78);   // FIFO gets accel + gyro: 12 bytes a sample
    mpuFifoReset();
    uint8_t who = 0;
    return mpuRead(0x75, &who, 1);   // clones answer with other IDs, so only check it answers
}

void onSample(const Sample &s);

// Read every sample waiting in the FIFO. Times count back 5 ms a sample from now.
void imuLoop() {
    uint8_t c[2];
    if (!mpuRead(0x72, c, 2)) return;
    int count = (c[0] << 8) | c[1];
    if (count >= 1000) { mpuFifoReset(); return; }   // overflowed: start again
    int n = count / 12;
    if (!n) return;
    static uint32_t lastT = 0;
    uint32_t now = millis();
    uint8_t buf[120];
    int i = 0;
    while (i < n) {
        int k = n - i > 10 ? 10 : n - i;
        if (!mpuRead(0x74, buf, k * 12)) return;
        for (int j = 0; j < k; j++, i++) {
            const uint8_t *p = buf + j * 12;
            int16_t v[6];
            for (int a = 0; a < 6; a++) v[a] = (int16_t)((p[2 * a] << 8) | p[2 * a + 1]);
            Sample s;
            s.acc = v3(v[0] / 8192.0f, v[1] / 8192.0f, v[2] / 8192.0f);
            s.gyro = v3(v[3] / 32.8f, v[4] / 32.8f, v[5] / 32.8f);
            s.t = now - (uint32_t)(n - 1 - i) * 5;
            if ((int32_t)(s.t - lastT) <= 0) s.t = lastT + 1;
            lastT = s.t;
            onSample(s);
        }
    }
}

// ===================================================================== calibration (NVS)
void loadCal() {
    prefs.begin("stick", true);
    calibrated = prefs.getBool("cal", false);
    if (calibrated) {
        float u[3], b[3];
        prefs.getBytes("up", u, sizeof(u));
        prefs.getBytes("bias", b, sizeof(b));
        motion.up = unit(v3(u[0], u[1], u[2]));
        motion.bias = v3(b[0], b[1], b[2]);
    }
    prefs.end();
    // until it's calibrated, the level check is forgiving
    ground.levelDeg = calibrated ? 4 : 10;
}

bool saveLevel() {
    if (!motion.still || motion.tilt > 20 || motion.hanging()) return false;
    motion.up = unit(motion.grav);
    float u[3] = {motion.up.x, motion.up.y, motion.up.z};
    float b[3] = {motion.bias.x, motion.bias.y, motion.bias.z};
    prefs.begin("stick", false);
    prefs.putBytes("up", u, sizeof(u));
    prefs.putBytes("bias", b, sizeof(b));
    prefs.putBool("cal", true);
    prefs.end();
    calibrated = true;
    ground.levelDeg = 4;
    return true;
}

// ===================================================================== the stick
void sendResult(bool hit, uint32_t ms);
void hubResult(uint16_t from, uint16_t seq, bool hit, uint16_t ms);

void unlight() {
    lightCmd.on = false;
    lightCmd.pending = false;
    ground.unlight();
    rig.unlight();
}

void onSample(const Sample &s) {
    if (!biasDone) {
        biasCal.add(s);
        if (biasCal.n >= 100) {          // 0.5 s
            if (biasCal.ok()) motion.bias = biasCal.result();
            biasDone = true;
        }
    }
    motion.update(s);
    Event e;
    if (motion.hanging()) {
        e = rig.update(motion);
        tuner.update(s.t, rig.jump);
        float mag;
        if (rig.takeAnnounce(mag)) {
            Msg m;
            memset(&m, 0, sizeof(m));
            m.type = M_JUMP;
            m.to = TO_ALL;
            m.u.jump.mag = (uint16_t)mag;
            radioSend(m, 1);
        }
    } else {
        e = ground.update(motion);
    }
    if (e.kind == Ev::Hit && lightCmd.on) {
        unlight();
        look = L_HIT;
        lookAt = millis();
        sendResult(true, e.reactionMs);
    } else if (e.kind == Ev::FellUnlit) {
        fellUnlit = true;
    }
    if (fellUnlit && ground.ready(motion)) fellUnlit = false;
}

void sendResult(bool hit, uint32_t ms) {
    if (ms > 60000) ms = 60000;
    if (isHub) { hubResult(myId, lightCmd.seq, hit, (uint16_t)ms); return; }
    Msg m;
    memset(&m, 0, sizeof(m));
    m.type = M_RESULT;
    m.to = hubId;
    m.u.result.litSeq = lightCmd.seq;
    m.u.result.hit = hit;
    m.u.result.ms = (uint16_t)ms;
    radioSend(m, 3);
}

void handleCmd(const Msg &m) {
    uint32_t now = millis();
    switch (m.u.cmd.cmd) {
    case C_LIGHT:
        if (m.u.cmd.litSeq == lightCmd.lastSeq) break;   // a repeat
        lightCmd.lastSeq = lightCmd.seq = m.u.cmd.litSeq;
        lightCmd.r = m.u.cmd.r;
        lightCmd.g = m.u.cmd.g;
        lightCmd.b = m.u.cmd.b;
        lightCmd.timeoutMs = m.u.cmd.timeoutMs;
        lightCmd.on = true;
        lightCmd.pending = true;         // the clock starts when the LEDs are on
        look = L_TARGET;
        lookAt = now;
        break;
    case C_OFF:   // litSeq 0 means whatever is lit
        if (m.u.cmd.litSeq == 0 || m.u.cmd.litSeq == lightCmd.seq) { unlight(); look = L_IDLE; }
        break;
    case C_COUNTDOWN:
        unlight();
        lightCmd.lastSeq = 0xFFFF;       // a new round: the hub may have restarted its numbering
        look = L_COUNTDOWN;
        lookAt = now;
        break;
    case C_DONE: unlight(); look = L_DONE; lookAt = now; break;
    case C_FIND: look = L_FIND; lookAt = now; break;
    case C_CAL_LEVEL: look = saveLevel() ? L_CAL_OK : L_CAL_BAD; lookAt = now; break;
    case C_TUNE_QUIET: tuner.startQuiet(now); break;
    case C_TUNE_SLAPS: tuner.startSlaps(); break;
    case C_TUNE_STOP: tuner.stop(); break;
    }
}

void fillStatus(Msg &m) {
    memset(&m, 0, sizeof(m));
    m.type = M_STATUS;
    m.to = hubId;
    bool hang = motion.hanging();
    m.u.status.mode = hang ? MODE_HANG : ((ground.down || motion.tilt > ground.fallDeg) ? MODE_DOWN : MODE_STAND);
    uint8_t f = 0;
    bool ready = hang ? rig.ready(motion) : ground.ready(motion);
    if (ready && !lowBatt && imuOk && !lightCmd.on) f |= F_READY;
    if (ground.level(motion)) f |= F_LEVEL;
    if (lowBatt) f |= F_LOWBATT;
    if (fellUnlit || ground.down) f |= F_FELL;
    if (calibrated) f |= F_CAL;
    if (tuner.mode != Tuner::Off) f |= F_TUNING;
    m.u.status.flags = f;
    m.u.status.tilt10 = (int16_t)(motion.tilt * 10);
    m.u.status.battMv = battGauge ? (uint16_t)(battV * 1000) : 0;
    m.u.status.peak2s = (uint16_t)rig.peak2s;
    m.u.status.bg = (uint16_t)rig.bg;
    m.u.status.quietMax = (uint16_t)tuner.quietMax;
    m.u.status.slapMin = (uint16_t)tuner.slapMin;
    m.u.status.slaps = tuner.slaps;
}

void hubStatus(const Msg &m, uint32_t now);

void stickLoop(uint32_t now) {
    // lit: miss when the time runs out
    if (lightCmd.on && !lightCmd.pending && (int32_t)(now - lightCmd.litAt) >= (int32_t)lightCmd.timeoutMs) {
        unlight();
        look = L_MISS;
        lookAt = now;
        sendResult(false, 0);
    }
    // status to the hub, 4 times a second
    static uint32_t lastStatus = 0;
    if (now - lastStatus >= 250) {
        lastStatus = now;
        Msg m;
        fillStatus(m);
        m.from = myId;
        if (isHub) hubStatus(m, now);
        else radioSend(m, 1);
    }
    // battery, twice a second
    static uint32_t lastBatt = 0;
    if (now - lastBatt >= 500) {
        lastBatt = now;
        float v = analogReadMilliVolts(PIN_BATT) * 2 / 1000.0f;
        battV = battV < 0.5f ? v : battV + (v - battV) * 0.2f;
        battGauge = battV > BATT_NONE_V;
        if (battGauge && battV < BATT_LOW_V) { if (!lowSince) lowSince = now; }
        else lowSince = 0;
        if (lowSince && now - lowSince > 5000) lowBatt = true;
        if (lowBatt && battV > BATT_LOW_V + 0.15f) lowBatt = false;
        if (battGauge && battV < BATT_CUTOFF_V) { if (!cutSince) cutSince = now; }
        else cutSince = 0;
        if (cutSince && now - cutSince > 10000) {
            // nearly flat: LEDs dark, radio off, sleep until switched off and on
            memset(frame, 0, sizeof(frame));
            for (int s = 0; s < 3; s++) { strips[s]->clear(); strips[s]->show(); }
            esp_now_deinit();
            WiFi.mode(WIFI_OFF);
            esp_deep_sleep_start();
        }
    }
    // hub lost: start again and find (or become) a new one
    if (!isHub && now - lastBeacon > 6000) ESP.restart();
}

// ===================================================================== LEDs
const uint8_t CYAN[3] = {47, 217, 255}, GREEN[3] = {70, 242, 140}, RED[3] = {255, 40, 60};
const uint8_t ORANGE[3] = {255, 138, 31}, AMBER[3] = {255, 120, 0}, WHITE[3] = {232, 244, 255};
const uint8_t MAGENTA[3] = {255, 0, 200};

void setLed(int i, const uint8_t *c, float k) {
    k = clampf(k, 0, 1);
    for (int s = 0; s < 3; s++) {
        uint8_t *p = frame + (s * NLED + i) * 3;
        p[0] = (uint8_t)(c[0] * k);
        p[1] = (uint8_t)(c[1] * k);
        p[2] = (uint8_t)(c[2] * k);
    }
}
void fill(const uint8_t *c, float k) { for (int i = 0; i < NLED; i++) setLed(i, c, k); }
float pulse(uint32_t t, uint32_t period) { return 0.5f - 0.5f * cosf(6.2832f * (t % period) / period); }

void render(uint32_t now) {
    memset(frame, 0, sizeof(frame));
    uint32_t t = now - lookAt;
    const int tube = NLED - CROWN_LEDS;
    // looks that time out go back to idle
    if ((look == L_HIT && t > 450) || (look == L_MISS && t > 700) || (look == L_COUNTDOWN && t > 3000) ||
        (look == L_DONE && t > 2400) || (look == L_FIND && t > 3000) || ((look == L_CAL_OK || look == L_CAL_BAD) && t > 1200))
        look = lightCmd.on ? L_TARGET : L_IDLE;

    if (!imuOk) { if ((now / 300) % 2) fill(MAGENTA, 0.15f); return; }       // sensor not found
    if (lowBatt) { if (now % 4000 < 150) setLed(0, RED, 0.3f); return; }       // nearly flat
    switch (look) {
    case L_TARGET: {
        uint8_t c[3] = {lightCmd.r, lightCmd.g, lightCmd.b};
        // the tube drains from the top as the time runs out; the crown stays lit
        float left = 1.0f;
        if (!lightCmd.pending) left = 1.0f - (float)(int32_t)(now - lightCmd.litAt) / lightCmd.timeoutMs;
        int n = (int)ceilf(tube * clampf(left, 0, 1));
        for (int i = 0; i < n; i++) setLed(i, c, 1);
        for (int i = tube; i < NLED; i++) setLed(i, c, 1);
        break;
    }
    case L_HIT: fill(GREEN, 1); break;
    case L_MISS: if ((t / 140) % 2 == 0) fill(RED, 1); break;
    case L_COUNTDOWN: fill(ORANGE, t % 1000 < 500 ? 1.0f - (t % 1000) / 500.0f : 0); break;
    case L_DONE: fill(GREEN, pulse(t, 800)); break;
    case L_FIND: if ((t / 200) % 2 == 0) fill(WHITE, 0.8f); break;
    case L_CAL_OK: if ((t / 250) % 2 == 0) fill(GREEN, 0.6f); break;
    case L_CAL_BAD: if ((t / 250) % 2 == 0) fill(RED, 0.6f); break;
    default:
        if (fellUnlit || (ground.down && !motion.hanging())) {
            if (!drillRunning && motion.stillFor() > 30000) {
                if (now % 4000 < 200) setLed(NLED - 1, AMBER, 0.1f);    // lying down, e.g. charging: just a blip
            } else if ((now / 400) % 2) fill(AMBER, 0.35f);             // stand me up
        } else if (!motion.hanging() && !motion.still) {
            // moving or being set out: no warning yet
            for (int i = tube; i < NLED; i++) setLed(i, CYAN, 0.08f);
        } else if (!motion.hanging() && !ground.level(motion)) {
            if ((now / 700) % 2) for (int i = 0; i < NLED; i++) setLed(i, AMBER, 0.2f);  // leaning
        } else if (drillRunning) {
            for (int i = tube; i < NLED; i++) setLed(i, CYAN, 0.06f);    // waiting its turn
        } else {
            // idle: the crown breathes slowly. Only 9 LEDs: about 15 mA, against 150 mA for the whole stick
            for (int i = tube; i < NLED; i++) setLed(i, CYAN, 0.03f + 0.09f * pulse(now, 3000));
        }
    }
}

void ledLoop(uint32_t now) {
    static uint32_t last = 0;
    if (!lightCmd.pending && now - last < 20) return;      // 50 frames a second
    last = now;
    render(now);
    float k = powerScale(frame, 3 * NLED, LED_MAX_MA, LED_MA_PER_CH, LED_IDLE_MA);
    for (int s = 0; s < 3; s++) {
        for (int i = 0; i < NLED; i++) {
            const uint8_t *p = frame + (s * NLED + i) * 3;
            strips[s]->setPixelColor(i, (uint8_t)(p[0] * k), (uint8_t)(p[1] * k), (uint8_t)(p[2] * k));
        }
        strips[s]->show();
    }
    if (lightCmd.pending) {
        // the target is on now: start the clock and arm the detector for this pose
        lightCmd.pending = false;
        lightCmd.litAt = millis();
        if (motion.hanging()) rig.light(lightCmd.litAt);
        else ground.light(lightCmd.litAt);
    }
}

// ===================================================================== hub
WebServer server(80);
static const int MAXST = 8;
struct StickInfo {
    StickView v;
    uint8_t flags = 0;
    int16_t tilt10 = 0;
    uint16_t battMv = 0, peak = 0, bg = 0, quietMax = 0, slapMin = 0;
    uint8_t slaps = 0;
    uint32_t seen = 0;
};
StickInfo sticks[MAXST];
int nSticks = 0;
Drill drill;
uint8_t hubAge = DEFAULT_AGE, hubHits = DEFAULT_HITS;
uint16_t hubTuned = 0;                // rig threshold from tuning; 0 = use the age profile

uint16_t hubThr() { return hubTuned ? hubTuned : PROFILES[hubAge].rigDps; }

int stickIndex(uint16_t id, bool add) {
    for (int i = 0; i < nSticks; i++) if (sticks[i].v.id == id) return i;
    if (!add || nSticks >= MAXST || drill.st != Drill::Idle) return -1;
    // keep the list sorted by id, so the numbering stays the same each session
    int k = nSticks;
    while (k > 0 && sticks[k - 1].v.id > id) { sticks[k] = sticks[k - 1]; k--; }
    sticks[k] = StickInfo();
    sticks[k].v.id = id;
    nSticks++;
    return k;
}

void hubStatus(const Msg &m, uint32_t now) {
    int i = stickIndex(m.from, true);
    if (i < 0) return;
    StickInfo &s = sticks[i];
    s.seen = now;
    s.v.online = true;
    s.v.mode = m.u.status.mode;
    s.flags = m.u.status.flags;
    s.v.ready = (s.flags & F_READY) && !(s.flags & F_LOWBATT);
    s.tilt10 = m.u.status.tilt10;
    s.battMv = m.u.status.battMv;
    s.peak = m.u.status.peak2s;
    s.bg = m.u.status.bg;
    s.quietMax = m.u.status.quietMax;
    s.slapMin = m.u.status.slapMin;
    s.slaps = m.u.status.slaps;
}

void sendCmd(uint16_t to, uint8_t cmd, const uint8_t *rgb, uint16_t timeoutMs, uint16_t litSeq) {
    Msg m;
    memset(&m, 0, sizeof(m));
    m.type = M_CMD;
    m.to = to;
    m.u.cmd.cmd = cmd;
    if (rgb) { m.u.cmd.r = rgb[0]; m.u.cmd.g = rgb[1]; m.u.cmd.b = rgb[2]; }
    m.u.cmd.timeoutMs = timeoutMs;
    m.u.cmd.litSeq = litSeq;
    if (to == myId || to == TO_ALL) handleCmd(m);
    if (to != myId) radioSend(m, 3);
}

void doOut(const Drill::Out &o) {
    switch (o.kind) {
    case Drill::Out::Countdown: sendCmd(TO_ALL, C_COUNTDOWN, nullptr, 0, 0); break;
    case Drill::Out::Light: sendCmd(sticks[o.stick].v.id, C_LIGHT, CYAN, drill.prof.timeoutMs, o.litSeq); break;
    case Drill::Out::Off: if (o.stick >= 0) sendCmd(sticks[o.stick].v.id, C_OFF, nullptr, 0, o.litSeq); break;
    case Drill::Out::Finish: sendCmd(TO_ALL, C_DONE, nullptr, 0, 0); break;
    default: break;
    }
}

void hubResult(uint16_t from, uint16_t seq, bool hit, uint16_t ms) {
    int i = stickIndex(from, false);
    if (i < 0) return;
    doOut(drill.result(i, seq, hit, ms, millis()));
}

void hubLoop(uint32_t now) {
    static uint32_t lastB = 0;
    if (now - lastB >= 300) {
        lastB = now;
        Msg m;
        memset(&m, 0, sizeof(m));
        m.type = M_BEACON;
        m.to = TO_ALL;
        m.u.beacon.drill = drill.st != Drill::Idle && drill.st != Drill::Done;
        m.u.beacon.age = hubAge;
        m.u.beacon.thrDps = hubThr();
        radioSend(m, 1);
        drillRunning = m.u.beacon.drill;
        rig.jumpDps = hubThr();
        lastBeacon = now;
    }
    for (int i = 0; i < nSticks; i++)
        if (now - sticks[i].seen > 2000) { sticks[i].v.online = false; sticks[i].v.ready = false; }
    StickView views[MAXST];
    for (int i = 0; i < nSticks; i++) views[i] = sticks[i].v;
    doOut(drill.tick(now, views, nSticks));
    server.handleClient();
}

// ---------------------------------------------------------------- phone page
void sendState() {
    static char buf[2600];
    int n = 0;
    const int L = sizeof(buf);
    n += snprintf(buf + n, L - n, "{\"st\":%d,\"done\":%d,\"want\":%d,\"hits\":%d,\"misses\":%d,\"avg\":%d,\"best\":%d,\"wait\":%d,\"age\":%d,\"nh\":%d,\"thr\":%d,\"tuned\":%d,\"t\":[",
                  drill.st, drill.done, drill.hitsWanted, drill.hits, drill.misses, drill.average(), drill.best(),
                  drill.waitingForStick ? 1 : 0, hubAge, hubHits, hubThr(), hubTuned);
    int shown = drill.done < Drill::MAXHITS ? drill.done : Drill::MAXHITS;
    for (int i = 0; i < shown && n < L - 40; i++)
        n += snprintf(buf + n, L - n, "%s[%d,%d]", i ? "," : "", drill.times[i], drill.who[i]);
    n += snprintf(buf + n, L - n, "],\"s\":[");
    for (int i = 0; i < nSticks && n < L - 200; i++) {
        const StickInfo &s = sticks[i];
        n += snprintf(buf + n, L - n,
                      "%s{\"id\":%u,\"hub\":%d,\"on\":%d,\"mode\":%d,\"fl\":%d,\"tilt\":%d,\"mv\":%u,\"pk\":%u,\"bg\":%u,\"qm\":%u,\"sm\":%u,\"sl\":%u}",
                      i ? "," : "", s.v.id, s.v.id == myId, s.v.online, s.v.mode, s.flags, s.tilt10, s.battMv,
                      s.peak, s.bg, s.quietMax, s.slapMin, s.slaps);
    }
    n += snprintf(buf + n, L - n, "]}");
    server.send(200, "application/json", buf);
}

void saveHub() {
    prefs.begin("hub", false);
    prefs.putUChar("age", hubAge);
    prefs.putUChar("hits", hubHits);
    prefs.putUShort("tuned", hubTuned);
    prefs.end();
}

void webInit() {
    prefs.begin("hub", true);
    hubAge = prefs.getUChar("age", DEFAULT_AGE) % 3;
    hubHits = prefs.getUChar("hits", DEFAULT_HITS);
    hubTuned = prefs.getUShort("tuned", 0);
    prefs.end();

    server.on("/", HTTP_GET, []() { server.send(200, "text/html", PAGE); });
    server.on("/s", HTTP_GET, sendState);
    server.on("/start", HTTP_POST, []() {
        if (server.hasArg("age")) hubAge = server.arg("age").toInt() % 3;
        if (server.hasArg("hits")) hubHits = constrain(server.arg("hits").toInt(), 1, Drill::MAXHITS);
        saveHub();
        doOut(drill.start(millis(), hubHits, PROFILES[hubAge]));
        server.send(200, "text/plain", "ok");
    });
    server.on("/stop", HTTP_POST, []() {
        doOut(drill.stop());
        sendCmd(TO_ALL, C_OFF, nullptr, 0, 0);
        server.send(200, "text/plain", "ok");
    });
    server.on("/cal", HTTP_POST, []() {
        sendCmd(TO_ALL, C_CAL_LEVEL, nullptr, 0, 0);
        server.send(200, "text/plain", "ok");
    });
    server.on("/find", HTTP_POST, []() {
        uint16_t id = (uint16_t)server.arg("id").toInt();
        sendCmd(id, C_FIND, nullptr, 0, 0);
        server.send(200, "text/plain", "ok");
    });
    server.on("/tune", HTTP_POST, []() {
        String a = server.arg("a");
        if (a == "quiet") sendCmd(TO_ALL, C_TUNE_QUIET, nullptr, 0, 0);
        else if (a == "slaps") sendCmd(TO_ALL, C_TUNE_SLAPS, nullptr, 0, 0);
        else if (a == "stop") sendCmd(TO_ALL, C_TUNE_STOP, nullptr, 0, 0);
        else if (a == "clear") { hubTuned = 0; saveHub(); }
        else if (a == "set") { hubTuned = (uint16_t)constrain(server.arg("v").toInt(), 0, 600); saveHub(); }
        server.send(200, "text/plain", "ok");
    });
    server.onNotFound([]() { server.send(404, "text/plain", "not found"); });
    server.begin();
}

void becomeHub() {
    isHub = true;
    hubId = myId;
    WiFi.mode(WIFI_AP_STA);
    WiFi.softAP(WIFI_SSID, WIFI_PASS, WIFI_CHANNEL);
    drill.seed((uint32_t)random(1, 0x7FFFFFFF));   // the ESP32 random() uses its hardware RNG
    webInit();
}

// ===================================================================== messages in
void processRadio(uint32_t now) {
    while (inTail != inHead) {
        const InMsg &im = inq[inTail];
        Msg m = im.m;
        uint32_t t = im.t;
        inTail = (inTail + 1) % INQ;
        if (m.from == myId || !dedupe.fresh(m.from, m.seq)) continue;
        switch (m.type) {
        case M_BEACON:
            if (isHub) {
                // two hubs: the lower id keeps the job, the other starts again as a stick
                if (m.from < myId) ESP.restart();
                break;
            }
            hubId = m.from;
            lastBeacon = now;
            drillRunning = m.u.beacon.drill;
            rig.jumpDps = m.u.beacon.thrDps;
            break;
        case M_STATUS: if (isHub) hubStatus(m, now); break;
        case M_RESULT: if (isHub && m.to == myId) hubResult(m.from, m.u.result.litSeq, m.u.result.hit, m.u.result.ms); break;
        case M_CMD: if (m.to == myId || m.to == TO_ALL) handleCmd(m); break;
        case M_JUMP: rig.peerJump(t, m.u.jump.mag); break;
        }
    }
}

// ===================================================================== setup / loop
void setup() {
    Serial.begin(115200);
    for (int s = 0; s < 3; s++) { strips[s]->begin(); strips[s]->clear(); strips[s]->show(); }
    imuOk = mpuInit();
    loadCal();
    radioInit();
    // look for a hub for 1.5-2.2 s; light the crowns meanwhile so you know it's on
    uint32_t until = millis() + 1500 + random(700);
    while ((int32_t)(millis() - until) < 0) {
        uint32_t now = millis();
        if (imuOk) imuLoop();
        processRadio(now);
        if (hubId) break;
        lookAt = now;
        look = L_IDLE;
        ledLoop(now);
        delay(2);
    }
    if (!hubId) becomeHub();
    lastBeacon = millis();
    Serial.printf("Light Stick %04x: %s, IMU %s, %s\n", myId, isHub ? "hub" : "stick", imuOk ? "ok" : "MISSING",
                  calibrated ? "calibrated" : "not calibrated");
}

void loop() {
    uint32_t now = millis();
    if (imuOk) imuLoop();
    processRadio(now);
    if (isHub) hubLoop(now);
    stickLoop(now);
    ledLoop(now);
    radioLoop(now);
}
