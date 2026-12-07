// FinishGate.ino - one-post finish timer: a TF-Luna LiDAR beam and two 16 x 16 WS2812B panels.
// Board: Seeed XIAO ESP32-C3 (Arduino-ESP32 3.x). Library: Adafruit NeoPixel.
// Build guide: gate/README.md. The logic lives in gate_core.h, which the PC tests cover.
#include <Adafruit_NeoPixel.h>
#include <Preferences.h>
#include <WiFi.h>

#include "config.h"
#include "gate_core.h"

using namespace fg;

static const int NPIX = NLED + BOOSTER_LEDS;
static Adafruit_NeoPixel strip(NPIX, PIN_LEDS, NEO_GRB + NEO_KHZ800);
static HardwareSerial Luna(1);
static Preferences prefs;

static LunaParser parser;
static Lane lane;
static Gate gate;
static Button button;
static Screen screen;
static uint8_t rgb[NPIX * 3];
static uint8_t layout = 0;
static uint32_t lastShow = 0;

static void show(float level) {
    float k = frameScale(screen, level, LED_MAX_MA, LED_MA_PER_CH, LED_IDLE_MA);
    toStrip(screen, layout, k, rgb, BOOSTER_LEDS);
    for (int i = 0; i < NPIX; i++) strip.setPixelColor(i, rgb[i * 3], rgb[i * 3 + 1], rgb[i * 3 + 2]);
    strip.show();
}

static void testScreen() {
    char buf[8];
    screen.clear();
    snprintf(buf, sizeof buf, "L%u", (unsigned)layout);
    screen.twoLines("GATE", CYAN, buf, WHITE);
    screen.set(0, 0, RED);   // top left
}

// Hold the button while you plug in the power bank to pick how the panels are wired:
// short press = next layout, hold = save. Pick the one where GATE reads normally.
static void layoutSetup() {
    for (;;) {
        uint32_t now = millis();
        Btn b = button.update(now, digitalRead(PIN_BUTTON) == LOW);
        if (b == SHORT) layout = (layout + 1) % LAYOUTS;
        if (b == LONG || b == VLONG) {
            prefs.putUChar("layout", layout);
            return;
        }
        testScreen();
        if (now / 400 % 2) screen.smallText("SET", 9, AMBER, 0);
        show(0.3f);
        delay(20);
    }
}

void setup() {
    Serial.begin(115200);
    WiFi.mode(WIFI_OFF);
    pinMode(PIN_BUTTON, INPUT_PULLUP);
    strip.begin();
    strip.clear();
    strip.show();

    prefs.begin("gate", false);
    gate.mode = (Mode)(prefs.getUChar("mode", RACE) % MODES);
    gate.bright = prefs.getUChar("bright", 0) % BRIGHT_LEVELS;
    layout = prefs.getUChar("layout", 0) % LAYOUTS;

    gate.cfg.soloShortS = SOLO_SHORT_S;
    gate.cfg.soloLongS = SOLO_LONG_S;
    gate.cfg.holdMinMs = SET_HOLD_MIN_MS;
    gate.cfg.holdMaxMs = SET_HOLD_MAX_MS;
    gate.cfg.minRunMs = MIN_RUN_MS;
    gate.cfg.minLapMs = MIN_LAP_MS;
    gate.seed(esp_random());
    lane.cfg.maxCm = LANE_MAX_CM;

    delay(50);
    if (digitalRead(PIN_BUTTON) == LOW) {          // held at power-up: layout setup
        while (digitalRead(PIN_BUTTON) == LOW) { testScreen(); show(0.3f); delay(20); }
        delay(50);
        layoutSetup();
    }

    Luna.setRxBufferSize(1024);
    Luna.begin(115200, SERIAL_8N1, PIN_LUNA_RX, PIN_LUNA_TX);
    delay(100);
    uint8_t cmd[6];
    Luna.write(cmd, lunaRateCmd(cmd, LUNA_HZ));

    testScreen();
    show(0.3f);
    delay(800);
    Serial.printf("Finish gate ready. Layout %u.\n", (unsigned)layout);
}

void loop() {
    uint32_t now = millis();

    // sensor frames: each one is time-stamped for when it arrived, not when it was read
    lane.learning = gate.phase != RUN;
    while (Luna.available() > 0) {
        if (!parser.feed((uint8_t)Luna.read())) continue;
        uint32_t t = frameTime(millis(), Luna.available(), 1000 / LUNA_HZ);
        if (lane.update(t, parser.dist, parser.amp)) gate.crossing(lane.crossT);
    }

    Mode oldMode = gate.mode;
    uint8_t oldBright = gate.bright;
    Btn b = button.update(now, digitalRead(PIN_BUTTON) == LOW);
    if (b != NONE) gate.button(b, now);
    if (gate.mode != oldMode) prefs.putUChar("mode", gate.mode);
    if (gate.bright != oldBright) prefs.putUChar("bright", gate.bright);

    gate.tick(now);

    if (gate.newResult) {
        gate.newResult = false;
        char t[12], name[12];
        formatTime(t, gate.last.ms, false);
        Serial.printf("%s  %s s%s%s\n", modeName(gate.mode, gate.cfg, name), t,
                      gate.last.best ? "  best" : "", gate.last.manual ? "  (stopped by hand)" : "");
    }

    // redraw 25 times a second, and at once when GO is due (the clock starts when GO is lit)
    if (gate.goPending || now - lastShow >= 40) {
        lastShow = now;
        render(screen, gate, lane, now, button.held(now), button.longMs, button.vlongMs);
        show(BRIGHT_PCT[gate.bright] / 100.0f);
        if (gate.goPending) gate.goShown(millis());
    }
}
