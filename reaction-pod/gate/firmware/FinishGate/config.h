// config.h - finish gate settings you might want to change.
// Pins follow gate/README.md (Wiring). Board: Seeed XIAO ESP32-C3.
#pragma once

// ---------------------------------------------------------------- pins
#define PIN_LEDS      D10     // panel 1 DIN, through a 330 ohm resistor
#define PIN_BUTTON    D1      // arcade button to GND (the other tab)
#define PIN_LUNA_RX   D2      // <- TF-Luna pin 3 (TXD)
#define PIN_LUNA_TX   D3      // -> TF-Luna pin 2 (RXD)

// ---------------------------------------------------------------- sensor and lane
#define LUNA_HZ       250     // TF-Luna frame rate (its default is 100)
#define LANE_MAX_CM   250     // beam reach: the TF-Luna's range on dark clothes in full sun
#define MIN_RUN_MS    1000    // crossings sooner than this after GO are ignored
#define MIN_LAP_MS    3000    // LAP mode: shortest lap

// ---------------------------------------------------------------- modes
#define SOLO_SHORT_S  15      // SOLO walk-back times: 15 s suits 20 yd, 30 s suits 40 yd
#define SOLO_LONG_S   30
#define SET_HOLD_MIN_MS 500   // SET is held for a random time in this range, then GO
#define SET_HOLD_MAX_MS 1500  // set both to 0 for a steady 3-2-1-GO

// ---------------------------------------------------------------- LEDs and power
#define LED_MAX_MA    2500    // current cap for both panels; with the XIAO and TF-Luna it stays under the bank's 3 A
#define LED_MA_PER_CH 14      // WS2812B at 5 V: mA per colour channel at full
#define LED_IDLE_MA   0.8f    // quiescent mA per LED, even when dark (512 LEDs: about 0.4 A)
#define BOOSTER_LEDS  0       // set to 1 if you add the one-LED signal booster (README, Troubleshooting)
