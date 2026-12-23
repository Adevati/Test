// LightStick3.ino - firmware for the Light Stick v3 (Adafruit Mini Sparkle Motion).
//
// Every stick runs this same sketch. The first stick switched on becomes the
// hub: it makes the "LightSticks" Wi-Fi network with the phone page and runs
// the drills. The others find it by ESP-NOW and take orders from it.
//
// Needs (Arduino IDE): board package "esp32" by Espressif (3.x), board
// "Adafruit Sparkle Motion Mini" (or "ESP32 Dev Module" if your list doesn't
// have it), and the library "Adafruit NeoPixel". Everything else comes with
// the board package.
//
// The hit detection is the v2 stick's, unchanged (stick_core.h); what the
// strip shows is in looks.h. Both are unit-tested on a PC (../test).
//
// The same sketch runs the bevel halo ring (disc/bevel.scad): set RING to 1 in
// config.h. A ring lying on its feet counts a slap as a jolt (Tap); hung on the
// rig it uses the stick's swing detector (Rig); its looks go round the clock.
//
// No phone needed: by default a slap on any ring that isn't lit starts a run with the last settings, and the
// next run starts by itself 15 s after each one ends, until a run nobody hits (stick_core.h AutoPlay, Poke).
#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <Adafruit_NeoPixel.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>

#include "config.h"
#include "stick_core.h"
#include "looks.h"
#include "web_page.h"

using namespace ls;

// ===================================================================== state
static const int NLED = NUM_LEDS;
Adafruit_NeoPixel strip(NLED, PIN_STRIP, NEO_GRB + NEO_KHZ800);
uint8_t frameBuf[NLED * 3];
Frame frame(frameBuf, NLED, RING ? 0 : CAP_LEDS, RING ? 0 : GAP_LEDS);

Motion motion;
Ground ground;
Rig rig;
Tap tap;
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
    Rgb color = CYAN;
    uint32_t litAt = 0;
    uint32_t timeoutMs = 3000;
    uint8_t place = 0;                // versus: 1 won, 2 second, 0 not yet known
} lightCmd;

Look look = L_IDLE;
uint32_t lookAt = 0;
bool fellUnlit = false;

// play without the phone: while the hub's beacon says a slap starts a run (pokeOK), a ring that isn't lit
// arms its detector, and a slap sends the hub a poke (stick_core.h Poke)
Poke poke;
bool pokeOK = false;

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
// for the start-up report: every ESP-NOW frame that arrives, before any check, and how the radio started
volatile uint32_t rxFrames = 0;
esp_err_t chanErr = 0, nowErr = 0, peerErr = 0;
uint16_t heard[16];
int nHeard = 0;

struct OutMsg {
    Msg m;
    uint8_t left = 0;
    uint32_t next = 0;
};
static const int OUTQ = 12;
OutMsg outq[OUTQ];

static void queueIn(const uint8_t *data, int n) {
    rxFrames++;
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
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
    // On the ESP32 core 3.x the radio finishes starting in the background. Wait for it: the channel and
    // ESP-NOW need it running, and when it does start the core re-applies its own power saving
    for (int i = 0; i < 200 && !WiFi.STA.started(); i++) delay(5);
#endif
    WiFi.setSleep(false);                         // no power saving: it makes the radio miss broadcasts
    WiFi.disconnect();
    esp_wifi_set_ps(WIFI_PS_NONE);
    esp_wifi_set_promiscuous(true);
    chanErr = esp_wifi_set_channel(WIFI_CHANNEL, WIFI_SECOND_CHAN_NONE);
    esp_wifi_set_promiscuous(false);
    // the id: the last 2 bytes of the chip's own MAC address, burned into it at the factory. Not from
    // WiFi.macAddress(): on the ESP32 core 3.x that can still read 00:00:00:00:00:00 this soon after
    // WiFi.mode(), which gave every board the id 0001, so two rings ignored each other as "myself"
    uint64_t mac = ESP.getEfuseMac();            // the MAC's first byte is the lowest byte here
    myId = (uint16_t)((((mac >> 32) & 0xFF) << 8) | ((mac >> 40) & 0xFF));
    if (myId == 0 || myId == TO_ALL) myId = 1;
    nowErr = esp_now_init();
    esp_now_register_recv_cb(onRecv);
    esp_now_peer_info_t peer;
    memset(&peer, 0, sizeof(peer));
    memcpy(peer.peer_addr, BCAST, 6);
    peer.channel = 0;
    peer.ifidx = WIFI_IF_STA;
    peer.encrypt = false;
    peerErr = esp_now_add_peer(&peer);
}

// One line on how the radio is doing, after the start-up line. On the bench, with two rings on:
// "heard 0 frames" means this one hears nothing at all.
void radioReport() {
    uint8_t ch = 0;
    wifi_second_chan_t sc;
    esp_wifi_get_channel(&ch, &sc);
    Serial.printf("radio: channel %u (should be %u), ESP-NOW %s, broadcast %s, channel set %s, heard %lu frames so far\n",
                  ch, (unsigned)WIFI_CHANNEL, esp_err_to_name(nowErr), esp_err_to_name(peerErr), esp_err_to_name(chanErr),
                  (unsigned long)rxFrames);
}

// ===================================================================== motion sensor
// Any of these, on the STEMMA QT port: Adafruit LSM6DSOX (4438), LSM6DS3TR-C
// (4503) or MPU-6050 (3886). Not the LSM6DSO32: it answers like the LSM6DSOX
// but every reading would come out half size.
//
// A small task reads each new sample as soon as the sensor has one (208 a
// second for the LSM6DS chips, 200 for the MPU-6050), stamps it with the time
// and queues it. loop() takes them from the queue, so the few milliseconds the
// strip takes to update never make it miss a sample.
enum ImuKind : uint8_t { IMU_NONE, IMU_LSM6DS, IMU_MPU6050 };
ImuKind imuKind = IMU_NONE;
uint8_t imuAddr = 0;
uint8_t imuWho = 0;
QueueHandle_t imuQueue = nullptr;

bool imuWrite(uint8_t reg, uint8_t v) {
    Wire.beginTransmission(imuAddr);
    Wire.write(reg);
    Wire.write(v);
    return Wire.endTransmission() == 0;
}
bool imuRead(uint8_t reg, uint8_t *buf, int n) {
    Wire.beginTransmission(imuAddr);
    Wire.write(reg);
    if (Wire.endTransmission(false) != 0) return false;
    if (Wire.requestFrom((int)imuAddr, n) != n) return false;
    for (int i = 0; i < n; i++) buf[i] = Wire.read();
    return true;
}
bool i2cAnswers(uint8_t a) {
    Wire.beginTransmission(a);
    return Wire.endTransmission() == 0;
}

// LSM6DS family at 0x6A or 0x6B. WHO_AM_I: 0x6C LSM6DSOX/DSO, 0x6B ISM330DHCX,
// 0x6A LSM6DS3TR-C/DSL, 0x69 LSM6DS33. The registers used here are the same on all of them.
bool lsmSetup() {
    imuWrite(0x12, 0x01);   // CTRL3_C: software reset
    delay(20);
    imuWrite(0x12, 0x44);   // CTRL3_C: a sample's bytes always belong together (BDU), read them in one go (IF_INC)
    if (imuWho == 0x6C || imuWho == 0x6B) imuWrite(0x18, 0xE2);   // CTRL9_XL: I3C off (LSM6DSOX family only)
    imuWrite(0x10, 0x5A);   // CTRL1_XL: accel 208 a second, +-4 g, filtered to about 52 Hz
    imuWrite(0x11, 0x58);   // CTRL2_G: gyro 208 a second, +-1000 deg/s
    delay(50);
    uint8_t v = 0;
    return imuRead(0x10, &v, 1) && v == 0x5A;
}

bool mpuSetup() {
    if (!imuWrite(0x6B, 0x80)) return false;   // reset
    delay(100);
    imuWrite(0x6B, 0x01);   // wake, clock from the X gyro
    delay(10);
    imuWrite(0x19, 4);      // 1 kHz / (1 + 4) = 200 samples a second
    imuWrite(0x1A, 3);      // low-pass filter: 44 Hz accel, 42 Hz gyro
    imuWrite(0x1B, 0x10);   // gyro +-1000 deg/s
    imuWrite(0x1C, 0x08);   // accel +-4 g
    imuWrite(0x38, 0x01);   // flag each new sample in INT_STATUS
    uint8_t who = 0;
    return imuRead(0x75, &who, 1);   // clones answer with other IDs, so only check it answers
}

// Read one sample if the sensor has a new one. Units: g and deg/s.
bool imuTake(Sample &s) {
    uint8_t b[14], st = 0;
    if (imuKind == IMU_LSM6DS) {
        if (!imuRead(0x1E, &st, 1) || !(st & 0x01)) return false;   // STATUS_REG: new accel sample?
        if (!imuRead(0x22, b, 12)) return false;                      // gyro x, y, z then accel x, y, z, low byte first
        int16_t v[6];
        for (int a = 0; a < 6; a++) v[a] = (int16_t)(b[2 * a] | (b[2 * a + 1] << 8));
        s.gyro = v3(v[0] * 0.035f, v[1] * 0.035f, v[2] * 0.035f);   // 35 mdeg/s a count at +-1000
        s.acc = v3(v[3] * 0.000122f, v[4] * 0.000122f, v[5] * 0.000122f);   // 0.122 mg a count at +-4 g
    } else {
        if (!imuRead(0x3A, &st, 1) || !(st & 0x01)) return false;   // INT_STATUS: new sample?
        if (!imuRead(0x3B, b, 14)) return false;                      // accel x, y, z, temperature, gyro x, y, z, high byte first
        int16_t v[7];
        for (int a = 0; a < 7; a++) v[a] = (int16_t)((b[2 * a] << 8) | b[2 * a + 1]);
        s.acc = v3(v[0] / 8192.0f, v[1] / 8192.0f, v[2] / 8192.0f);
        s.gyro = v3(v[4] / 32.8f, v[5] / 32.8f, v[6] / 32.8f);
    }
    s.t = millis();
    return true;
}

void imuTask(void *) {
    Sample s;
    for (;;) {
        if (imuTake(s)) xQueueSend(imuQueue, &s, 0);   // a full queue drops the sample
        vTaskDelay(1);                                   // look again in 1 ms
    }
}

// Find the sensor, set it up and start reading it.
bool imuInit() {
    Wire.begin(PIN_SDA, PIN_SCL);
    Wire.setClock(400000);
    for (uint8_t a : {(uint8_t)0x6A, (uint8_t)0x6B}) {
        if (!i2cAnswers(a)) continue;
        imuAddr = a;
        uint8_t who = 0;
        if (imuRead(0x0F, &who, 1) && who >= 0x69 && who <= 0x6C) {
            imuWho = who;
            if (lsmSetup()) { imuKind = IMU_LSM6DS; break; }
        }
    }
    if (imuKind == IMU_NONE && i2cAnswers(0x68)) {
        imuAddr = 0x68;
        if (mpuSetup()) imuKind = IMU_MPU6050;
    }
    if (imuKind == IMU_NONE) return false;
    imuQueue = xQueueCreate(64, sizeof(Sample));   // 0.3 s of samples
    if (!imuQueue) return false;
    xTaskCreatePinnedToCore(imuTask, "imu", 4096, nullptr, 5, nullptr, 0);   // core 0, beside the radio; loop() runs on core 1
    return true;
}

const char *imuName() {
    if (imuKind == IMU_MPU6050) return "MPU-6050";
    if (imuKind != IMU_LSM6DS) return "none";
    switch (imuWho) {
    case 0x6C: return "LSM6DSOX";
    case 0x6B: return "ISM330DHCX";
    case 0x6A: return "LSM6DS3TR-C";
    default: return "LSM6DS33";
    }
}

void onSample(const Sample &s);

// Hand every queued sample to the detector, oldest first.
void imuLoop() {
    static uint32_t lastT = 0;
    Sample s;
    while (xQueueReceive(imuQueue, &s, 0) == pdTRUE) {
        if ((int32_t)(s.t - lastT) <= 0) s.t = lastT + 1;   // two samples in the same millisecond
        lastT = s.t;
        onSample(s);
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
void hubResult(uint16_t from, uint16_t seq, bool hit, uint32_t ms);
void hubPoke(uint16_t from);

void setLook(Look l, uint32_t now) {
    look = l;
    lookAt = now;
}

void unlight() {
    lightCmd.on = false;
    lightCmd.pending = false;
    ground.unlight();
    rig.unlight();
    tap.unlight();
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
#if RING
        e = tap.update(motion, s);
#else
        e = ground.update(motion);
#endif
    }
    if (e.kind == Ev::Hit && lightCmd.on) {
        unlight();
        setLook(lightCmd.place == 2 ? L_SECOND : L_HIT, millis());   // versus: beaten shows the team colour
        sendResult(true, e.reactionMs);
    } else if (e.kind == Ev::Hit && poke.armed) {
        poke.hit(s.t);                   // slapped while not lit: maybe "start" (stickLoop confirms it)
    } else if (e.kind == Ev::FellUnlit) {
        fellUnlit = true;
    }
    if (fellUnlit && ground.ready(motion)) fellUnlit = false;
}

void sendResult(bool hit, uint32_t ms) {
    if (ms > 600000) ms = 600000;
    if (isHub) { hubResult(myId, lightCmd.seq, hit, ms); return; }
    Msg m;
    memset(&m, 0, sizeof(m));
    m.type = M_RESULT;
    m.to = hubId;
    m.u.result.litSeq = lightCmd.seq;
    m.u.result.hit = hit;
    m.u.result.ms = ms;
    radioSend(m, 3);
}

void handleCmd(const Msg &m) {
    uint32_t now = millis();
    switch (m.u.cmd.cmd) {
    case C_LIGHT:
        if (m.u.cmd.litSeq == lightCmd.lastSeq) break;   // a repeat
        lightCmd.lastSeq = lightCmd.seq = m.u.cmd.litSeq;
        lightCmd.color.r = m.u.cmd.r;
        lightCmd.color.g = m.u.cmd.g;
        lightCmd.color.b = m.u.cmd.b;
        lightCmd.timeoutMs = m.u.cmd.timeoutMs ? m.u.cmd.timeoutMs : 1;
        lightCmd.place = 0;
        lightCmd.on = true;
        poke.cancel();                   // the detector is the target's now
        lightCmd.pending = true;         // the clock starts when the LEDs are on
        setLook(L_TARGET, now);
        break;
    case C_OFF:   // litSeq 0 means whatever is lit
        if (m.u.cmd.litSeq == 0 || m.u.cmd.litSeq == lightCmd.seq) { unlight(); setLook(L_IDLE, now); }
        break;
    case C_COUNTDOWN:
        unlight();
        poke.cancel();
        lightCmd.lastSeq = 0xFFFF;       // a new round: the hub may have restarted its numbering
        setLook(L_COUNTDOWN, now);
        break;
    case C_DONE: unlight(); setLook(L_DONE, now); break;
    case C_PLACE:   // versus: the hub knows who was faster. Already hit: show it now; still lit: when hit
        lightCmd.place = m.u.cmd.place;
        if (look == L_HIT || look == L_SECOND) look = lightCmd.place == 2 ? L_SECOND : L_HIT;
        break;
    case C_SHOW:    // a colour for a moment, unless lit: the colour just picked, or this ring's team
        if (lightCmd.on) break;
        lightCmd.color.r = m.u.cmd.r;
        lightCmd.color.g = m.u.cmd.g;
        lightCmd.color.b = m.u.cmd.b;
        setLook(L_SHOW, now);
        break;
    case C_FIND: setLook(L_FIND, now); break;
    case C_CAL_LEVEL: setLook(saveLevel() ? L_CAL_OK : L_CAL_BAD, now); break;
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
    uint8_t f = 0;
#if RING
    m.u.status.mode = hang ? MODE_HANG : (tap.lying(motion) ? MODE_STAND : MODE_DOWN);
    bool ready = hang ? rig.ready(motion) : tap.ready(motion);
    if (!hang && tap.lying(motion)) f |= F_LEVEL;
    if (tap.faceDown(motion)) f |= F_FELL;
    f |= F_RING;
#else
    m.u.status.mode = hang ? MODE_HANG : ((ground.down || motion.tilt > ground.fallDeg) ? MODE_DOWN : MODE_STAND);
    bool ready = hang ? rig.ready(motion) : ground.ready(motion);
    if (ground.level(motion)) f |= F_LEVEL;
    if (fellUnlit || ground.down) f |= F_FELL;
#endif
    if (ready && imuOk && !lightCmd.on) f |= F_READY;
    if (calibrated) f |= F_CAL;
    if (tuner.mode != Tuner::Off) f |= F_TUNING;
    m.u.status.flags = f;
    m.u.status.tilt10 = (int16_t)(motion.tilt * 10);
    m.u.status.battMv = 0;            // the power bank shows its own charge on its LEDs
    m.u.status.peak2s = (uint16_t)rig.peak2s;
#if RING
    if (!hang) m.u.status.peak2s = (uint16_t)(tap.peak2s * 100);   // 1/100 g
#endif
    m.u.status.bg = (uint16_t)rig.bg;
    m.u.status.quietMax = (uint16_t)tuner.quietMax;
    m.u.status.slapMin = (uint16_t)tuner.slapMin;
    m.u.status.slaps = tuner.slaps;
}

void hubStatus(const Msg &m, uint32_t now);

// The pose, for slap to start: MODE_STAND a ring lying flat, MODE_HANG hanging, MODE_DOWN anything else (a
// standing stick too: it would have to be knocked over)
uint8_t pokePose() {
    if (motion.hanging()) return MODE_HANG;
#if RING
    if (tap.lying(motion)) return MODE_STAND;
#endif
    return MODE_DOWN;
}

void sendPoke() {
    if (isHub) { hubPoke(myId); return; }
    Msg m;
    memset(&m, 0, sizeof(m));
    m.type = M_POKE;
    m.to = hubId;
    radioSend(m, 3);
}

// slap to start: arm the detector while the hub takes a slap as start, and send a confirmed slap to the hub
void pokeLoop(uint32_t now) {
    uint8_t pose = pokePose();
    bool want = pokeOK && imuOk && !lightCmd.on && look != L_COUNTDOWN;
    bool ready = pose == MODE_HANG ? rig.ready(motion) : (RING && pose == MODE_STAND && tap.ready(motion));
    int a = poke.update(want, pose, ready);
    if (a > 0) {
        if (pose == MODE_HANG) rig.light(now);
        else tap.light(now);
    } else if (a < 0 && !lightCmd.on) {
        rig.unlight();
        tap.unlight();
    }
    if (poke.confirm(now, pose, pose == MODE_HANG || motion.still)) sendPoke();
}

void stickLoop(uint32_t now) {
    pokeLoop(now);
    // lit: miss when the time runs out
    if (lightCmd.on && !lightCmd.pending && (int32_t)(now - lightCmd.litAt) >= (int32_t)lightCmd.timeoutMs) {
        unlight();
        setLook(L_MISS, now);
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
    // hub lost: start again and find (or become) a new one
    if (!isHub && now - lastBeacon > 6000) ESP.restart();
}

// ===================================================================== LEDs
void ledLoop(uint32_t now) {
    static uint32_t last = 0;
    if (!lightCmd.pending && now - last < 20) return;      // 50 frames a second
    last = now;
    look = expire(look, now - lookAt, lightCmd.on);
    View v;
    v.look = look;
    v.t = now - lookAt;
    v.now = now;
    v.target = lightCmd.color;
    v.cap = capColor(CAP_COLOR, lightCmd.color);
    v.left = lightCmd.pending ? 1.0f : 1.0f - (float)(int32_t)(now - lightCmd.litAt) / lightCmd.timeoutMs;
    v.imuOk = imuOk;
    bool hang = motion.hanging();
#if RING
    v.fallen = tap.faceDown(motion);
    v.moving = !hang && !motion.still;
    v.leaning = !hang && !tap.lying(motion) && !v.fallen;
#else
    v.fallen = fellUnlit || (ground.down && !hang);
    v.moving = !hang && !motion.still;
    v.leaning = !hang && !ground.level(motion);
#endif
    v.drill = drillRunning;
    v.invite = pokeOK && !lightCmd.on;
    v.stillFor = motion.stillFor();
#if RING
    renderRing(frame, v);
#else
    render(frame, v);
#endif
    float k = powerScale(frameBuf, NLED, LED_MAX_MA, LED_MA_PER_CH, LED_IDLE_MA);
    for (int i = 0; i < NLED; i++) {
        const uint8_t *p = frameBuf + i * 3;
        strip.setPixelColor(i, (uint8_t)(p[0] * k), (uint8_t)(p[1] * k), (uint8_t)(p[2] * k));
    }
    strip.show();
    if (lightCmd.pending) {
        // the target is on now: start the clock and arm the detector for this pose
        lightCmd.pending = false;
        lightCmd.litAt = millis();
        if (motion.hanging()) rig.light(lightCmd.litAt);
        else if (RING) tap.light(lightCmd.litAt);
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
    uint16_t peak = 0, bg = 0, quietMax = 0, slapMin = 0;
    uint8_t slaps = 0;
    uint32_t seen = 0;
};
StickInfo sticks[MAXST];
int nSticks = 0;
Drill drill;
uint8_t hubAge = DEFAULT_AGE, hubHits = DEFAULT_HITS, hubColor = DEFAULT_COLOR;
uint8_t hubMode = DM_RANDOM;          // random, sequence, beat the clock, versus
uint8_t hubSecs = 30;                 // beat the clock and versus: the total time
bool hubSwap = false;                 // versus: swap which ring is blue and which orange
AutoPlay play;                        // slap to start, and repeat (play.setting is kept with the rest)
int lastColor = -1;
uint16_t hubTuned = 0;                // rig threshold from tuning; 0 = use the age profile

uint16_t hubThr() { return hubTuned ? hubTuned : PROFILES[hubAge].rigDps; }

int stickIndex(uint16_t id, bool add) {
    for (int i = 0; i < nSticks; i++) if (sticks[i].v.id == id) return i;
    // a ring switched on during a drill joins after it ends (the drill knows the rings by their place in the list)
    if (!add || nSticks >= MAXST || (drill.st != Drill::Idle && drill.st != Drill::Done)) return -1;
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
    s.v.ready = (s.flags & F_READY) != 0;
    s.tilt10 = m.u.status.tilt10;
    s.peak = m.u.status.peak2s;
    s.bg = m.u.status.bg;
    s.quietMax = m.u.status.quietMax;
    s.slapMin = m.u.status.slapMin;
    s.slaps = m.u.status.slaps;
}

void sendCmd(uint16_t to, uint8_t cmd, const Rgb *c, uint32_t timeoutMs, uint16_t litSeq, uint8_t place = 0) {
    Msg m;
    memset(&m, 0, sizeof(m));
    m.type = M_CMD;
    m.to = to;
    m.u.cmd.cmd = cmd;
    if (c) { m.u.cmd.r = c->r; m.u.cmd.g = c->g; m.u.cmd.b = c->b; }
    m.u.cmd.timeoutMs = timeoutMs;
    m.u.cmd.litSeq = litSeq;
    m.u.cmd.place = place;
    if (to == myId || to == TO_ALL) handleCmd(m);
    if (to != myId) radioSend(m, 3);
}

void doOut(const Drill::Out &o) {
    switch (o.kind) {
    case Drill::Out::Countdown: sendCmd(TO_ALL, C_COUNTDOWN, nullptr, 0, 0); break;
    case Drill::Out::Light: {
        const Rgb *c;
        if (o.team == 0 || o.team == 1) c = &TARGETS[TEAM[o.team]].c;   // versus: team blue, team orange
        else {
            // beat the clock lights them all at once: with "mix" each gets its own colour
            lastColor = pickColor(hubColor, lastColor, (uint32_t)random(0x7FFFFFFF));
            c = &TARGETS[lastColor].c;
        }
        sendCmd(sticks[o.stick].v.id, C_LIGHT, c, o.timeoutMs, o.litSeq);
        break;
    }
    case Drill::Out::Off: if (o.stick >= 0) sendCmd(sticks[o.stick].v.id, C_OFF, nullptr, 0, o.litSeq); break;
    case Drill::Out::Place: if (o.stick >= 0) sendCmd(sticks[o.stick].v.id, C_PLACE, nullptr, 0, 0, o.place); break;
    case Drill::Out::Finish:
        if (o.celebrate) sendCmd(TO_ALL, C_DONE, nullptr, 0, 0);   // a race: hits stay as they are
        play.finished(millis(), drill.hits > 0);
        break;
    default: break;
    }
}
void doOuts(const Drill::Outs &r) {
    for (int i = 0; i < r.n; i++) doOut(r.o[i]);
}

void hubResult(uint16_t from, uint16_t seq, bool hit, uint32_t ms) {
    int i = stickIndex(from, false);
    if (i < 0) return;
    doOuts(drill.result(i, seq, hit, ms, millis()));
}

// versus: show the two racing rings (the first two by id) their team colours for a moment, so the kids know
// which is theirs
void showTeams() {
    int k = 0;
    int pick[2] = {-1, -1};
    for (int i = 0; i < nSticks && k < 2; i++) if (sticks[i].v.online) pick[k++] = i;
    if (k == 2 && hubSwap) { int t = pick[0]; pick[0] = pick[1]; pick[1] = t; }
    for (int j = 0; j < k; j++) sendCmd(sticks[pick[j]].v.id, C_SHOW, &TARGETS[TEAM[j]].c, 0, 0);
}

// Start a run with the page's settings. A slap or a repeat may start versus with one ring on: it plays random
// instead (from the phone page, versus waits for the second ring and says so)
void startRun(bool fromPhone) {
    DrillMode m = (DrillMode)hubMode;
    if (m == DM_VERSUS && !fromPhone) {
        int on = 0;
        for (int i = 0; i < nSticks; i++) on += sticks[i].v.online;
        if (on < 2) m = DM_RANDOM;
    }
    lastColor = -1;
    play.cancel();
    doOuts(drill.start(millis(), m, hubHits, hubSecs * 1000UL, hubSwap, PROFILES[hubAge]));
}

// a ring was slapped while not lit
void hubPoke(uint16_t from) {
    if (play.takesPoke(drill.st, millis())) {
        Serial.printf("slap on %04x: start\n", from);
        startRun(false);
    }
}

void hubLoop(uint32_t now) {
    static uint32_t lastB = 0;
    if (play.due(drill.st, now)) startRun(false);   // repeat: the rest is over
    if (now - lastB >= 300) {
        lastB = now;
        Msg m;
        memset(&m, 0, sizeof(m));
        m.type = M_BEACON;
        m.to = TO_ALL;
        m.u.beacon.drill = drill.st != Drill::Idle && drill.st != Drill::Done;
        m.u.beacon.age = hubAge;
        m.u.beacon.thrDps = hubThr();
        m.u.beacon.poke = play.takesPoke(drill.st, now);
        radioSend(m, 1);
        drillRunning = m.u.beacon.drill;
        pokeOK = m.u.beacon.poke;
        rig.jumpDps = hubThr();
        tap.tapG = PROFILES[hubAge].tapCg / 100.0f;
        lastBeacon = now;
    }
    for (int i = 0; i < nSticks; i++)
        if (now - sticks[i].seen > 2000) { sticks[i].v.online = false; sticks[i].v.ready = false; }
    StickView views[MAXST];
    for (int i = 0; i < nSticks; i++) views[i] = sticks[i].v;
    doOuts(drill.tick(now, views, nSticks));
    server.handleClient();
}

// ---------------------------------------------------------------- phone page
void sendState() {
    static char buf[3000];
    int n = 0;
    const int L = sizeof(buf);
    uint32_t now = millis();
    // the run's mode (dm), as started; the phone page's choices (md, secs, sw); versus: wins (sc), the race's
    // winner (win: 0 blue, 1 orange, 2 a tie) and which ring is which team (tb, to); time lit so far (el)
    int tb = drill.teamStick(0), to = drill.teamStick(1);
    n += snprintf(buf + n, L - n,
                  "{\"st\":%d,\"done\":%d,\"want\":%d,\"hits\":%d,\"misses\":%d,\"avg\":%lu,\"best\":%lu,\"wait\":%d,\"age\":%d,\"nh\":%d,\"col\":%d,\"thr\":%d,\"tuned\":%d,"
                  "\"dm\":%d,\"md\":%d,\"secs\":%d,\"tt\":%lu,\"sw\":%d,\"sc\":[%u,%u],\"win\":%d,\"tb\":%u,\"to\":%u,\"ct\":%lu,\"nl\":%d,\"el\":%lu,\"pl\":%d,\"nx\":%lu,\"t\":[",
                  drill.st, drill.done, drill.hitsWanted, drill.hits, drill.misses, (unsigned long)drill.average(),
                  (unsigned long)drill.best(), drill.waitingForStick ? 1 : 0, hubAge, hubHits, hubColor, hubThr(), hubTuned,
                  drill.mode, hubMode, hubSecs, (unsigned long)drill.totalMs, hubSwap ? 1 : 0, drill.score[0], drill.score[1],
                  drill.winner, tb >= 0 ? sticks[tb].v.id : 0, to >= 0 ? sticks[to].v.id : 0, (unsigned long)drill.clockTime(),
                  drill.nLit, (unsigned long)drill.sinceLit(now), play.setting,
                  (unsigned long)(play.repeating(drill.st) ? (play.nextIn(now) ? play.nextIn(now) : 1) : 0));
    int shown = drill.done < Drill::MAXHITS ? drill.done : Drill::MAXHITS;
    for (int i = 0; i < shown && n < L - 60; i++) {
        int w = drill.who[i];
        n += snprintf(buf + n, L - n, "%s[%lu,%u]", i ? "," : "", (unsigned long)drill.times[i],
                      w >= 0 && w < nSticks ? sticks[w].v.id : 0);
    }
    n += snprintf(buf + n, L - n, "],\"s\":[");
    for (int i = 0; i < nSticks && n < L - 200; i++) {
        const StickInfo &s = sticks[i];
        n += snprintf(buf + n, L - n,
                      "%s{\"id\":%u,\"hub\":%d,\"on\":%d,\"mode\":%d,\"fl\":%d,\"tilt\":%d,\"pk\":%u,\"bg\":%u,\"qm\":%u,\"sm\":%u,\"sl\":%u}",
                      i ? "," : "", s.v.id, s.v.id == myId, s.v.online, s.v.mode, s.flags, s.tilt10,
                      s.peak, s.bg, s.quietMax, s.slapMin, s.slaps);
    }
    n += snprintf(buf + n, L - n, "]}");
    server.send(200, "application/json", buf);
}

void saveHub() {
    prefs.begin("hub", false);
    prefs.putUChar("age", hubAge);
    prefs.putUChar("hits", hubHits);
    prefs.putUChar("color", hubColor);
    prefs.putUChar("mode", hubMode);
    prefs.putUChar("secs", hubSecs);
    prefs.putBool("swap", hubSwap);
    prefs.putUChar("play", play.setting);
    prefs.putUShort("tuned", hubTuned);
    prefs.end();
}

void webInit() {
    prefs.begin("hub", true);
    hubAge = prefs.getUChar("age", DEFAULT_AGE) % 3;
    hubHits = prefs.getUChar("hits", DEFAULT_HITS);
    hubColor = prefs.getUChar("color", DEFAULT_COLOR) % (MIX + 1);
    hubMode = prefs.getUChar("mode", DM_RANDOM) % DM_COUNT;
    hubSecs = constrain(prefs.getUChar("secs", 30), 5, 120);
    hubSwap = prefs.getBool("swap", false);
    play.setting = prefs.getUChar("play", PLAY_REPEAT) % PLAY_COUNT;
    hubTuned = prefs.getUShort("tuned", 0);
    prefs.end();

    server.on("/", HTTP_GET, []() { server.send(200, "text/html", PAGE); });
    server.on("/s", HTTP_GET, sendState);
    server.on("/start", HTTP_POST, []() {
        if (server.hasArg("age")) hubAge = server.arg("age").toInt() % 3;
        if (server.hasArg("hits")) hubHits = constrain(server.arg("hits").toInt(), 1, Drill::MAXHITS);
        if (server.hasArg("color")) hubColor = constrain(server.arg("color").toInt(), 0, MIX);
        if (server.hasArg("mode")) hubMode = constrain(server.arg("mode").toInt(), 0, DM_COUNT - 1);
        if (server.hasArg("secs")) hubSecs = constrain(server.arg("secs").toInt(), 5, 120);
        if (server.hasArg("swap")) hubSwap = server.arg("swap").toInt() != 0;
        saveHub();
        startRun(true);
        server.send(200, "text/plain", "ok");
    });
    // play without the phone: 0 only the phone starts a run, 1 a slap on any ring does too, 2 and the next run
    // starts by itself after each one
    server.on("/play", HTTP_POST, []() {
        play.setting = constrain(server.arg("v").toInt(), 0, PLAY_COUNT - 1);
        saveHub();
        server.send(200, "text/plain", "ok");
    });
    server.on("/color", HTTP_POST, []() {
        hubColor = constrain(server.arg("v").toInt(), 0, MIX);
        saveHub();
        // show it: every ring that isn't lit glows in the new colour for a moment ("mix" shows cyan)
        if (drill.st == Drill::Idle || drill.st == Drill::Done)
            sendCmd(TO_ALL, C_SHOW, &TARGETS[hubColor < MIX ? hubColor : 0].c, 0, 0);
        server.send(200, "text/plain", "ok");
    });
    server.on("/mode", HTTP_POST, []() {
        hubMode = constrain(server.arg("v").toInt(), 0, DM_COUNT - 1);
        if (server.hasArg("secs")) hubSecs = constrain(server.arg("secs").toInt(), 5, 120);
        saveHub();
        if (hubMode == DM_VERSUS && (drill.st == Drill::Idle || drill.st == Drill::Done)) showTeams();
        server.send(200, "text/plain", "ok");
    });
    server.on("/swap", HTTP_POST, []() {   // versus: swap which ring is team blue and which team orange
        hubSwap = !hubSwap;
        saveHub();
        if (drill.st == Drill::Idle || drill.st == Drill::Done) showTeams();
        server.send(200, "text/plain", "ok");
    });
    server.on("/score", HTTP_POST, []() {   // versus: wins back to 0-0
        drill.resetScore();
        server.send(200, "text/plain", "ok");
    });
    // stop a drill, and turn every ring off: the green of a hit (held 15 s) too
    server.on("/stop", HTTP_POST, []() {
        play.cancel();                   // no repeat either: a slap starts the next run
        doOuts(drill.stop());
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
        bool known = false;
        for (int i = 0; i < nHeard; i++) known |= heard[i] == m.from;
        if (!known && nHeard < 16) {
            heard[nHeard++] = m.from;
            Serial.printf("heard %04x%s\n", m.from, m.type == M_BEACON ? ", the hub" : "");
        }
        switch (m.type) {
        case M_BEACON:
            if (isHub) {
                // two hubs: the lower id keeps the job, the other starts again as a stick
                if (m.from < myId) {
                    Serial.printf("%04x is a hub too, with the lower id: restarting to join it\n", m.from);
                    Serial.flush();
                    ESP.restart();
                }
                break;
            }
            hubId = m.from;
            lastBeacon = now;
            drillRunning = m.u.beacon.drill;
            pokeOK = m.u.beacon.poke;
            rig.jumpDps = m.u.beacon.thrDps;
            tap.tapG = PROFILES[m.u.beacon.age < 3 ? m.u.beacon.age : 1].tapCg / 100.0f;
            break;
        case M_STATUS: if (isHub) hubStatus(m, now); break;
        case M_RESULT: if (isHub && m.to == myId) hubResult(m.from, m.u.result.litSeq, m.u.result.hit, m.u.result.ms); break;
        case M_CMD: if (m.to == myId || m.to == TO_ALL) handleCmd(m); break;
        case M_JUMP: rig.peerJump(t, m.u.jump.mag); break;
        case M_POKE: if (isHub && m.to == myId) hubPoke(m.from); break;
        }
    }
}

// ===================================================================== setup / loop
void setup() {
    Serial.begin(115200);
    motion.ring = RING;
    strip.begin();
    strip.clear();
    strip.show();
    imuOk = imuInit();
    loadCal();
    radioInit();
    // look for a hub for 1.5-2.2 s; the top turn glows meanwhile so you know it's on
    uint32_t until = millis() + 1500 + random(700);
    while ((int32_t)(millis() - until) < 0) {
        uint32_t now = millis();
        if (imuOk) imuLoop();
        processRadio(now);
        if (hubId) break;
        setLook(L_IDLE, now);
        ledLoop(now);
        delay(2);
    }
    if (!hubId) becomeHub();
    lastBeacon = millis();
    Serial.printf("%s %04x: %s, motion sensor %s, %s\n", RING ? "Halo ring" : "Light Stick v3", myId, isHub ? "hub" : "stick",
                  imuOk ? imuName() : "MISSING", calibrated ? "calibrated" : "not calibrated");
    radioReport();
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
