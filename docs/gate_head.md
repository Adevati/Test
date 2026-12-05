# Upgrade: wireless start gate (gate head)

The one-gate kit in the [README](../README.md) times runs from the scoreboard's
countdown. If you want **"first movement" times with no reaction time** and
**false-start detection**, add a wireless gate head at the start line.

A gate head is an ESP32 with its own TF-Luna and power bank. It time-stamps the
moment its beam breaks and radios it to the scoreboard over ESP-NOW. Each message
says how long ago the break happened and is repeated until the scoreboard
acknowledges it, so a delayed or retried message still gives the exact time.
There's no Wi-Fi router and no pairing. Range is 330–650 ft (100–200 m) in line
of sight.

## Extra parts (≈ $55)

| Part | Notes |
|---|---|
| Benewake TF-Luna (with cable) | The same sensor as the finish line. |
| ESP32 | The spare from the 2-pack. |
| 5 mm LED + 220 Ω resistor | Status light. |
| 3.5 mm panel-mount stereo jack + 1 kΩ, 10 kΩ resistors + 100 nF capacitor | Optional: start button, touch pad or pressure mat. |
| USB power bank (≥ 5,000 mAh) + USB cable for the ESP32 | The gate draws about 0.2 A, so a 5,000 mAh bank lasts about 15 h. |
| ¾" PVC pole + rebar stake | The spare half of the 10 ft pipe works. |

Print `gate_head_body.stl`, `gate_head_lid.stl` and `pole_socket.stl` (PETG,
no supports). For the optional touch pad, print `button_puck.stl` and
`button_puck_base.stl`.

## Wiring

```
 TF-Luna 6-pin (GH1.25)               ESP32 DevKit
 ─────────────────────                ─────────────
 pin 1  +5V ─────────────────────────  VIN (5V)
 pin 2  RXD ─────────────────────────  GPIO17 (TX2)
 pin 3  TXD ─────────────────────────  GPIO16 (RX2)
 pin 4  GND ─────────────────────────  GND
 pin 5  CONFIG  (leave unconnected = UART mode. Never ground it: that selects I2C)
 pin 6  (not used)

 Status LED:     GPIO4 ──[220 Ω]──▶|── GND        (long leg toward GPIO4)

 3.5 mm jack:    TIP ──[1 kΩ]──┬── GPIO25          SLEEVE ── GND
 (optional)                    ├──[10 kΩ]── 3V3    (ring: not used)
                               └──[100 nF]── GND
```

## Building it
1. **Protoboard:** solder two rows of female headers for the ESP32. Wire the
   TF-Luna lead, the LED and the optional jack network as above. Keep everything
   under ¾ in (20 mm) tall.
2. **Sensor:** put the TF-Luna in the front pocket, lenses against the window,
   with its cable through the gap in the rib. Add a strip of foam tape. The
   lid rib presses it down.
3. **Board:** screw it onto the four standoffs, with the ESP32's USB port facing
   the back-wall notch.
4. **LED:** fit it in the lid hole with a dab of glue.
5. **Pole socket:** bolt it under the floor with 4 × M3 × 10 mm screws and
   nuts. Add the M3 nut and M3 × 12 mm set screw.
6. **Lid:** 4 × M3 × 8–10 mm screws.

## Firmware
1. **Gate head:** in `config.h` set `#define BUILD_DISPLAY_UNIT 0`, then upload.
   (PlatformIO: `pio run -e gate -t upload`.)
2. **Scoreboard:** set `#define ONE_GATE_KIT 0`, then upload again. MODE now
   cycles **GATE → LAP → PAD → COUNT → SOLO**. The ready screen shows **S** and
   **F** status letters.

## Setup
* **Role:** a new gate head is a **START** gate. Short-press the ESP32's
  **BOOT** button to toggle it.

  | LED | Role |
  |---|---|
  | 1 blink | START |
  | 2 blinks | FINISH |

  The setting is saved. The scoreboard's wired sensor stays FINISH. Its role can
  be toggled with MODE on the scoreboard's setup screen.
* **Teach the lane:**
  1. Stand someone at the far edge of the lane and **hold BOOT for 3 s**.
  2. Step out of the beam. After 3 s the gate measures for 1 s.
  3. **5 quick blinks** mean the range is saved. **2 long blinks** mean it saw nothing and kept the default.
* **On the full kit's setup screen:** MODE short-press toggles the wired sensor's
  role, and holding MODE changes the SOLO time.

## Modes it adds

| Mode | Starts when… | Stops when… |
|---|---|---|
| **GATE** | The start gate breaks, or a button on its jack is pressed | The finish beam breaks |
| **PAD** | The athlete **lifts off** a touch pad or button on the start gate's jack, after holding it at least 0.3 s (the board shows `SET`) | The finish beam breaks |
| **COUNT / SOLO** | As before, but breaking the start gate before GO shows **FALSE** | The finish beam breaks |

After a finish, new starts are ignored for 3 s (`REARM_DELAY_MS`), so a
runner jogging back through the start gate doesn't start a new run.

## Troubleshooting

| Symptom | Fix |
|---|---|
| Gate LED double-blinks; scoreboard shows `!` | No LiDAR data. Check that TF-Luna TXD goes to GPIO16 and that pin 5 isn't grounded. |
| Gate LED slow-blinks | It can't hear the scoreboard. Check the scoreboard is on and that `NETWORK_ID` / `RADIO_CHANNEL` match. |
| Scoreboard shows `-` for S | The start gate isn't heard. Check its power and its role (1 blink = START). |

For more radio range, set `RADIO_LONG_RANGE 1` on all units, or use
ESP32-WROOM-32**U** boards with external antennas.
