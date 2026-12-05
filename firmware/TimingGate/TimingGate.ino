// DIY LiDAR Timing Gate
// ---------------------
// One sketch for both kinds of unit. Before uploading, open config.h and set
//   #define BUILD_DISPLAY_UNIT 1   for the LED scoreboard / base unit
//   #define BUILD_DISPLAY_UNIT 0   for each LiDAR gate head
// Board: "ESP32 Dev Module". See README.md for wiring and setup.
#include "app.h"

void setup() { appSetup(); }

void loop() { appLoop(); }
