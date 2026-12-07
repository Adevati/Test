#pragma once
#include "Arduino.h"
class Preferences {
  public:
    bool begin(const char *name, bool readOnly = false, const char *partition_label = NULL);
    void end();
    size_t putBool(const char *key, bool value);
    bool getBool(const char *key, bool defaultValue = false);
    size_t putUChar(const char *key, uint8_t value);
    uint8_t getUChar(const char *key, uint8_t defaultValue = 0);
    size_t putUShort(const char *key, uint16_t value);
    uint16_t getUShort(const char *key, uint16_t defaultValue = 0);
    size_t putBytes(const char *key, const void *value, size_t len);
    size_t getBytes(const char *key, void *buf, size_t maxLen);
};
