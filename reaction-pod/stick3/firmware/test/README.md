# Light Stick v3 firmware tests

Run on a PC with g++ (no ESP32 needed):

```sh
cd stick3/firmware/test
g++ -std=c++17 -O1 -Wall -Wextra -I../LightStick3 test_core.cpp -o test_core && ./test_core
g++ -std=c++17 -O1 -Wall -Wextra -DSENSOR_LSM6DS -I../LightStick3 test_core.cpp -o test_core && ./test_core
g++ -std=c++17 -O1 -Wall -Wextra -I../LightStick3 test_looks.cpp -o test_looks && ./test_looks
g++ -std=gnu++17 -fsyntax-only -Wall -Wextra -Wno-unused-parameter -Imock -I../LightStick3 -x c++ ../LightStick3/LightStick3.ino
g++ -std=gnu++17 -fsyntax-only -Wall -Wextra -Wno-unused-parameter -Imock -x c++ ../BenchTest/BenchTest.ino
```

- `test_core.cpp` tests `stick_core.h`, the hit detection and drills. These are the v2 stick's tests, unchanged: v3 keeps the same detection.
  - It covers the motion tracker, ground hits, rig hits, the bar veto, knock rejection and the shaking-rig threshold.
  - It also covers tuning, the LED current cap, the drill and the messages.
  - The motion sensor is simulated: a stick that tips over, and a pendulum on the rig. The simulation adds sensor noise, gyro bias and the MPU-6050's 42 Hz filter. Build it with `-DSENSOR_LSM6DS` to use the LSM6DSOX / LSM6DS3TR-C's wider 67 Hz filter instead: the same checks must pass.
- `test_looks.cpp` tests `looks.h`, what the 144-LED spiral shows: idle, target, countdown, hit, miss and the warnings.
  - It checks the three zones: the blade (LEDs 0-128), the 2 dark LEDs at the disc and the cap (131-143) in its own colour.
  - It also checks the target colours: none can be mistaken for hit green, miss red or countdown orange, and "mix" never repeats a colour.
  - It checks that no frame goes over the current cap, and prints the power bank run times.
- The last two lines compile-check the sketches against `mock/`, small stand-ins for the ESP32 Arduino and FreeRTOS headers.
  - This catches C++ mistakes, not mistakes in how the real libraries behave.
  - To build for the real board, use Verify in the Arduino IDE (see `stick3/README.md`).
