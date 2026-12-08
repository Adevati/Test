#pragma once
#include "Arduino.h"
#define WIFI_STA 1
#define WIFI_AP 2
class WiFiClass {
 public:
  void persistent(bool) {}
  void mode(int) {}
  bool softAP(const char*, const char* = nullptr, int = 1, int = 0, int = 4) { return true; }
  IPAddress softAPIP() { return IPAddress(); }
  int softAPgetStationNum() { return 1; }
  void disconnect() {}
};
extern WiFiClass WiFi;
