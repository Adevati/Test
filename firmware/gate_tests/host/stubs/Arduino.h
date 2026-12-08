// Host stand-in for the Arduino-ESP32 core: just enough to RUN hub.cpp on a PC
// (gate_tests/host). Nothing here is used on the real board.
#pragma once
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <string>

#define HIGH 1
#define LOW 0
#define INPUT 0x01
#define OUTPUT 0x03
#define INPUT_PULLUP 0x05
#define SERIAL_8N1 0x800001c
#define PROGMEM
typedef const char* PGM_P;

inline void pinMode(uint8_t, uint8_t) {}
inline void digitalWrite(uint8_t, uint8_t) {}
inline int digitalRead(uint8_t) { return HIGH; }
void delay(uint32_t ms);

class String {
 public:
  std::string s;
  String() {}
  String(const char* c) : s(c ? c : "") {}
  String(const std::string& x) : s(x) {}
  void reserve(size_t n) { s.reserve(n); }
  const char* c_str() const { return s.c_str(); }
  long toInt() const { return atol(s.c_str()); }
  size_t length() const { return s.size(); }
  String& operator+=(const char* c) { s += c; return *this; }
  String& operator+=(const String& o) { s += o.s; return *this; }
  String& operator+=(char c) { s += c; return *this; }
  bool operator==(const char* c) const { return s == c; }
  bool operator!=(const char* c) const { return s != c; }
};

class HardwareSerial {
 public:
  void begin(unsigned long, uint32_t = SERIAL_8N1, int8_t = -1, int8_t = -1) {}
  int available() { return 0; }
  int read() { return -1; }
  size_t write(const uint8_t*, size_t n) { return n; }
  size_t setRxBufferSize(size_t n) { return n; }
  size_t printf(const char* fmt, ...) __attribute__((format(printf, 2, 3))) {
    va_list a;
    va_start(a, fmt);
    int n = vfprintf(stderr, fmt, a);
    va_end(a);
    return n < 0 ? 0 : (size_t)n;
  }
  size_t println(const char* s) { return (size_t)fprintf(stderr, "%s\n", s); }
};
extern HardwareSerial Serial;
extern HardwareSerial Serial2;

class IPAddress {
 public:
  String toString() const { return String("192.168.4.1"); }
};

struct EspClass {
  [[noreturn]] void restart();
  uint64_t getEfuseMac() { return 0xC3B2A1000000ULL; }
};
extern EspClass ESP;
