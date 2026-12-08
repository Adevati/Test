#include "radio.h"

#include <Arduino.h>
#include <WiFi.h>
#include <esp_idf_version.h>
#include <esp_now.h>
#include <esp_timer.h>
#include <esp_wifi.h>
#include <string.h>

#include "config.h"

namespace {

QueueHandle_t rxQueue = nullptr;
uint32_t myId = 0;
const uint8_t kBroadcast[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

void handleRx(const uint8_t* data, int len) {
  const int64_t now = esp_timer_get_time();  // timestamp first, everything else after
  if (len != (int)sizeof(Packet) || rxQueue == nullptr) return;
  RxItem it;
  memcpy(&it.pkt, data, sizeof(Packet));
  it.rxUs = now;
  if (it.pkt.magic != GT_MAGIC || it.pkt.version != GT_VERSION || it.pkt.netId != NETWORK_ID) return;
  xQueueSend(rxQueue, &it, 0);
}

// The receive-callback signature changed in ESP-IDF 5 (Arduino-ESP32 core 3.x).
#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 0, 0)
void onRecv(const esp_now_recv_info_t* info, const uint8_t* data, int len) {
  (void)info;
  handleRx(data, len);
}
#else
void onRecv(const uint8_t* mac, const uint8_t* data, int len) {
  (void)mac;
  handleRx(data, len);
}
#endif

}  // namespace

bool radio::begin(bool withAccessPoint) {
  rxQueue = xQueueCreate(32, sizeof(RxItem));

  const uint64_t mac = ESP.getEfuseMac();  // byte 0 of the MAC is the lowest byte
  myId = (uint32_t)(((mac >> 24) & 0xFF) << 16 | ((mac >> 32) & 0xFF) << 8 | ((mac >> 40) & 0xFF));

  WiFi.persistent(false);
  wifi_interface_t ifx;
  if (withAccessPoint) {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(WIFI_NAME, WIFI_PASSWORD, RADIO_CHANNEL, 0, WIFI_MAX_TABLETS);
    ifx = WIFI_IF_AP;
  } else {
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    esp_wifi_set_promiscuous(true);
    esp_wifi_set_channel(RADIO_CHANNEL, WIFI_SECOND_CHAN_NONE);
    esp_wifi_set_promiscuous(false);
    ifx = WIFI_IF_STA;
  }
  esp_wifi_set_ps(WIFI_PS_NONE);  // keep the receiver awake: lowest latency
  esp_wifi_set_max_tx_power(80);  // 20 dBm

  if (esp_now_init() != ESP_OK) return false;
  esp_now_register_recv_cb(onRecv);

  esp_now_peer_info_t peer;
  memset(&peer, 0, sizeof(peer));
  memcpy(peer.peer_addr, kBroadcast, 6);
  peer.channel = RADIO_CHANNEL;
  peer.ifidx = ifx;
  peer.encrypt = false;
  return esp_now_add_peer(&peer) == ESP_OK;
}

void radio::prepare(Packet& p, uint8_t type) {
  memset(&p, 0, sizeof(p));
  p.magic = GT_MAGIC;
  p.version = GT_VERSION;
  p.netId = NETWORK_ID;
  p.type = type;
  p.nodeId = myId;
}

bool radio::send(const Packet& p) {
  return esp_now_send(kBroadcast, reinterpret_cast<const uint8_t*>(&p), sizeof(p)) == ESP_OK;
}

bool radio::receive(RxItem* out) {
  return rxQueue != nullptr && xQueueReceive(rxQueue, out, 0) == pdTRUE;
}

uint32_t radio::nodeId() { return myId; }
