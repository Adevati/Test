// Minimal stand-in for the Arduino-ESP32 core, only so the firmware can be
// compile-checked on a PC. Nothing here runs on real hardware.
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "esp_arduino_version.h"
#include "freertos/FreeRTOS.h"

#define HIGH 1
#define LOW 0
#define INPUT 0x01
#define OUTPUT 0x03
#define INPUT_PULLUP 0x05
#define SERIAL_8N1 0x800001c

void pinMode(uint8_t pin, uint8_t mode);
void digitalWrite(uint8_t pin, uint8_t val);
int digitalRead(uint8_t pin);
void delay(uint32_t ms);
bool setCpuFrequencyMhz(uint32_t mhz);
long random(long howsmall, long howbig);

class HardwareSerial {
 public:
  void begin(unsigned long baud, uint32_t config = SERIAL_8N1, int8_t rx = -1, int8_t tx = -1);
  int available();
  int read();
  size_t write(const uint8_t* buf, size_t n);
  size_t printf(const char* fmt, ...) __attribute__((format(printf, 2, 3)));
  size_t println(const char* s);
  size_t setRxBufferSize(size_t n);
};
extern HardwareSerial Serial;
extern HardwareSerial Serial2;

#if ESP_ARDUINO_VERSION_MAJOR >= 3
bool ledcAttach(uint8_t pin, uint32_t freq, uint8_t resolution);
bool ledcWrite(uint8_t pin, uint32_t duty);
#else
uint32_t ledcSetup(uint8_t channel, uint32_t freq, uint8_t resolution_bits);
void ledcAttachPin(uint8_t pin, uint8_t channel);
void ledcWrite(uint8_t channel, uint32_t duty);
#endif
