#pragma once
// 1-bit frame buffer for the whole LED sign. Pure C++ (no Arduino calls) so it
// can be unit-tested on a PC.
#include <stdint.h>
#include <string.h>
#include "config.h"

class FrameBuffer {
 public:
  static constexpr int kWidth = 32 * PANELS_WIDE;
  static constexpr int kHeight = 16;
  static constexpr int kStride = kWidth / 8;  // bytes per row

  FrameBuffer() { clear(); }
  void clear() { memset(px_, 0, sizeof(px_)); }

  void set(int x, int y, bool on = true) {
    if (x < 0 || y < 0 || x >= kWidth || y >= kHeight) return;
    const uint8_t m = 0x80 >> (x & 7);
    if (on) px_[y][x >> 3] |= m;
    else px_[y][x >> 3] &= (uint8_t)~m;
  }
  bool get(int x, int y) const {
    if (x < 0 || y < 0 || x >= kWidth || y >= kHeight) return false;
    return (px_[y][x >> 3] & (0x80 >> (x & 7))) != 0;
  }
  void fillRect(int x, int y, int w, int h, bool on = true) {
    for (int yy = y; yy < y + h; ++yy)
      for (int xx = x; xx < x + w; ++xx) set(xx, yy, on);
  }
  int litCount() const {
    int n = 0;
    for (int y = 0; y < kHeight; ++y)
      for (int i = 0; i < kStride; ++i) n += __builtin_popcount(px_[y][i]);
    return n;
  }
  // Byte i of row y holds pixels x = 8i .. 8i+7, most significant bit = leftmost.
  uint8_t rowByte(int y, int i) const { return px_[y][i]; }

 private:
  uint8_t px_[kHeight][kStride];
};
