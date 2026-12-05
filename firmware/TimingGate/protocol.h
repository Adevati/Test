#pragma once
// Radio packet shared by the display unit and the gate heads (ESP-NOW broadcast).
#include <stdint.h>

#define TG_MAGIC   0x4754   // "TG"
#define TG_VERSION 1

enum MsgType : uint8_t {
  MSG_STATUS = 1,   // gate -> display, 5x per second (link + live sensor state)
  MSG_EVENT  = 2,   // gate -> display, repeated until acknowledged
  MSG_ACK    = 3,   // display -> gate
  MSG_BEACON = 4,   // display -> everyone, 2x per second
};

enum Role : uint8_t { ROLE_START = 0, ROLE_FINISH = 1 };

enum EventKind : uint8_t {
  EV_NONE = 0,
  EV_BEAM = 1,         // LiDAR "beam" broken
  EV_AUX_PRESS = 2,    // button / pad / mat pressed
  EV_AUX_RELEASE = 3,  // button / pad / mat released
};

// MSG_STATUS flags
#define SF_BLOCKED   0x01   // beam currently blocked
#define SF_AUX_DOWN  0x02   // aux switch currently pressed
#define SF_LIDAR_OK  0x04   // LiDAR frames are arriving
#define SF_LINKED    0x08   // gate hears the display

struct __attribute__((packed)) Packet {
  uint16_t magic;
  uint8_t  version;
  uint8_t  netId;
  uint8_t  type;      // MsgType
  uint8_t  role;      // sender's Role (gates)
  uint8_t  event;     // EventKind (MSG_EVENT)
  uint8_t  flags;     // SF_* (MSG_STATUS)
  uint32_t nodeId;    // gate id: sender of STATUS/EVENT, target of ACK
  uint16_t seq;       // event sequence number (EVENT/ACK)
  uint16_t distCm;    // live distance (STATUS)
  uint16_t rangeCm;   // detection range (STATUS)
  uint16_t reserved;
  uint32_t ageUs;     // EVENT: microseconds from the event to this transmission
};
static_assert(sizeof(Packet) == 24, "Packet layout changed");
