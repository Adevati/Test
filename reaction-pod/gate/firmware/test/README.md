# Finish gate firmware tests

Run on a PC with g++ (no ESP32 needed):

```sh
cd gate/firmware/test
g++ -std=c++17 -O1 -Wall -Wextra -I../FinishGate test_gate.cpp -o test_gate && ./test_gate
g++ -std=gnu++17 -fsyntax-only -Wall -Wextra -Wno-unused-parameter -Imock -I../FinishGate -x c++ ../FinishGate/FinishGate.ino
```

- `test_gate.cpp` tests `gate_core.h`:
  - the TF-Luna frame reader
  - lane learning: an open field, fences near and far, a patchy dark fence, passers-by, someone standing in the lane
  - crossings: fast runners, glitches and lingerers
  - the button
  - the RACE, SOLO and LAP modes
  - time formatting, the fonts, what the panels show
  - the panel layouts and the current cap
  - 40 timed runs end to end
- The sensor is simulated at 250 Hz, with noise and weak returns, and frames arrive in bursts while the panels update, as they do on the board. The end-to-end runs check that each time is within 0 to +8 ms of the truth.
- The second line compile-checks the sketch against `mock/`, small stand-ins for the ESP32 Arduino headers. It catches C++ mistakes, not mistakes in how the real libraries behave. Build for the real board in the Arduino IDE (see `gate/README.md`).
