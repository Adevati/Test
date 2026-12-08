#pragma once
// Benewake TF-Luna support: serial frame parser, command builders and the
// "virtual beam" detector. Pure C++ so it can be unit-tested on a PC.
//
// TF-Luna UART frame (115200 8N1, 9 bytes):
//   0x59 0x59 Dist_L Dist_H Amp_L Amp_H Temp_L Temp_H Checksum(low byte of sum)
// Dist is in cm. Amp is signal strength: below 100 the reading is unreliable,
// 65535 means over-exposed.
#include <stddef.h>
#include <stdint.h>

struct TfFrame {
  uint16_t dist;   // cm
  uint16_t amp;    // signal strength
  int16_t tempC;   // chip temperature
};

class TfParser {
 public:
  // Feed one byte. Returns true when a complete, valid frame was decoded.
  bool push(uint8_t b, TfFrame* out);
  uint32_t badChecksums() const { return bad_; }

 private:
  uint8_t buf_[9] = {};
  uint8_t n_ = 0;
  uint32_t bad_ = 0;
};

size_t tfCmdSetFrameRate(uint8_t* out, uint16_t hz);  // 6 bytes: 5A 06 03 LL HH SUM
size_t tfCmdSaveSettings(uint8_t* out);               // 4 bytes: 5A 04 11 6F

// Turns distance samples into beam-break events.
//  - "blocked" = a reliable return closer than the range setting
//  - a break needs N blocked frames in a row; the event is back-dated to the
//    first of them, so the filtering adds no timing error
//  - the gate re-arms after M clear frames in a row
class GateDetector {
 public:
  void configure(uint16_t rangeCm, uint16_t minAmp, uint8_t blockFrames,
                 uint8_t clearFrames, int32_t latencyUs);
  void setRange(uint16_t cm) { range_ = cm; }
  uint16_t range() const { return range_; }

  // Returns true on a new break; *breakUs = estimated time the beam was broken.
  bool addSample(int64_t tUs, uint16_t dist, uint16_t amp, int64_t* breakUs);

  bool blocked() const { return blocked_; }
  uint16_t lastValidDist() const { return lastValid_; }  // 0 = nothing in view

 private:
  uint16_t range_ = 250;
  uint16_t minAmp_ = 100;
  uint8_t blockN_ = 2;
  uint8_t clearN_ = 12;
  int32_t latencyUs_ = 0;
  bool blocked_ = false;
  bool lastSampleBlocked_ = false;
  uint8_t count_ = 0;
  int64_t firstUs_ = 0;
  uint16_t lastValid_ = 0;
};

// Median of v[0..n-1] (sorts v in place). Returns 0 for n == 0.
uint16_t medianU16(uint16_t* v, size_t n);
