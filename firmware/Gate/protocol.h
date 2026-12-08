#pragma once
// Radio packet shared by every gate (ESP-NOW broadcast on RADIO_CHANNEL).
// A future add-on, such as a big LED board, only has to listen to MSG_BEACON:
// it carries the clock state, the running time and the result.
#include <stdint.h>

#define GT_MAGIC   0x5447   // "GT"
#define GT_VERSION 2

enum MsgType : uint8_t {
  MSG_BEACON = 1,  // finish gate -> everyone, 2x per second and on every change
  MSG_STATUS = 2,  // other gates -> finish gate, 5x per second (10x in setup)
  MSG_EVENT  = 3,  // other gates -> finish gate: beam broken, repeated until ACKed
  MSG_ACK    = 4,  // finish gate -> one gate
  MSG_CONFIG = 5,  // finish gate -> one gate: its job and beam range
};

enum GateRole : uint8_t {
  ROLE_NONE = 0,    // not assigned yet
  ROLE_FINISH = 1,  // runs the Wi-Fi and the clock
  ROLE_START = 2,
  ROLE_SPLIT1 = 3,
  ROLE_SPLIT2 = 4,
  ROLE_SPLIT3 = 5,
};
#define ROLE_COUNT 6

// MSG_STATUS flags
#define SF_BLOCKED   0x01   // beam blocked right now
#define SF_LIDAR_OK  0x02   // LiDAR frames are arriving
#define SF_LINKED    0x04   // this gate hears the finish gate

// MSG_BEACON flags
#define BF_SETUP     0x01   // the tablet's Setup screen is open: send status faster
#define BF_PB        0x02   // the shown result is a personal best

// MSG_BEACON arg: clock state
#define CLOCK_READY   0
#define CLOCK_RUNNING 1
#define CLOCK_DONE    2

struct __attribute__((packed)) Packet {
  uint16_t magic;
  uint8_t  version;
  uint8_t  netId;
  uint8_t  type;      // MsgType
  uint8_t  role;      // sender's GateRole (STATUS, EVENT); new role (CONFIG)
  uint8_t  flags;     // SF_* (STATUS), BF_* (BEACON)
  uint8_t  arg;       // BEACON: clock state
  uint32_t nodeId;    // sender (BEACON, STATUS, EVENT) or target (ACK, CONFIG)
  uint16_t seq;       // EVENT/ACK: event number. BEACON: finished-run counter
  uint16_t distCm;    // STATUS: what the beam sees (0 = nothing)
  uint16_t rangeCm;   // STATUS: current range. CONFIG: new range
  uint16_t amp;       // STATUS: signal strength
  uint32_t value;     // EVENT: microseconds from the break to this transmission
                      // BEACON: running time or result, in ms
  uint32_t hubId;     // ACK, CONFIG: the finish gate that sent it
};
static_assert(sizeof(Packet) == 28, "Packet layout changed");
