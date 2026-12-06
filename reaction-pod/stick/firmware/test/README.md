# Light Stick firmware tests

Run on a PC with g++ (no ESP32 needed):

```sh
cd stick/firmware/test
g++ -std=c++17 -O1 -Wall -Wextra -I../LightStick test_core.cpp -o test_core && ./test_core
g++ -std=gnu++17 -fsyntax-only -Wall -Wextra -Wno-unused-parameter -Imock -I../LightStick -x c++ ../LightStick/LightStick.ino
```

- `test_core.cpp` tests `stick_core.h`: the motion tracker, ground hits, rig hits, the bar veto, knock rejection, the shaking-rig threshold, tuning, the LED current cap, the drill and the messages. The IMU is simulated: a stick that tips over, and a pendulum on the rig, with sensor noise, gyro bias and the MPU-6050's 42 Hz filter.
- The second line compile-checks the sketch against `mock/`, small stand-ins for the ESP32 Arduino headers. It catches C++ mistakes, not mistakes in how the real libraries behave. Build for the real board in the Arduino IDE (see `stick/README.md`).
