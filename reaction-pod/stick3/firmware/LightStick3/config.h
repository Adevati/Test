// config.h - Light Stick v3 settings you might want to change.
// Board: Adafruit Mini Sparkle Motion with terminal block (ESP32, product 6314). Wiring: stick3/README.md.
#pragma once

// ---------------------------------------------------------------- what it's in
#ifndef RING
#define RING          0       // 0: a Light Stick. 1: a bevel halo ring (disc/bevel.scad): set this to 1
#endif                        // before you upload to a ring. Sticks and rings work together in one drill.

// ---------------------------------------------------------------- pins (Mini Sparkle Motion)
#define PIN_STRIP     33      // terminal block "33": the board shifts it to 5 V for the strip
#define PIN_SDA       19      // STEMMA QT port: the motion sensor plugs in here
#define PIN_SCL       22

// ---------------------------------------------------------------- LEDs
#define NUM_LEDS      144     // one uncut 1 m strip of 144/m: a spiral in the stick, two turns in the ring
#define CAP_LEDS      13      // stick: the top 13 (131-143) are inside the cap (stick3.scad "info")
#define GAP_LEDS      2       // the 2 under them (129, 130) sit at the disc between blade and cap: always dark
#define CAP_COLOR     3       // the cap's own colour (a ring: its idle glow at 12 o'clock): 0 cyan, 1 blue,
                              // 2 purple, 3 pink, 4 orange, 5 the target colour. Give each its own if you like.
#define LED_MAX_MA    1500    // cap for the strip. The power bank gives 3 A at 5 V; the board and radio use about 0.11 A
#define LED_MA_PER_CH 15      // WS2812B at 5 V: mA per colour channel at full
#define LED_IDLE_MA   0.6f    // quiescent mA per LED, even when dark

// ---------------------------------------------------------------- radio and phone page
#define WIFI_SSID      "LightSticks"
#define WIFI_PASS      "ninja1234"   // 8+ characters; change it if you like
#define WIFI_CHANNEL   6             // every stick and the phone page use this channel

// ---------------------------------------------------------------- drills (phone page defaults)
#define DEFAULT_HITS   10
#define DEFAULT_AGE    1             // 0: ages 6-8, 1: ages 9-14, 2: adults
#define DEFAULT_COLOR  0             // target colour: 0 cyan, 1 blue, 2 purple, 3 pink, 4 orange, 5 mix
