#include "tfluna.h"

#include <string.h>

bool TfParser::push(uint8_t b, TfFrame* out) {
  if (n_ == 0) {
    if (b == 0x59) buf_[n_++] = b;
    return false;
  }
  if (n_ == 1) {
    if (b == 0x59) buf_[n_++] = b;
    else n_ = 0;
    return false;
  }
  buf_[n_++] = b;
  if (n_ < 9) return false;
  n_ = 0;

  uint8_t sum = 0;
  for (int i = 0; i < 8; ++i) sum = (uint8_t)(sum + buf_[i]);
  if (sum != buf_[8]) {
    ++bad_;
    // Re-synchronise: the real frame may have started inside what we buffered
    // (e.g. a stray 0x59 just before the header). Keep from the next 59 59.
    for (int s = 1; s < 9; ++s) {
      if (buf_[s] == 0x59 && (s == 8 || buf_[s + 1] == 0x59)) {
        const int keep = 9 - s;
        memmove(buf_, buf_ + s, keep);
        n_ = (uint8_t)keep;
        break;
      }
    }
    return false;
  }
  out->dist = (uint16_t)(buf_[2] | (buf_[3] << 8));
  out->amp = (uint16_t)(buf_[4] | (buf_[5] << 8));
  const int16_t rawTemp = (int16_t)(buf_[6] | (buf_[7] << 8));
  out->tempC = (int16_t)(rawTemp / 8 - 256);
  return true;
}

static size_t finishCmd(uint8_t* out, size_t len) {
  uint8_t sum = 0;
  for (size_t i = 0; i + 1 < len; ++i) sum = (uint8_t)(sum + out[i]);
  out[len - 1] = sum;
  return len;
}

size_t tfCmdSetFrameRate(uint8_t* out, uint16_t hz) {
  out[0] = 0x5A;
  out[1] = 0x06;
  out[2] = 0x03;
  out[3] = (uint8_t)(hz & 0xFF);
  out[4] = (uint8_t)(hz >> 8);
  return finishCmd(out, 6);
}

size_t tfCmdSaveSettings(uint8_t* out) {
  out[0] = 0x5A;
  out[1] = 0x04;
  out[2] = 0x11;
  return finishCmd(out, 4);
}

void GateDetector::configure(uint16_t rangeCm, uint16_t minAmp, uint8_t blockFrames,
                             uint8_t clearFrames, int32_t latencyUs) {
  range_ = rangeCm;
  minAmp_ = minAmp;
  blockN_ = blockFrames < 1 ? 1 : blockFrames;
  clearN_ = clearFrames < 1 ? 1 : clearFrames;
  latencyUs_ = latencyUs;
  blocked_ = false;
  lastSampleBlocked_ = false;
  count_ = 0;
}

bool GateDetector::addSample(int64_t tUs, uint16_t dist, uint16_t amp, int64_t* breakUs) {
  bool sampleBlocked;
  if (amp == 0xFFFF) {
    // Over-exposed (something very close and shiny): keep the previous verdict.
    sampleBlocked = lastSampleBlocked_;
  } else {
    const bool valid = amp >= minAmp_ && dist > 0;
    lastValid_ = valid ? dist : 0;
    sampleBlocked = valid && dist <= range_;
  }
  lastSampleBlocked_ = sampleBlocked;

  if (!blocked_) {
    if (sampleBlocked) {
      if (count_ == 0) firstUs_ = tUs;
      if (++count_ >= blockN_) {
        blocked_ = true;
        count_ = 0;
        if (breakUs) *breakUs = firstUs_ - latencyUs_;
        return true;
      }
    } else {
      count_ = 0;
    }
  } else {
    if (!sampleBlocked) {
      if (++count_ >= clearN_) {
        blocked_ = false;
        count_ = 0;
      }
    } else {
      count_ = 0;
    }
  }
  return false;
}

uint16_t medianU16(uint16_t* v, size_t n) {
  if (n == 0) return 0;
  for (size_t i = 1; i < n; ++i) {  // insertion sort: n is small
    const uint16_t x = v[i];
    size_t j = i;
    while (j > 0 && v[j - 1] > x) {
      v[j] = v[j - 1];
      --j;
    }
    v[j] = x;
  }
  return v[n / 2];
}
