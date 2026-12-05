#pragma once
// Pin map for an ESP32-WROOM-32 DevKit (30-pin or 38-pin, the GPIO numbers are
// printed next to the pins: D16, D17, ... or IO16, IO17, ...).

// ---- used by both units ----
#define PIN_LIDAR_RX     16   // ESP32 RX2  <- TF-Luna pin 3 (TXD)
#define PIN_LIDAR_TX     17   // ESP32 TX2  -> TF-Luna pin 2 (RXD)
#define PIN_AUX          25   // aux input to GND: remote relay, button, pad (gate head: 3.5 mm jack TIP via 1k)
#define PIN_ONBOARD_LED   2   // blue LED found on most DevKits
#define PIN_BOOT_BTN      0   // BOOT button on the DevKit

// ---- gate head only ----
#define PIN_GATE_LED      4   // external status LED: GPIO4 -> 220R -> LED -> GND

// ---- display unit only ----
#define PIN_P10_DATA     23   // HUB12 pin 12  "R"            (via 74HCT245)
#define PIN_P10_CLK      18   // HUB12 pin 8   "CLK"          (via 74HCT245)
#define PIN_P10_LAT      21   // HUB12 pin 10  "SCLK/STB/LAT" (via 74HCT245)
#define PIN_P10_OE       22   // HUB12 pin 1   "OE"           (via 74HCT245)
#define PIN_P10_A        32   // HUB12 pin 2   "A"            (via 74HCT245)
#define PIN_P10_B        33   // HUB12 pin 4   "B"            (via 74HCT245)
#define PIN_BUZZER        4   // optional beeper: buzzer-module I/O pin, or 1k -> NPN base (SFM-27)
#define PIN_BTN_START    27   // START/STOP button to GND
#define PIN_BTN_MODE     14   // MODE button to GND
