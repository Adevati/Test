#pragma once
// ============================================================================
//  Gate Timer settings. Every gate runs this same software; you don't need
//  to change anything here for a normal build.
//
//  How the gates sort themselves out:
//    - The first gate you switch on becomes the FINISH gate. It makes the
//      Wi-Fi network the tablet joins and keeps the results.
//    - Every gate switched on after it becomes the START gate, then SPLIT 1-3.
//    - Each gate remembers its job. You can change it on the tablet (Setup).
// ============================================================================

// ---- Wi-Fi network for the tablet (made by the finish gate) ----------------
#define WIFI_NAME          "GateTimer"
#define WIFI_PASSWORD      "gatetimer"   // 8 or more characters
#define WIFI_MAX_TABLETS   4

// ---- Radio between the gates (ESP-NOW, no router needed) --------------------
#define RADIO_CHANNEL      1     // 1-13. The tablet's Wi-Fi uses the same channel.
#define NETWORK_ID         42    // 0-255. Change it if another Gate Timer runs nearby.
#define RADIO_LATENCY_US   600   // typical air time, subtracted from radio events

// ---- Wiring (ESP32 dev board) -----------------------------------------------
#define PIN_LIDAR_RX       16    // ESP32 RX2  <-  TF-Luna pin 3 (TXD)
#define PIN_LIDAR_TX       17    // ESP32 TX2  ->  TF-Luna pin 2 (RXD)
#define PIN_LED            2     // the small blue LED on most ESP32 boards
#define PIN_BOOT_BUTTON    0     // the BOOT button on the board

// ---- Beam (Benewake TF-Luna) -------------------------------------------------
#define LIDAR_FRAME_RATE_HZ     250   // TF-Luna maximum
#define LIDAR_DEFAULT_RANGE_CM  200   // anything closer than this breaks the beam
                                      // (200 cm = 6 ft 7 in). Change it on the tablet.
#define LIDAR_MIN_RANGE_CM      30
#define LIDAR_MAX_RANGE_CM      800
#define LIDAR_MIN_AMP           100   // weaker returns are unreliable (Benewake spec)
#define LIDAR_BLOCK_FRAMES      2     // blocked frames in a row to trigger (8 ms)
#define LIDAR_CLEAR_FRAMES      12    // clear frames in a row to re-arm (48 ms)
#define LIDAR_LATENCY_US        4000  // sensor + serial delay, subtracted from breaks

// ---- Timing rules ------------------------------------------------------------
#define MIN_RUN_MS          1000   // a finish sooner than this after the start is ignored
#define MIN_LAP_MS          2000   // one-gate mode: the gate ignores the runner this long
#define MIN_SPLIT_MS        300    // a split gate ignores the runner this long after the start
#define DEFAULT_MAX_RUN_S   120    // a run left going this long is cancelled (tablet: Setup)
#define LATE_FINISH_MS      10000  // a finish that beats a delayed start message still counts
                                   // if the start arrives within this time

// ---- Records -------------------------------------------------------------------
#define HISTORY_RUNS        1000   // runs kept on the finish gate (survive power-off)
#define RESULTS_SHOWN       100    // newest runs listed on the tablet (the download has all)
#define MAX_RUNNERS         32
#define MAX_BESTS           96     // best time per runner per course
