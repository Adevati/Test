#pragma once
// ESP-NOW broadcast radio. No pairing or MAC addresses needed: every unit with
// the same NETWORK_ID and RADIO_CHANNEL hears every other unit.
#include <stdint.h>

#include "protocol.h"

struct RxItem {
  Packet pkt;
  int64_t rxUs;  // esp_timer time the packet arrived
};

namespace radio {
bool begin();
void prepare(Packet& p, uint8_t type);  // fills header + this unit's id
bool send(const Packet& p);
bool receive(RxItem* out);               // non-blocking
uint32_t nodeId();
}  // namespace radio
