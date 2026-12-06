// config.h - Light Stick settings you might want to change.
// Pins follow stick/README.md (Wiring). Board: Seeed XIAO ESP32-C3.
#pragma once

// ---------------------------------------------------------------- pins
#define PIN_STRIP_1   D2      // strip DIN, each through its own 330 ohm resistor
#define PIN_STRIP_2   D3
#define PIN_STRIP_3   D10
#define PIN_SDA       D4      // GY-521 SDA
#define PIN_SCL       D5      // GY-521 SCL
#define PIN_BATT      D1      // middle of the 220k / 220k divider on the switched battery +

// ---------------------------------------------------------------- LEDs
#define LEDS_PER_STRIP 35     // 144/m: 35 LEDs = 243 mm
#define CROWN_LEDS     3      // the top 3 LEDs of each strip sit on the crown spine
#define LED_MAX_MA     1200   // current cap for all 105 LEDs (the 18650 and its PCB stay cool)
#define LED_MA_PER_CH  13     // WS2812B at about 4 V: mA per colour channel at full
#define LED_IDLE_MA    0.6f   // quiescent mA per LED, even when dark

// ---------------------------------------------------------------- battery (volts at the cell)
#define BATT_LOW_V     3.50f  // LEDs go dark and the stick drops out of drills
#define BATT_CUTOFF_V  3.30f  // stick goes to sleep until switched off and on
#define BATT_NONE_V    1.00f  // below this the divider isn't fitted: no gauge

// ---------------------------------------------------------------- radio and phone page
#define WIFI_SSID      "LightSticks"
#define WIFI_PASS      "ninja1234"   // 8+ characters; change it if you like
#define WIFI_CHANNEL   6             // every stick and the phone page use this channel

// ---------------------------------------------------------------- drills (phone page defaults)
#define DEFAULT_HITS   10
#define DEFAULT_AGE    1             // 0: ages 6-8, 1: ages 9-14, 2: adults
