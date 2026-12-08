#pragma once
// ESP-NOW broadcast radio. No pairing or MAC addresses: every gate with the same
// NETWORK_ID and RADIO_CHANNEL hears every other gate. The finish gate also
// runs the tablet's Wi-Fi network on the same channel.
#include <stdint.h>

#include "protocol.h"

struct RxItem {
  Packet pkt;
  int64_t rxUs;  // esp_timer time the packet arrived
};

namespace radio {
bool begin(bool withAccessPoint);
void prepare(Packet& p, uint8_t type);  // fills the header and this gate's id
bool send(const Packet& p);
bool receive(RxItem* out);              // non-blocking
uint32_t nodeId();                      // last 3 bytes of this board's MAC address
}  // namespace radio
