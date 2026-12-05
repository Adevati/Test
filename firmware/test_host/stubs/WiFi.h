#pragma once
#include <stdint.h>
typedef enum { WIFI_OFF = 0, WIFI_STA = 1, WIFI_AP = 2, WIFI_AP_STA = 3 } wifi_mode_t;
class WiFiClass {
 public:
  void persistent(bool p);
  bool mode(wifi_mode_t m);
  bool disconnect(bool wifioff = false, bool eraseap = false);
  uint8_t* macAddress(uint8_t* mac);
};
extern WiFiClass WiFi;
