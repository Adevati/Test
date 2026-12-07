// Prints what the board shows in each state, from the firmware's own render(), for tools/gate_preview.py.
//   g++ -std=c++17 -I../FinishGate preview.cpp -o preview && ./preview > frames.txt
#include <cstdio>
#include "gate_core.h"
using namespace fg;

static void dump(const char *name, const Screen &s) {
    printf("%s\n", name);
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) printf("%02x%02x%02x ", s.px[y][x].r, s.px[y][x].g, s.px[y][x].b);
        printf("\n");
    }
}

int main() {
    Screen s;
    Lane lane;
    for (uint32_t t = 0; t < 3000; t += 4) lane.update(t, 0, 10);    // open field, sensor alive
    Gate g;
    render(s, g, lane, 3000, 0); dump("ready", s);
    g.mode = SOLO_SHORT;
    g.button(SHORT, 3000);
    render(s, g, lane, 3000 + 3500, 0); dump("walk", s);
    g.tick(15001); g.tick(15002);
    render(s, g, lane, 15100, 0); dump("three", s);
    g.tick(18001);
    render(s, g, lane, 18100, 0); dump("set", s);
    g.tick(19600); g.goShown(19615);
    render(s, g, lane, 19620, 0); dump("go", s);
    render(s, g, lane, 19615 + 8350, 0); dump("running", s);
    g.crossing(19615 + 9876);
    render(s, g, lane, 19615 + 9876 + 3000, 0); dump("best", s);
    g.last.best = false;
    render(s, g, lane, 19615 + 9876 + 3000, 0); dump("result", s);
    return 0;
}
