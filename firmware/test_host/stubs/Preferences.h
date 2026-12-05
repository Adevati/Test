#pragma once
#include <stddef.h>
#include <stdint.h>
class Preferences {
 public:
  bool begin(const char* name, bool readOnly = false, const char* partition = nullptr);
  uint8_t getUChar(const char* key, uint8_t def = 0);
  size_t putUChar(const char* key, uint8_t v);
  uint16_t getUShort(const char* key, uint16_t def = 0);
  size_t putUShort(const char* key, uint16_t v);
};
