#pragma once
// The FINISH gate: its own beam is the finish line, and it runs the clock,
// the tablet's Wi-Fi network and web page, and the records.
#include <Preferences.h>
#include <stdint.h>

namespace hub {
void begin(Preferences* gatePrefs, uint16_t rangeCm);
void loop();
}  // namespace hub
