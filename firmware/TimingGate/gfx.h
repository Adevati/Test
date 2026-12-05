#pragma once
// Drawing helpers: big 16-px "digital clock" characters and a 5x7 text font.
// Pure C++ so it can be unit-tested on a PC.
#include <stddef.h>
#include <stdint.h>
#include "frame_buffer.h"

namespace gfx {

// Big characters are 16 px tall. Digits, '-' and ' ' are 10 px wide,
// ':' and '.' are 2 px wide, and there is a 2 px gap between characters.
int bigTextWidth(const char* s);
void drawBigText(FrameBuffer& fb, int x, const char* s);
void drawBigTextRight(FrameBuffer& fb, int rightEdge, const char* s);  // ends at rightEdge-1
void drawBigTextCentered(FrameBuffer& fb, const char* s);

// 5x7 font (A-Z, 0-9, a few symbols), scale 1 (5x7) or 2 (10x14).
int smallTextWidth(const char* s, int scale);
void drawSmallText(FrameBuffer& fb, int x, int y, const char* s, int scale);
void drawSmallTextCentered(FrameBuffer& fb, int y, const char* s, int scale);

// Time strings for the big font.
// Final:   "9.87"  "12.34"  (hundredths below 100 s if SHOW_HUNDREDTHS)
//          "1:42.3" "12:05"
// Running: "12.3 " (trailing blank keeps the decimal point where the final
//          hundredths will appear), "1:42.3", "12:05"
void formatFinal(char* out, size_t n, uint32_t ms);
void formatRunning(char* out, size_t n, uint32_t ms);

}  // namespace gfx
