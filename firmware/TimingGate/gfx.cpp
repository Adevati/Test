#include "gfx.h"

#include <stdio.h>
#include <string.h>

namespace gfx {
namespace {

constexpr int kDigitW = 10;
constexpr int kPunctW = 2;
constexpr int kGap = 2;

// 7-segment bit map: bit0=a(top) b(top right) c(bottom right) d(bottom)
// e(bottom left) f(top left) bit6=g(middle)
constexpr uint8_t kSeg[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};

struct Rect { int8_t x, y, w, h; };
// Segment rectangles inside a 10x16 cell, 2 px strokes.
constexpr Rect kSegRect[7] = {
    {0, 0, 10, 2},   // a
    {8, 0, 2, 9},    // b
    {8, 7, 2, 9},    // c
    {0, 14, 10, 2},  // d
    {0, 7, 2, 9},    // e
    {0, 0, 2, 9},    // f
    {0, 7, 10, 2},   // g
};

int bigCharWidth(char c) { return (c == ':' || c == '.') ? kPunctW : kDigitW; }

void drawBigChar(FrameBuffer& fb, int x, char c) {
  uint8_t segs = 0;
  if (c >= '0' && c <= '9') segs = kSeg[c - '0'];
  else if (c == '-') segs = 0x40;
  else if (c == ':') { fb.fillRect(x, 4, 2, 2); fb.fillRect(x, 10, 2, 2); return; }
  else if (c == '.') { fb.fillRect(x, 14, 2, 2); return; }
  for (int i = 0; i < 7; ++i)
    if (segs & (1 << i)) fb.fillRect(x + kSegRect[i].x, kSegRect[i].y, kSegRect[i].w, kSegRect[i].h);
}

// ---- 5x7 font ---------------------------------------------------------------
struct Glyph { char c; const char* rows[7]; };
const Glyph kFont[] = {
  {'A', {".###.", "#...#", "#...#", "#####", "#...#", "#...#", "#...#"}},
  {'B', {"####.", "#...#", "#...#", "####.", "#...#", "#...#", "####."}},
  {'C', {".###.", "#...#", "#....", "#....", "#....", "#...#", ".###."}},
  {'D', {"####.", "#...#", "#...#", "#...#", "#...#", "#...#", "####."}},
  {'E', {"#####", "#....", "#....", "####.", "#....", "#....", "#####"}},
  {'F', {"#####", "#....", "#....", "####.", "#....", "#....", "#...."}},
  {'G', {".###.", "#...#", "#....", "#.###", "#...#", "#...#", ".####"}},
  {'H', {"#...#", "#...#", "#...#", "#####", "#...#", "#...#", "#...#"}},
  {'I', {".###.", "..#..", "..#..", "..#..", "..#..", "..#..", ".###."}},
  {'J', {"..###", "...#.", "...#.", "...#.", "...#.", "#..#.", ".##.."}},
  {'K', {"#...#", "#..#.", "#.#..", "##...", "#.#..", "#..#.", "#...#"}},
  {'L', {"#....", "#....", "#....", "#....", "#....", "#....", "#####"}},
  {'M', {"#...#", "##.##", "#.#.#", "#.#.#", "#...#", "#...#", "#...#"}},
  {'N', {"#...#", "#...#", "##..#", "#.#.#", "#..##", "#...#", "#...#"}},
  {'O', {".###.", "#...#", "#...#", "#...#", "#...#", "#...#", ".###."}},
  {'P', {"####.", "#...#", "#...#", "####.", "#....", "#....", "#...."}},
  {'Q', {".###.", "#...#", "#...#", "#...#", "#.#.#", "#..#.", ".##.#"}},
  {'R', {"####.", "#...#", "#...#", "####.", "#.#..", "#..#.", "#...#"}},
  {'S', {".####", "#....", "#....", ".###.", "....#", "....#", "####."}},
  {'T', {"#####", "..#..", "..#..", "..#..", "..#..", "..#..", "..#.."}},
  {'U', {"#...#", "#...#", "#...#", "#...#", "#...#", "#...#", ".###."}},
  {'V', {"#...#", "#...#", "#...#", "#...#", "#...#", ".#.#.", "..#.."}},
  {'W', {"#...#", "#...#", "#...#", "#.#.#", "#.#.#", "#.#.#", ".#.#."}},
  {'X', {"#...#", "#...#", ".#.#.", "..#..", ".#.#.", "#...#", "#...#"}},
  {'Y', {"#...#", "#...#", ".#.#.", "..#..", "..#..", "..#..", "..#.."}},
  {'Z', {"#####", "....#", "...#.", "..#..", ".#...", "#....", "#####"}},
  {'0', {".###.", "#...#", "#..##", "#.#.#", "##..#", "#...#", ".###."}},
  {'1', {"..#..", ".##..", "..#..", "..#..", "..#..", "..#..", ".###."}},
  {'2', {".###.", "#...#", "....#", "...#.", "..#..", ".#...", "#####"}},
  {'3', {"#####", "...#.", "..#..", "...#.", "....#", "#...#", ".###."}},
  {'4', {"...#.", "..##.", ".#.#.", "#..#.", "#####", "...#.", "...#."}},
  {'5', {"#####", "#....", "####.", "....#", "....#", "#...#", ".###."}},
  {'6', {"..##.", ".#...", "#....", "####.", "#...#", "#...#", ".###."}},
  {'7', {"#####", "....#", "...#.", "..#..", ".#...", ".#...", ".#..."}},
  {'8', {".###.", "#...#", "#...#", ".###.", "#...#", "#...#", ".###."}},
  {'9', {".###.", "#...#", "#...#", ".####", "....#", "...#.", ".##.."}},
  {'-', {".....", ".....", ".....", "#####", ".....", ".....", "....."}},
  {':', {".....", ".##..", ".##..", ".....", ".##..", ".##..", "....."}},
  {'.', {".....", ".....", ".....", ".....", ".....", ".##..", ".##.."}},
  {'%', {"##...", "##..#", "...#.", "..#..", ".#...", "#..##", "...##"}},
  {'!', {"..#..", "..#..", "..#..", "..#..", "..#..", ".....", "..#.."}},
  {'*', {".....", "#.#.#", ".###.", "#####", ".###.", "#.#.#", "....."}},
  {'+', {".....", "..#..", "..#..", "#####", "..#..", "..#..", "....."}},
};

const Glyph* findGlyph(char c) {
  if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
  for (const Glyph& g : kFont)
    if (g.c == c) return &g;
  return nullptr;  // space or unknown: blank
}

}  // namespace

int bigTextWidth(const char* s) {
  int w = 0;
  for (const char* p = s; *p; ++p) w += bigCharWidth(*p) + (p[1] ? kGap : 0);
  return w;
}

void drawBigText(FrameBuffer& fb, int x, const char* s) {
  for (const char* p = s; *p; ++p) {
    drawBigChar(fb, x, *p);
    x += bigCharWidth(*p) + kGap;
  }
}

void drawBigTextRight(FrameBuffer& fb, int rightEdge, const char* s) {
  drawBigText(fb, rightEdge - bigTextWidth(s), s);
}

void drawBigTextCentered(FrameBuffer& fb, const char* s) {
  drawBigText(fb, (FrameBuffer::kWidth - bigTextWidth(s)) / 2, s);
}

int smallTextWidth(const char* s, int scale) {
  const int n = (int)strlen(s);
  return n == 0 ? 0 : n * 6 * scale - scale;
}

void drawSmallText(FrameBuffer& fb, int x, int y, const char* s, int scale) {
  for (const char* p = s; *p; ++p, x += 6 * scale) {
    const Glyph* g = findGlyph(*p);
    if (!g) continue;
    for (int r = 0; r < 7; ++r)
      for (int c = 0; c < 5; ++c)
        if (g->rows[r][c] == '#') fb.fillRect(x + c * scale, y + r * scale, scale, scale);
  }
}

void drawSmallTextCentered(FrameBuffer& fb, int y, const char* s, int scale) {
  drawSmallText(fb, (FrameBuffer::kWidth - smallTextWidth(s, scale)) / 2, y, s, scale);
}

static void formatTenths(char* out, size_t n, uint32_t ms) {
  const unsigned tenths = (ms / 100) % 10;
  const unsigned secs = ms / 1000;
  if (ms < 60000) {
    snprintf(out, n, "%u.%u", secs, tenths);
  } else if (ms < 600000) {
    snprintf(out, n, "%u:%02u.%u", secs / 60, secs % 60, tenths);
  } else {
    unsigned mins = secs / 60;
    if (mins > 99) mins = 99;
    snprintf(out, n, "%u:%02u", mins, secs % 60);
  }
}

void formatFinal(char* out, size_t n, uint32_t ms) {
#if SHOW_HUNDREDTHS
  if (ms < 100000) {
    snprintf(out, n, "%u.%02u", (unsigned)(ms / 1000), (unsigned)((ms % 1000) / 10));
    return;
  }
#endif
  formatTenths(out, n, ms);
}

void formatRunning(char* out, size_t n, uint32_t ms) {
#if SHOW_HUNDREDTHS
  if (ms < 100000) {
    snprintf(out, n, "%u.%u ", (unsigned)(ms / 1000), (unsigned)((ms / 100) % 10));
    return;
  }
#endif
  formatTenths(out, n, ms);
}

}  // namespace gfx
