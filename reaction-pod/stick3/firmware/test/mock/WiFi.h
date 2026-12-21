#pragma once
#include "Arduino.h"
typedef enum { WIFI_OFF = 0, WIFI_STA = 1, WIFI_AP = 2, WIFI_AP_STA = 3 } wifi_mode_t;
struct STAClass { bool started(); };
class WiFiClass {
  public:
    STAClass STA;
    void setSleep(bool);
    bool mode(wifi_mode_t);
    bool disconnect(bool wifioff = false, bool eraseap = false);
    uint8_t *macAddress(uint8_t *mac);
    bool softAP(const char *ssid, const char *passphrase = NULL, int channel = 1, int ssid_hidden = 0, int max_connection = 4);
};
extern WiFiClass WiFi;
