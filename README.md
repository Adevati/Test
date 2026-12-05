# DIY Sunlight-Proof Timing Gates (LiDAR + Red LED Scoreboard)

A wireless start/finish timing system for sprints, shuttle runs and obstacle
courses: backyard use and small competitions. It's battery powered, reads to
**0.01 s** (good to well under 0.1 s), and has a **64 × 16 cm red LED
scoreboard**.

![What the scoreboard shows](docs/img/display_preview.png)

| Requirement | How this design meets it |
|---|---|
| Under $150 | Core parts are **≈ $140**. See the [budget](#2-shopping-list) for what that assumes. |
| 0.1 s accuracy | 250 Hz LiDAR sampling. Every event is back-dated to the moment the beam broke, and radio delay is cancelled out. Typical error is a few milliseconds. |
| Red digital time board | Two outdoor **P10 red LED modules** (the panels used in shop signs). Together they make a 64 × 16 LED board, 640 × 160 mm, with 160 mm-tall digits. |
| Works outdoors, 70,000 lux | Benewake TF-Luna sensor: rated for **70 klux ambient light**, and tested outdoors at 90 klux. A 35 mm sun hood shades it further. The display uses outdoor-rated modules plus a sun visor. |
| Start options | Start gate, **press** a button, **release** a button or touch pad, a pressure mat, or a 3-2-1-GO countdown with false-start detection. |
| Battery powered | Ordinary USB power banks: one on the display, one on each gate. |
| Mostly Amazon | Every electronic part is a common Amazon item. The rest comes from a hardware store. |

---

## Contents
1. [How it works](#1-how-it-works)
2. [Shopping list](#2-shopping-list)
3. [Tools](#3-tools)
4. [3D printing](#4-3d-printing)
5. [Wiring](#5-wiring)
6. [Building the gate heads](#6-building-the-gate-heads)
7. [Building the scoreboard](#7-building-the-scoreboard)
8. [Poles and stands](#8-poles-and-stands)
9. [Flashing the firmware](#9-flashing-the-firmware)
10. [First power-up and setup](#10-first-power-up-and-setup)
11. [Using it](#11-using-it)
12. [Accuracy, range and battery life](#12-accuracy-range-and-battery-life)
13. [Troubleshooting](#13-troubleshooting)
14. [Upgrades](#14-upgrades)
15. [Repository layout](#15-repository-layout)

---

## 1. How it works

```
    START GATE (pole)               FINISH GATE (pole)               SCOREBOARD (pole)
  ┌───────────────────┐           ┌───────────────────┐          ┌─────────────────────────┐
  │ TF-Luna LiDAR     │           │ TF-Luna LiDAR     │          │ 2 × P10 red LED panels  │
  │ ESP32 + status LED│           │ ESP32 + status LED│          │ ESP32 + buzzer          │
  │ 3.5 mm aux jack   │           │ 3.5 mm aux jack   │          │ START/STOP + MODE       │
  └─────────┬─────────┘           └─────────┬─────────┘          └────────────┬────────────┘
            │                               │                                 ▲
            └──── ))) ESP-NOW radio: no Wi-Fi router, no pairing, 100 m+ ─────┘
       ◀── lane ≤ ~2 m ──▶             ◀── lane ≤ ~2 m ──▶
  (any unit's 3.5 mm jack takes a start/finish button, touch pad or pressure mat)
```

* **Gate head** = ESP32 + **Benewake TF-Luna** time-of-flight LiDAR, on a
  pole at hip-to-chest height, pointed across the lane. It's a *virtual beam*.
  Anything closer than the lane width (default 2.5 m) counts as "beam broken".
  There's **no reflector and no second post to line up**, and the laser is
  eye-safe (Class 1).
* Each gate time-stamps its own break and radios it to the scoreboard. The
  message carries "this happened *N* µs ago", and it is repeated until the
  scoreboard acknowledges it. A retried packet therefore still gives the exact
  time.
* **Scoreboard** = ESP32 + two P10 red LED panels + buzzer + two arcade
  buttons. It runs the clock: live tenths while running, then a final time to
  hundredths.
* Every unit has a **3.5 mm aux jack** for a push button, a touch pad or a
  pressure mat.

**Why LiDAR instead of a laser or IR beam?** Cheap IR and laser break-beams
are swamped by direct sun. Many industrial photo-eyes are rated for only about
10,000 lux of sunlight on the receiver, and both kinds need a second powered or reflective
post that must stay aligned. The TF-Luna is specified for 70 klux ambient light,
reads 250 times a second, and needs only one post per gate. The trade-off is
range. In full sun a **dark-clothed** runner is detected reliably out to about
**2.5 m** (Benewake's 10%-reflectivity outdoor figure), so keep lanes to 2 m or
less. One sensor per lane is plenty for backyard and club use.

---

## 2. Shopping list

Prices are typical Amazon US prices in late 2026. They move around, so check
before you buy. The search terms find the right part.

### A. Core parts (≈ $140)

| # | Part | Qty | ≈ Cost | Amazon search / what to look for |
|---|---|---|---|---|
| 1 | **Benewake TF-Luna LiDAR** | 2 | $50 | "Benewake TF-Luna LiDAR". Get a listing that **includes the 6-pin cable**. It is also stocked by Mouser, DigiKey, RobotShop, SparkFun and Waveshare (~$31). |
| 2 | **P10 LED module, outdoor, single red, 32×16, HUB12, 1/4 scan** | 2 | $30–35 | "P10 outdoor red LED module 320x160". It must say **single color red** and **HUB12** (16-pin), not HUB75 or RGB. Prefer "outdoor" and ≥ 2000 cd/m² over "semi-outdoor". It usually comes with a ribbon cable and a power lead. |
| 3 | **ESP32 dev board, ESP-WROOM-32, 30-pin, USB-C, 3-pack** | 1 | $16–20 | "ESP32 ESP-WROOM-32 development board 3 pack USB-C". One goes in each unit. |
| 4 | **74HCT245** octal buffer (DIP-20) | 1 pack | $7 | "74HCT245 DIP". It shifts the ESP32's 3.3 V signals to the 5 V the panels expect. **HCT**, not HC. |
| 5 | **30 mm arcade buttons** with microswitches | 1 pack | $10 | "30mm arcade push button 10 pack". Used for START/STOP, MODE and the optional button puck. |
| 6 | **3.5 mm panel-mount stereo jacks** (PJ-392 style) | 1 pack | $7 | "3.5mm panel mount stereo jack". One goes in each unit. |
| 7 | ¾" Sch 40 PVC pipe, 10 ft + three ½" × 24" rebar stakes | 1 + 3 | $15 | Hardware store. These become the poles (see [section 8](#8-poles-and-stands)). |
| | | | **≈ $140** | |

### B. Parts-bin items (≈ $35 more if you have none of them)

| Part | Qty | Notes |
|---|---|---|
| 5 × 7 cm prototype boards + male/female 2.54 mm headers | 3 boards | One per unit. Female headers let you unplug the ESP32. |
| 5 V **active** buzzer (12 mm), NPN transistor (2N2222 / 2N3904 / S8050), 1 kΩ resistor | 1 each | For the scoreboard. A "low level trigger" buzzer module also works if you set `BUZZER_ACTIVE_LOW 1`. |
| 5 mm LED (any bright colour) + 220 Ω resistor | 2 | Gate-head status LEDs. |
| Resistors 1 kΩ and 10 kΩ, capacitors 100 nF | 3 each | Input protection on each aux jack. |
| USB-A to bare-wire power cable, **22 AWG or thicker** | 1 | Powers the scoreboard. Search "USB to 2 pin bare wire 22AWG". A thin phone cable drops too much voltage. |
| 2-pin screw terminal or Wago 221 lever connectors | 2 | Joins the scoreboard's 5 V and GND. |
| Hook-up wire (22–26 AWG), heat-shrink | — | |
| M3 screws (8–16 mm) + nuts, about 30 | — | Lids, pole sockets, set screws, and attaching the panels. |
| #6 × ½" wood screws, about 12 | — | Fix the box, mount and visor to the display board. |
| ¼" (6 mm) plywood or hardboard, **660 × 175 mm** | 1 | Backing board for the two panels. Most stores will cut it. A 1×8 pine board also works if you set `board_t = 19` in `visor_bracket.scad`. |
| Black corrugated plastic (4 mm) or foam board, **660 × 120 mm** | 1 | Sun visor. An old yard sign works. |
| Velcro straps or zip ties | 4 | Hold the power banks on the poles. |

### C. Power (re-use what you own)

| Unit | What it needs | If you buy one |
|---|---|---|
| Scoreboard | USB power bank with a **USB-A port rated 5 V ⎓ 3 A**, 10,000–20,000 mAh | ~$20 |
| Each gate head | Any USB power bank (≥ 5,000 mAh). The gate draws about 0.2 A, which is enough to keep "smart" banks from switching off. | ~$9 each |
| Cables | USB-A → USB-C (or micro-USB, to match your ESP32 board) × 2 for the gates | — |

> **Budget summary:** core ≈ **$140**, about **$175** if your parts bin is
> empty, plus power banks if you don't already own some.
> **To save ~$30:** buy only **one** TF-Luna and wire it straight into the
> scoreboard as the finish gate. Then start with a button, the touch pad or the
> countdown. The firmware supports this layout as-is (see [§7.5](#75-optional-wired-finish-sensor-saves-a-gate-head)).

---

## 3. Tools

* 3D printer (220 × 220 mm bed or larger) and about 300 g of **PETG** or ASA
* Soldering iron, solder, side cutters, wire strippers
* Drill with 3.5 mm and 32 mm (1¼") bits for the display board
* Screwdriver, hacksaw or PVC cutter, hammer (for the rebar stakes)
* Multimeter (recommended), and a USB power meter (optional, for checking the scoreboard's current)

---

## 4. 3D printing

![Printed parts](docs/img/printed_parts.png)

All parts are in [`cad/stl/`](cad/stl). Each is generated from a parametric
OpenSCAD file in [`cad/`](cad), and `cad/build.sh` rebuilds them all.

| File | Qty | Orientation | Approx. print |
|---|---|---|---|
| `gate_head_body.stl` | 2 | As exported (floor down) | 2.5 h each |
| `gate_head_lid.stl` | 2 | As exported (rib up) | 40 min each |
| `pole_socket.stl` | 2 | Flange down | 1 h each |
| `base_box.stl` | 1 | Floor down | 3.5 h |
| `base_box_lid.stl` | 1 | Flat | 1 h |
| `display_mount.stl` | 1 | Standing, as exported | 2.5 h |
| `visor_bracket.stl` | 3 | Flat on its side, as exported | 20 min each |
| `button_puck.stl` + `button_puck_base.stl` | optional | Button face down / flat | 1.5 h |
| `tripod_adapter.stl` | optional | Base down | 40 min |

Total: about **17 h and 300 g of filament**. The times are slicer estimates and
vary by printer.

**Settings:** PETG or ASA, 0.2 mm layers, 3–4 walls, 25% gyroid infill. **No
supports are needed for any part.**
* **Don't use PLA.** It softens at about 55 °C, and a dark part in summer sun
  (or in a car) gets hotter than that.
* Print the gate heads in **white or light grey** so the sensor stays cool.
  The visor brackets can be black.
* Before printing, measure your TF-Luna with calipers. The pocket is sized for
  the datasheet's 35 × 21.25 × 13.5 mm plus 0.6 mm clearance. If yours differs,
  change `luna_*` in `cad/common.scad` and run `cad/build.sh`.

---

## 5. Wiring

The GPIO numbers are printed beside the pins on the ESP32 board (D16, IO16,
and so on). The full pin map is in
[`firmware/TimingGate/pins.h`](firmware/TimingGate/pins.h).

### 5.1 Gate head (×2)

```
 TF-Luna 6-pin (GH1.25)               ESP32 DevKit
 ─────────────────────                ─────────────
 pin 1  +5V ─────────────────────────  VIN (5V)
 pin 2  RXD ─────────────────────────  GPIO17 (TX2)
 pin 3  TXD ─────────────────────────  GPIO16 (RX2)
 pin 4  GND ─────────────────────────  GND
 pin 5  CONFIG  (leave unconnected = UART mode. Never ground it, that selects I2C)
 pin 6  (not used)

 Status LED:     GPIO4 ──[220 Ω]──▶|── GND        (long leg toward GPIO4)

 3.5 mm jack:    TIP ──[1 kΩ]──┬── GPIO25          SLEEVE ── GND
                               ├──[10 kΩ]── 3V3    (ring: not used)
                               └──[100 nF]── GND
```

* Check pin 1 on **your** cable against the TF-Luna datasheet. Wire colours are
  not standardised between sellers.
* The ESP32's own **BOOT** button is the gate's only control (see
  [§10](#10-first-power-up-and-setup)).
* The aux jack accepts any normally-open switch: an arcade button on a 3.5 mm
  cable, a foot switch, or a pressure mat.

### 5.2 Scoreboard / base unit

```
 ESP32        74HCT245 (DIP-20)        P10 "HUB12" 16-pin input (ribbon)
 ─────        ────────────────         ─────────────────────────────────
 GPIO23 ───── A1 pin 2 │ B1 pin 18 ─── pin 12  R   (data)
 GPIO18 ───── A2 pin 3 │ B2 pin 17 ─── pin 8   CLK
 GPIO21 ───── A3 pin 4 │ B3 pin 16 ─── pin 10  SCLK / LAT / STB
 GPIO22 ───── A4 pin 5 │ B4 pin 15 ─── pin 1   OE
 GPIO32 ───── A5 pin 6 │ B5 pin 14 ─── pin 2   A
 GPIO33 ───── A6 pin 7 │ B6 pin 13 ─── pin 4   B
       GND ── A7 pin 8, A8 pin 9 (unused inputs)
        5V ── pin 1 DIR  and  pin 20 VCC
       GND ── pin 19 /OE and  pin 10 GND             GND ── HUB12 pins 3, 5, 7, 9, 11, 13, 15
                                                     (C, D, G pins 6, 14, 16 not connected)

 Buzzer:   GPIO4 ──[1 kΩ]── NPN base;  emitter ── GND;  collector ── buzzer(−);  buzzer(+) ── 5V
 Buttons:  GPIO27 ── START/STOP ── GND        GPIO14 ── MODE ── GND   (arcade switch COM + NO)
 Aux jack: same circuit as the gate head (TIP → 1 kΩ → GPIO25, 10 kΩ to 3V3, 100 nF to GND)
 Optional wired TF-Luna: same as the gate head (5V, GND, GPIO16, GPIO17)

 POWER (USB-A pigtail from the power bank, 5 V ⎓ 3 A port):
   red  (+5V) ──┬── ESP32 VIN (5V)          black (GND) ──┬── ESP32 GND
                ├── 74HCT245 pin 20                        ├── 74HCT245 pin 10
                ├── panel 1 power lead red                 ├── panel 1 power lead black
                └── panel 2 power lead red                 └── panel 2 power lead black
```

* Put a **2 × 8 male header** on the protoboard so the panel's ribbon cable
  plugs straight in. The ribbon's red stripe marks pin 1, which is OE.
* Panel chain: ribbon from the ESP32 to the **right-hand panel's INPUT**
  (looking at the front of the board), then the short ribbon from that panel's
  OUTPUT to the left panel's INPUT. The start-up test tells you if this is
  backwards (see [§10](#10-first-power-up-and-setup)).
* **Don't power the ESP32 from your computer and the power bank at the same
  time.** Unplug the power bank while flashing.
* The firmware caps the panels' current at `POWER_BUDGET_MA` (2.2 A by default)
  by dimming slightly when a lot of LEDs are lit. A normal time like `12.34`
  draws about 1.4 A at full brightness.

---

## 6. Building the gate heads

Build two of these.

1. **Protoboard:** solder two rows of female headers for the ESP32. Wire the
   TF-Luna lead, the LED leads and the aux-jack resistor network as in §5.1.
   Keep everything under about 20 mm tall, below the lid's space.
2. **Jack:** fit the 3.5 mm jack in the side-wall hole and tighten its nut.
   Solder it to the board with flexible wire.
3. **Sensor:** drop the TF-Luna into the front pocket, **lenses facing the
   window**, with the cable going out through the gap in the rib behind it.
   Add a strip of double-sided foam tape (or two dabs of hot glue) so it can't
   rattle. The lid rib presses it down.
4. **Board:** screw the protoboard onto the four standoffs (M2.5/M3
   self-tappers, or foam tape). Plug the ESP32 in with its **USB port facing
   the back-wall notch**.
5. **LED:** push it into the lid hole (a dab of glue holds it) and leave the
   leads long enough to open the lid.
6. **Pole socket:** bolt it under the floor with 4 × M3 × 10 mm screws and
   nuts. Drop an M3 nut into the slot on the socket and add an M3 × 12 mm set
   screw.
7. **Lid:** 4 × M3 × 8–10 mm self-tapping screws into the corner posts.
8. Label the units **START** and **FINISH** (tape or a paint pen).

## 7. Building the scoreboard

### 7.1 Board and panels
1. Cut the plywood or hardboard to **660 × 175 mm**.
2. The P10 modules have magnets screwed onto threaded posts on the back.
   **Unscrew the magnets.** Lay the two panels face-down side by side, with the
   arrows on their backs pointing the same way (up). Lay the board on top and
   mark the post positions and where each panel's connectors and power socket
   are.
3. Drill **3.5 mm** holes at the post marks. Drill **32 mm (1¼")** holes behind
   each panel's connectors so the cables can pass through, and one more where
   the electronics box will sit (top centre, behind the seam between the
   panels).
4. Screw the panels on from behind with M3 screws into the posts, about 12 mm
   long for a ¼" board.

### 7.2 Electronics box
1. Build the protoboard: ESP32 in female headers, 74HCT245 (a socket is
   optional), 2 × 8 ribbon header, buzzer under the lid grille, NPN transistor,
   aux-jack network. Mount it on the standoffs at the end of the box away from
   the button holes.
2. Clip the two arcade buttons into the lid. One groove ring marks
   **START/STOP**, two rings mark **MODE**.
3. Fit the aux jack. Pass the USB power pigtail through its side hole and tie a
   knot inside for strain relief. If you're using a wired sensor, pass its
   cable through the end-wall hole.
4. Screw the box to the back of the board over the cable hole (4 wood screws
   through the tabs). Run the ribbon and the panels' power leads through the
   floor slot.
5. Join the power with lever connectors or a terminal block as in §5.2.

### 7.3 Mount and visor
1. Screw the **display mount** to the back of the board at bottom centre, tube
   pointing down (4 wood screws). Add the M3 set screw and nut.
2. Screw the three **visor brackets** along the top edge (left, middle, right)
   and slide in the 660 × 120 mm black visor strip. The shade over the LEDs is
   what makes the digits readable in midday sun.

### 7.4 Power bank
Strap the power bank to the pole under the display with Velcro and plug in the
pigtail.

### 7.5 Optional: wired finish sensor (saves a gate head)
Put a TF-Luna in a third gate-head body (no ESP32 needed). Run a 4-wire cable
up to 3 m long (an old USB cable works) to the scoreboard's sensor input
(5V, GND, GPIO16, GPIO17). By default the scoreboard treats its local sensor as
the **FINISH** gate. You can change that on the setup screen.

---

## 8. Poles and stands

* **Grass:** hammer a ½" rebar stake about 30 cm into the ground and slide a ¾"
  PVC pole over it. Cut the 10 ft pipe into 2 × 1.0 m (gates) and 1 × 1.05 m
  (scoreboard). With the socket on top, the gate sensor sits at about 1.0 m,
  which is hip height for adults and chest height for kids. For taller adults,
  use a longer pole to get the sensor to about 1.2 m so the torso, not a
  swinging hand, breaks the beam.
* **Hard surfaces and gyms:** print the `tripod_adapter`, press a ¼"-20 nut
  into it, and screw it onto any camera tripod or light stand. The gate's pole
  socket (or the display mount) then slides on. A bucket of sand with a short
  pipe in it also works.
* Lock each socket with its M3 set screw, so you can turn the gate to aim it
  before tightening.

---

## 9. Flashing the firmware

The firmware is in [`firmware/TimingGate/`](firmware/TimingGate). One sketch
covers both kinds of unit, and it needs **no extra libraries**.

**Arduino IDE 2.x**
1. Boards Manager → install **"esp32 by Espressif Systems"** (version 3.x; 2.x
   also works).
2. If the board doesn't show up as a port, install the USB driver for your
   board's chip (**CP210x** or **CH340**).
3. Open `firmware/TimingGate/TimingGate.ino`.
4. In **`config.h`**, set `#define BUILD_DISPLAY_UNIT 1`. Choose board **"ESP32
   Dev Module"**, then upload to the **scoreboard's** ESP32.
5. Set `#define BUILD_DISPLAY_UNIT 0` and upload to **each gate head**.
6. Optionally, open Serial Monitor at **115200** on a gate. It prints the live
   distance, signal strength and beam status, which helps with setup.

**PlatformIO**
```bash
cd firmware
pio run -e display -t upload     # scoreboard
pio run -e gate    -t upload     # each gate head
```

Every setting lives in **`config.h`**: lane range, debounce, minimum run time,
brightness cap, radio channel and so on. If a friend builds a set, give each
system a different `NETWORK_ID` so they don't hear each other.

---

## 10. First power-up and setup

1. **Scoreboard self-test.** At power-up it shows **"P1"** on the left panel
   and **"P2"** on the right for about a second.
   * Swapped? Set `PANEL_SWAP_ORDER 1`, or swap the ribbons.
   * Upside down on one panel? That panel is mounted upside down.
   * Inverted, with everything lit except the letters? Flip `PANEL_DATA_ACTIVE_LOW`.
   * Nothing at all? Check the 5 V power, then try `PANEL_OE_ACTIVE_HIGH 0`.
2. **Gate roles.** Gates start as **START**. On the finish gate, open the lid
   and **short-press BOOT**. The LED blinks **2×** (FINISH). Another short
   press goes back to START (1 blink). The setting is saved.
3. **Ready screen.** It shows the mode at top left, **S** and **F** at bottom
   left, and **0.00**.
   * `S` / `F` steady: that gate is connected and clear.
   * Letter blinking: that gate's beam is blocked.
   * `-`: that gate hasn't been heard.
   * `!`: the gate is connected but its LiDAR is silent. Check the sensor wiring.
4. **Beam test.** Wave a hand across a gate. Its LED lights and the scoreboard
   **chirps**.
5. **Place the gates.**
   * Put the pole on one side of the lane, sensor level, pointing straight across.
   * Mark the lane with cones. Runners pass **0.3–2.0 m** from the pole. Put a
     cone about 0.4 m in front of the pole so nobody runs within the sensor's
     20 cm blind zone.
   * Make sure nothing (fence, tree, bench, parked runners) is inside the range
     on the far side. The default range is 2.5 m.
6. **Teach the lane width (optional, recommended near fences or walls).** Stand
   someone, or a box, at the **far edge** of the lane. **Hold BOOT for 3 s.**
   The LED flickers. Step out of the beam. After 3 s the gate measures for 1 s,
   and **5 quick blinks** mean it's saved: the range becomes that distance +
   15 cm. Two long blinks mean it saw nothing and kept the default.
7. **Live distances.** Hold **both** scoreboard buttons for 3 s. The setup
   screen shows the live distance in cm and the state (OK, BK = blocked,
   -- = not heard, ER = error) for S and F. `*` marks the wired local sensor.
   On this screen, MODE switches the local sensor between START and FINISH,
   holding START/STOP teaches the local sensor, and a short press of START/STOP
   exits.

**Sun tips**
* The hood shades the sensor from high sun. Don't point a gate directly at a
  low sun (early morning or late evening). Turn the lane, or swap which side
  the pole is on.
* Face the scoreboard away from the sun where you can, and use the visor.

---

## 11. Using it

### Modes (short-press MODE when not running)

| Mode | Starts when… | Stops when… | Good for |
|---|---|---|---|
| **GATE** | The START gate's beam breaks, **or** a button on the START unit's jack is **pressed** | The FINISH gate breaks (or a button on the FINISH unit is pressed) | Flying 10/20/40 yd sprints, obstacle courses with separate start and finish |
| **LAP** | Any gate breaks | The same gate breaks again (at least 3 s later) | Shuttle runs, out-and-back, loops through one gate |
| **PAD** | The athlete **lifts off** a touch pad, pressure mat or button on the START unit. They hold it for at least 0.3 s first, and the screen shows `SET`. | The FINISH gate breaks or the finish button is pressed | Fair starts from a set position, "hand on the pad" starts |
| **COUNT** | The buzzer counts `3-2-1-GO`; the clock starts exactly at GO. Begin with START/STOP or a start-unit button. **Breaking the START gate before GO shows `FALSE`.** | The FINISH gate breaks | Solo training, reaction starts, races |

In every mode, a short press of **START/STOP** on the scoreboard is a manual
start or stop, like a stopwatch.

### Buttons

| Button | Short press | Hold 1.5 s |
|---|---|---|
| **START/STOP** | Manual start / stop (COUNT: begin the countdown) | Reset / cancel the run |
| **MODE** | Next mode | Next brightness (100 → 60 → 35 → 15%) |
| **Both** | — | Hold 3 s: setup screen |

### What you'll see and hear
* **Running:** live tenths (`12.3`, `1:05.3`).
* **Finish:** two beeps, and the final time blinks for 2 s. Under 100 s it
  shows hundredths (`12.34`); longer runs show `M:SS.t`.
* **New best** this session: a five-beep fanfare.
* **Re-arming:** after a finish, new starts are ignored for 3 s
  (`REARM_DELAY_MS`), so a runner jogging back through the start gate doesn't
  start a new run. The result stays on screen until the next start.
* Every result is also printed to the scoreboard's serial port (115200 baud)
  as a simple log.

---

## 12. Accuracy, range and battery life

**Timing error budget** (typical, start and finish both LiDAR):

| Source | Error | Notes |
|---|---|---|
| LiDAR sampling (250 Hz) | 0–4 ms | The same delay applies at both gates, so it mostly cancels. |
| Detection filter | 0 ms | Needs 2 frames in a row, but the event is back-dated to the first. |
| Radio delivery | < 1 ms | Each event carries its own age, so retries don't add error. |
| Clock drift over a run | < 0.1 ms | Crystal oscillators. |
| **Total** | **≈ ±5 ms** | 20× better than the 0.1 s target. |

The biggest real-world variable is **which body part breaks the beam first**: a
hand or knee arrives about 30 cm before the torso. Every single-beam system
(including commercial ones) has this. To limit it, mount the sensors at chest
height and keep the setup the same between runs. To check accuracy yourself,
film a run in slow motion (240 fps) and compare the beam-break frames with the
displayed time.

**Radio range:** ESP-NOW at 1 Mbps typically reaches 100–200 m in line of
sight with the boards' PCB antennas, which is plenty for a 100 m dash. For more,
set `RADIO_LONG_RANGE 1` on all units, or use ESP32-WROOM-32**U** boards with
external antennas. Mount the scoreboard's ESP32 with its antenna end pointing
up, not covered by the panels.

**Battery life (estimates):**
* Scoreboard: about 1.4–2.2 A at full brightness, so a 20,000 mAh bank lasts
  about 6–8 h.
* Gate head: about 0.2 A, so a 5,000 mAh bank lasts about 15 h.

**Weather:** the outdoor P10 fronts are IP65-rated, but the TF-Luna and the
printed boxes are only splash-resistant. In rain, bag the gate heads with the
window uncovered and the hood facing down-wind. The sensor runs from −10 to
60 °C.

---

## 13. Troubleshooting

| Symptom | Fix |
|---|---|
| Gate LED double-blinks; scoreboard shows `!` | No LiDAR data. Check that TX and RX are crossed (TF-Luna TXD → GPIO16) and that pin 5 isn't grounded. |
| Gate LED slow-blinks | It can't hear the scoreboard. Check the scoreboard is on and that `NETWORK_ID` / `RADIO_CHANNEL` match. |
| Beam "blocked" with nobody there | Something is inside the range. Teach the lane (§10.6) or lower `LIDAR_DEFAULT_RANGE_CM`. |
| Fast runners in dark clothes sometimes missed | Narrow the lane (runner closer than 2 m), raise the sensor to chest height, and check the hood isn't clipping. |
| Garbled or flickering panels | Try `PANEL_SPI_HZ 2000000`, keep the ribbon short, and check the 74HCT245 has 5 V. |
| Panels dim or the power bank cuts out | The bank's port can't supply enough. Use a 5 V ⎓ 3 A port, or lower `POWER_BUDGET_MA`. |
| Clock starts on its own | Something crossed the START gate. Hold START/STOP to reset. Increase `REARM_DELAY_MS` if runners return through the start. |
| ESP32 won't upload | Hold BOOT while the upload starts. Use a data USB cable, not a charge-only one. |

You can run the logic tests on any PC with `firmware/test_host/run_tests.sh`.
It runs the unit tests and compile-checks the firmware for both unit types and
both ESP32 core versions.

---

## 14. Upgrades

* **Weatherproof and longer-range sensor:** the Benewake TFmini Plus (IP65,
  12 m, up to 1000 Hz, 70 klux) uses the same serial protocol. It's roughly $50
  per gate.
* **More panels:** set `PANELS_WIDE 3` for a 96-pixel-wide board (room for a
  lane or athlete number).
* **Splits:** the radio protocol already identifies each gate, so a split gate
  is mostly a firmware change in `race.cpp`.
* **Bigger touch pad:** set `button_d = 60.5` and `puck_d = 100` in
  `button_puck.scad` for a 60 mm dome button.

---

## 15. Repository layout

```
README.md                  this guide
firmware/
  TimingGate/              Arduino sketch (both unit types)
    config.h               ← all settings, incl. which unit you're flashing
    pins.h                 pin map
    app_gate.cpp           gate-head program
    app_display.cpp        scoreboard program
    race.*                 timing state machine (modes)
    tfluna.*               TF-Luna parser + beam detector
    p10_display.*, p10_scan.h   HUB12 P10 panel driver
    gfx.*                  7-segment digits + 5x7 font
    radio.*                ESP-NOW broadcast link
  platformio.ini           PlatformIO alternative
  test_host/               PC unit tests + compile check
cad/
  *.scad                   parametric OpenSCAD sources
  stl/                     ready-to-print STLs
  build.sh                 regenerate the STLs
docs/img/                  pictures used in this guide
```

---

### Sources
* Benewake TF-Luna datasheet and product manual: 70 klux ambient immunity;
  0.2–8 m at 90% and 0.2–2.5 m at 10% reflectivity, outdoors at 90 klux;
  250 Hz maximum frame rate.
  [A05 datasheet (Waveshare copy)](https://files.waveshare.com/upload/c/c3/SJ-GU-TF-Luna_A05_Datasheet.pdf),
  [Mouser product page](https://www.mouser.co.za/new/benewake/benwake-tf-luna-lidar-sensors/),
  [Lumenier](https://www.lumenier.com/products/benewake-tf-luna-lidar)
* TFmini Plus datasheet: [SparkFun](https://cdn.sparkfun.com/assets/d/3/5/0/7/SJ-GU-TFmini_Plus-01-A04-Datasheet_EN_updated_4.4.19.pdf)
* Outdoor single-red P10 module specifications (≈2000 cd/m², IP65):
  [toolboom](https://toolboom.com/en/Outdoor-LED-Module-P10-Red-320-160-mm-32-16-dots-IP65-2000-nt.php),
  [Color Vision](https://colorvision-led.en.made-in-china.com/product/RXTEmcbUuDpi/China-Wholesale-P10-Outdoor-Single-Red-Color-LED-Display-Module-320X160mm.html)
* P10 panel current measurements (about 2.3–2.9 A per panel with every LED on):
  [auschristmaslighting.com](https://auschristmaslighting.com/threads/p10-panels-and-power-draw.7749/post-82467)
* TF-Luna price reference: [camelcamelcamel](https://camelcamelcamel.com/product/B088BBJ9SQ),
  [Waveshare](https://www.waveshare.com/tf-luna-lidar-range-sensor.htm)
