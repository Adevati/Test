#pragma once
// ============================================================================
//  DIY LiDAR Timing Gate - user configuration
//  Everything you are likely to tweak lives in this one file.
// ============================================================================

// ---- 1. Which unit are you flashing? ---------------------------------------
//   1 = DISPLAY / BASE unit (the red LED scoreboard)
//   0 = GATE HEAD (LiDAR sensor unit on a pole)
// PlatformIO users: the [env:display] and [env:gate] targets set this for you.
#ifndef BUILD_DISPLAY_UNIT
#define BUILD_DISPLAY_UNIT 1
#endif

// ---- 1b. Which kit did you build? (scoreboard only) ------------------------
//   1 = ONE-GATE FINISH KIT: scoreboard with one TF-Luna (inside its box) as the
//       finish line. No start sensor: runs start from the scoreboard's countdown.
//       MODE cycles COUNT -> SOLO -> LAP, and the aux input (GPIO25) acts as a
//       second START/STOP button, e.g. for a wireless key-fob remote.
//   0 = FULL KIT with wireless gate heads: MODE cycles GATE, LAP, PAD, COUNT, SOLO.
#ifndef ONE_GATE_KIT
#define ONE_GATE_KIT 1
#endif
#define SOLO_DEFAULT_S      20    // SOLO mode: seconds from pressing START/STOP to GO
                                  // (time to walk to the start line). Changeable
                                  // on the setup screen: 10/15/20/30/45/60 s.
#define DISPLAY_INCHES      1     // setup screen shows distances in inches (0 = cm)

// ---- 2. Radio (ESP-NOW, no Wi-Fi router needed) -----------------------------
#define NETWORK_ID          42    // 0-255. Must match on every unit. Change it if
                                  // another one of these timers runs nearby.
#define RADIO_CHANNEL       1     // Wi-Fi channel 1-13, must match on every unit
#define RADIO_LONG_RANGE    0     // 1 = Espressif Long-Range mode (more range,
                                  // every unit must use the same setting)
#define RADIO_LATENCY_US    600   // typical air time, subtracted from radio events

// ---- 3. LiDAR gate detection (Benewake TF-Luna) ------------------------------
#define LIDAR_FRAME_RATE_HZ     250   // TF-Luna maximum (allowed values: 500/n)
#define LIDAR_DEFAULT_RANGE_CM  250   // 250 cm = 98 in / 8.2 ft. Anything closer than
                                      // this breaks the "beam"
#define LIDAR_TEACH_MARGIN_CM   15    // 15 cm = 6 in, added to the taught far-edge distance
#define LIDAR_MIN_AMP           100   // weaker returns are unreliable (Benewake spec)
#define LIDAR_BLOCK_FRAMES      2     // consecutive blocked frames to trigger (8 ms)
#define LIDAR_CLEAR_FRAMES      12    // consecutive clear frames to re-arm (48 ms)
#define LIDAR_LATENCY_US        4000  // sensor + serial delay, subtracted from breaks

// ---- 4. Aux input (GPIO25 to GND: button, touch pad, pressure mat, remote) ---
#define AUX_ACTIVE_LOW      1     // 1 = normally-open switch that closes to ground
#define AUX_DEBOUNCE_MS     15

// ---- 5. Timer behaviour ----------------------------------------------------
#define MIN_RUN_MS          1000  // a finish sooner than this after the start is ignored
#define MIN_LAP_MS          3000  // LAP mode: the gate is ignored this long after the start
#define REARM_DELAY_MS      3000  // after a finish, new starts are ignored this long
#define PAD_MIN_HOLD_MS     300   // PAD mode: hold the pad at least this long
#define COUNTDOWN_STEP_MS   1000  // 3 - 2 - 1 - GO step length
#define GO_HOLD_MIN_MS      500   // after "1" the board shows SET and waits a random
#define GO_HOLD_MAX_MS      1500  // time in this range before GO, so nobody can time
                                  // the start. Set both to 0 for a steady 3-2-1-GO.
#define BEEP_DISTANCE_FT    0     // Only matters with the optional beeper. Leave 0 if athletes start on the board's "GO"
                                  // (light is instant). If they start on the BEEP,
                                  // enter their distance from the scoreboard in feet:
                                  // the clock then starts when the sound reaches them
                                  // (about 0.9 ms per foot, so 0.11 s at 40 yd).
#define MAX_RUN_MINUTES     60    // a run left going this long is cancelled
#define SHOW_HUNDREDTHS     1     // final times under 100 s are shown as 12.34

// ---- 6. P10 LED panels (HUB12, 32x16, single red, 1/4 scan) -----------------
#define PANELS_WIDE             2        // panels side by side
#define PANEL_SWAP_ORDER        0        // 1 if the left and right panels come out swapped
#define PANEL_DATA_ACTIVE_LOW   1        // most HUB12 red panels: a 0 bit lights the LED
#define PANEL_OE_ACTIVE_HIGH    1        // most HUB12 red panels: OE high = LEDs on
#define PANEL_SPI_HZ            4000000  // drop to 2000000 if you see sparkles
#define PANEL_MA_PER_PIXEL      5.5f     // average mA per lit LED at 100 % (about 2.8 A per full panel)
#define POWER_BUDGET_MA         2200     // panel current cap; keep under your power bank's 5 V rating
#define DEFAULT_BRIGHTNESS      100      // percent (MODE long-press cycles 100/60/35/15)

// ---- 7. Buzzer (optional add-on on GPIO4; nothing breaks if none is fitted) --
#define BUZZER_ACTIVE_LOW       0        // 1 for "low level trigger" buzzer modules
