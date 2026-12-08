#pragma once
// A START or SPLIT gate: it time-stamps its beam breaks and radios them to the
// finish gate, repeating each one until the finish gate confirms it.
#include <Preferences.h>
#include <stdint.h>

namespace node {
void begin(Preferences* gatePrefs, uint8_t role, uint16_t rangeCm, bool radioStarted);
void loop();
}  // namespace node
