#pragma once
// The TF-Luna, read by its own high-priority task so that a slow web request
// on the finish gate can never delay or blur a beam break.
#include <stdint.h>

namespace sensor {
void begin(uint16_t rangeCm);
void setRange(uint16_t cm);
uint16_t range();
bool popBreak(int64_t* tUs);  // next beam break (esp_timer time), if any
bool blocked();
uint16_t distCm();            // what the beam sees right now, 0 = nothing
uint16_t amp();
bool lidarOk();               // frames arrived in the last half second
}  // namespace sensor
