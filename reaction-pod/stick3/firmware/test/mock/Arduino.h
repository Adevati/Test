// Host stand-in for the Arduino-ESP32 3.x core: just enough to compile-check LightStick3.ino and BenchTest.ino.
#pragma once
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <string>
#include <functional>
#define ESP_IDF_VERSION_MAJOR 5
#define ESP_ARDUINO_VERSION_MAJOR 3
#define PROGMEM
typedef const char *PGM_P;
static const uint8_t D0 = 2, D1 = 3, D2 = 4, D3 = 5, D4 = 6, D5 = 7, D6 = 21, D7 = 20, D8 = 8, D9 = 9, D10 = 10;
#define constrain(amt, low, high) ((amt) < (low) ? (low) : ((amt) > (high) ? (high) : (amt)))
unsigned long millis();
void delay(uint32_t);
uint32_t analogReadMilliVolts(uint8_t pin);
long random(long howbig);
long random(long howsmall, long howbig);
class String {
  public:
    std::string s;
    String(const char *c = "") : s(c) {}
    long toInt() const { return atol(s.c_str()); }
    bool operator==(const char *c) const { return s == c; }
    const char *c_str() const { return s.c_str(); }
};
struct HWSerial {
    void begin(unsigned long) {}
    int printf(const char *, ...) { return 0; }
    size_t print(const char *) { return 0; }
    size_t println(const char *) { return 0; }
    size_t println(void) { return 0; }
    void flush() {}
};
#define LOW 0x0
#define HIGH 0x1
#define INPUT 0x01
#define INPUT_PULLUP 0x05
#define OUTPUT 0x03
void pinMode(uint8_t pin, uint8_t mode);
int digitalRead(uint8_t pin);
extern HWSerial Serial;
struct EspClass { void restart(); uint64_t getEfuseMac(); };
extern EspClass ESP;
