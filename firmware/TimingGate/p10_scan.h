#pragma once
// Converts the frame buffer into the four shift-register images of a chain of
// 1/4-scan HUB12 P10 panels. The byte order matches the well-tested Freetronics
// DMD library, which drives the common 32x16 single-colour P10 modules.
#include <stdint.h>
#include "frame_buffer.h"

static constexpr int kP10ScanBytes = FrameBuffer::kStride * 4;  // bytes per scan row

inline void p10BuildScan(const FrameBuffer& fb, uint8_t out[4][kP10ScanBytes],
                         bool swapPanels, bool activeLow) {
  const int stride = FrameBuffer::kStride;  // 4 bytes per panel
  const int panels = stride / 4;
  for (int s = 0; s < 4; ++s) {             // scan phase: rows s, s+4, s+8, s+12
    int k = 0;
    for (int i = 0; i < stride; ++i) {
      int src = i;
      if (swapPanels) src = (panels - 1 - i / 4) * 4 + (i % 4);
      const int rows[4] = {s + 12, s + 8, s + 4, s};
      for (int r : rows) {
        const uint8_t b = fb.rowByte(r, src);
        out[s][k++] = activeLow ? (uint8_t)~b : b;
      }
    }
  }
}
