// config.h - Light Stick v3 settings you might want to change.
// Board: Adafruit Sparkle Motion (ESP32). Wiring: stick3/README.md.
#pragma once

// ---------------------------------------------------------------- pins (Sparkle Motion)
#define PIN_STRIP     21      // terminal block "21": the board shifts it to 5 V for the strip
#define PIN_SDA       14      // STEMMA QT port: the MPU-6050 plugs in here
#define PIN_SCL       13

// ---------------------------------------------------------------- LEDs
#define NUM_LEDS      144     // one uncut 1 m strip of 144/m, wound in a spiral, input at the bottom
#define CROWN_LEDS    13      // the top turn of the spiral: about 12.6 LEDs a turn (stick3.scad "info")
#define LED_MAX_MA    1500    // cap for the strip. The power bank gives 2.4 A; the board and radio use about 0.15 A
#define LED_MA_PER_CH 15      // WS2812B at 5 V: mA per colour channel at full
#define LED_IDLE_MA   0.6f    // quiescent mA per LED, even when dark

// ---------------------------------------------------------------- radio and phone page
#define WIFI_SSID      "LightSticks"
#define WIFI_PASS      "ninja1234"   // 8+ characters; change it if you like
#define WIFI_CHANNEL   6             // every stick and the phone page use this channel

// ---------------------------------------------------------------- drills (phone page defaults)
#define DEFAULT_HITS   10
#define DEFAULT_AGE    1             // 0: ages 6-8, 1: ages 9-14, 2: adults
#define DEFAULT_COLOR  0             // target colour: 0 cyan, 1 blue, 2 purple, 3 pink, 4 white, 5 mix
