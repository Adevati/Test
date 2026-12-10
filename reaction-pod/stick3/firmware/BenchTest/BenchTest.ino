// BenchTest.ino - check one Light Stick v3 on the table, before printing
// anything or opening the second set of parts.
//
// Wire it as in stick3/README.md (Bench test): strip into the terminal block
// (data into "33"), sensor into the STEMMA QT port, board on the power bank
// through the switch cable. Then open Tools > Serial Monitor at 115200 baud.
//
//   1. Sensor: looks on the STEMMA QT port for an LSM6DSOX or LSM6DS3TR-C
//      (0x6A or 0x6B) or an MPU-6050 (0x68), and says which it found.
//   2. LEDs: every LED red, then green, then blue, then white, then one dot
//      runs from the bottom LED to the top one. Watch for a dead or wrong
//      coloured LED, and check the dot reaches the far end.
//   3. Live: the strip shows the sensor. Standing it up: a cyan bar. Tip the
//      sensor board: the bar turns amber and shrinks. Tap the sensor board
//      (or the table next to it): the strip flashes green. Press the board's
//      Boot button: the strip flashes white.
//
// The Serial Monitor prints PASS or FAIL for each step, and a line twice a
// second with the tilt and the biggest bump.
//
// Needs the same board and library as LightStick3 (README.md).
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_NeoPixel.h>

#define PIN_STRIP 33     // terminal block "33"
#define PIN_SDA 19       // STEMMA QT port
#define PIN_SCL 22
#define PIN_BUTTON 0     // the board's Boot button
#define NUM_LEDS 144

Adafruit_NeoPixel strip(NUM_LEDS, PIN_STRIP, NEO_GRB + NEO_KHZ800);
uint8_t imuAddr = 0;     // 0x6A or 0x6B: an LSM6DS chip. 0x68: an MPU-6050
bool isLsm = false;
bool imuOk = false;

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
// Acceleration in g, sensor axes.
bool readAccel(float &ax, float &ay, float &az) {
    uint8_t b[6];
    if (isLsm) {
        if (!imuRead(0x28, b, 6)) return false;   // low byte first, 0.122 mg a count
        ax = (int16_t)(b[0] | (b[1] << 8)) * 0.000122f;
        ay = (int16_t)(b[2] | (b[3] << 8)) * 0.000122f;
        az = (int16_t)(b[4] | (b[5] << 8)) * 0.000122f;
    } else {
        if (!imuRead(0x3B, b, 6)) return false;   // high byte first, 8192 counts a g
        ax = (int16_t)((b[0] << 8) | b[1]) / 8192.0f;
        ay = (int16_t)((b[2] << 8) | b[3]) / 8192.0f;
        az = (int16_t)((b[4] << 8) | b[5]) / 8192.0f;
    }
    return true;
}

// The whole strip in one colour. Every colour here stays near 1 A or less: the power bank gives 3 A.
void fillAll(uint8_t r, uint8_t g, uint8_t b) {
    for (int i = 0; i < NUM_LEDS; i++) strip.setPixelColor(i, r, g, b);
    strip.show();
}

void setup() {
    Serial.begin(115200);
    delay(1500);   // time to open the Serial Monitor
    pinMode(PIN_BUTTON, INPUT_PULLUP);
    strip.begin();
    strip.clear();
    strip.show();
    Serial.println();
    Serial.println("Light Stick v3 bench test");

    // ---- 1. sensor
    Wire.begin(PIN_SDA, PIN_SCL);
    Wire.setClock(400000);
    bool saw68 = false, saw6A = false, saw6B = false;
    Serial.print("I2C devices found:");
    for (uint8_t a = 1; a < 127; a++) {
        Wire.beginTransmission(a);
        if (Wire.endTransmission() == 0) {
            Serial.printf(" 0x%02X", a);
            if (a == 0x68) saw68 = true;
            if (a == 0x6A) saw6A = true;
            if (a == 0x6B) saw6B = true;
        }
    }
    Serial.println();
    const char *name = "";
    uint8_t who = 0;
    if (saw6A || saw6B) {
        imuAddr = saw6A ? 0x6A : 0x6B;
        imuRead(0x0F, &who, 1);
        if (who == 0x6C) name = "LSM6DSOX";
        else if (who == 0x6A) name = "LSM6DS3TR-C";
        else if (who == 0x6B) name = "ISM330DHCX";
        else if (who == 0x69) name = "LSM6DS33";
        if (*name) {
            isLsm = true;
            imuWrite(0x12, 0x01);   // reset
            delay(20);
            imuWrite(0x12, 0x44);   // whole samples, read in one go
            imuWrite(0x10, 0x5A);   // accel 208 a second, +-4 g
            imuWrite(0x11, 0x58);   // gyro 208 a second, +-1000 deg/s
            delay(50);
            imuOk = true;
        }
    }
    if (!imuOk && saw68) {
        imuAddr = 0x68;
        name = "MPU-6050";
        imuWrite(0x6B, 0x80);   // reset
        delay(100);
        imuWrite(0x6B, 0x01);   // wake
        imuWrite(0x1A, 3);      // 44 Hz filter
        imuWrite(0x1B, 0x10);   // gyro +-1000 deg/s
        imuWrite(0x1C, 0x08);   // accel +-4 g
        imuOk = true;
    }
    if (imuOk) Serial.printf("PASS  motion sensor: %s at 0x%02X\n", name, imuAddr);
    else if (saw6A || saw6B) Serial.printf("FAIL  something answers at 0x%02X but it isn't a sensor this firmware knows (ID 0x%02X)\n", imuAddr, who);
    else Serial.println("FAIL  no motion sensor: check the STEMMA QT cable is pushed fully in at both ends");

    // ---- 2. LEDs
    Serial.println("LED test: red, green, blue, white, then a dot from the bottom to the top");
    const uint8_t cols[4][3] = {{77, 0, 0}, {0, 77, 0}, {0, 0, 77}, {40, 40, 40}};
    for (int c = 0; c < 4; c++) {
        fillAll(cols[c][0], cols[c][1], cols[c][2]);
        delay(1200);
    }
    for (int i = 0; i < NUM_LEDS; i++) {
        strip.clear();
        strip.setPixelColor(i, 0, 120, 160);
        if (i > 0) strip.setPixelColor(i - 1, 0, 30, 40);
        strip.show();
        delay(25);
    }
    strip.clear();
    strip.setPixelColor(NUM_LEDS - 1, 0, 120, 160);
    strip.show();
    Serial.println("check  every LED lit in each colour, and the last LED (the far end) is lit now");
    delay(1500);
    Serial.println(imuOk ? "Live: tap the sensor for a green flash, tip it to see the bar shrink, press Boot for white"
                         : "Live: no sensor, so the strip blinks magenta. Press Boot for white");
}

void loop() {
    static uint32_t flashUntil = 0, lastPrint = 0;
    static uint8_t flashR = 0, flashG = 0, flashB = 0;
    static float bump = 0, tilt = 0, lastMag = 1;
    static int taps = 0;
    uint32_t now = millis();

    if (digitalRead(PIN_BUTTON) == LOW && now > flashUntil) {
        flashUntil = now + 300;
        flashR = 150; flashG = 150; flashB = 150;
        Serial.println("PASS  Boot button");
    }

    if (imuOk) {
        float ax, ay, az;
        if (readAccel(ax, ay, az)) {
            float mag = sqrtf(ax * ax + ay * ay + az * az);
            float d = fabsf(mag - lastMag);
            lastMag = mag;
            if (d > bump) bump = d;
            tilt = acosf(fmaxf(-1.0f, fminf(1.0f, az / (mag > 0.1f ? mag : 1)))) * 57.29578f;
            if (d > 0.35f && now > flashUntil + 200) {
                flashUntil = now + 250;
                flashR = 70; flashG = 242; flashB = 140;
                taps++;
                Serial.printf("PASS  tap %d seen (bump %.2f g)\n", taps, d);
            }
        }
    }

    if (now < flashUntil) {
        fillAll(flashR / 4, flashG / 4, flashB / 4);   // about 1 A
    } else if (!imuOk) {
        if ((now / 300) % 2) fillAll(40, 0, 30); else fillAll(0, 0, 0);
    } else {
        // a bar: full height when the sensor board lies flat, shorter as it tips
        int n = (int)(NUM_LEDS * fmaxf(0.0f, 1.0f - tilt / 90.0f));
        bool level = tilt < 10;
        for (int i = 0; i < NUM_LEDS; i++) {
            if (i < n) strip.setPixelColor(i, level ? 6 : 40, level ? 27 : 18, level ? 32 : 0);   // about 0.5 A
            else strip.setPixelColor(i, 0, 0, 0);
        }
        strip.show();
    }

    if (now - lastPrint >= 500) {
        lastPrint = now;
        if (imuOk) Serial.printf("tilt %5.1f deg   biggest bump %.2f g   taps %d\n", tilt, bump, taps);
        bump = 0;
    }
    delay(5);
}
