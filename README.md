# DIY Sunlight-Proof Finish Timer + Red LED Scoreboard

> **The design has changed.** The current build is **two identical gates** (start and finish) plus an **old tablet** as the scoreboard, with no soldering:
>
> - **Start here: simple assembly and setup guide:** [`QUICK_START.md`](QUICK_START.md) (printable: [`docs/QUICK_START.pdf`](docs/QUICK_START.pdf))
> - **Shopping list:** [`SHOPPING.md`](SHOPPING.md)
> - **Software, wiring, tablet setup and a bench test:** [`firmware/README.md`](firmware/README.md)
> - **Gate boxes (print files and assembly):** [`docs/gate_box.md`](docs/gate_box.md)
>
> Everything below describes the earlier one-post scoreboard build. It's kept for reference until the new build guide replaces it.

This is a **one-post finish timer** for sprints, shuttle runs and obstacle courses, for backyard use and small competitions.
* **How a run works.** The scoreboard counts the runner down (**3 – 2 – 1 – SET – GO**) and the clock starts at GO. An eye-safe LiDAR "beam" at the finish line stops it.
* **One post does everything.** The LiDAR sensor sits **inside the scoreboard's electronics box** and looks across the lane. There's no second post, no long cable and no reflector to line up.
* **Hardware.** It runs on one USB power bank, reads to **0.01 s**, and has a **25 × 6¼ in (640 × 160 mm) red LED board** with 6¼ in (160 mm) tall digits.
* **No woodwork, no wire splicing.** The LED panels stick to two steel bars with their own magnets, and printed clamps hold everything on a PVC pole. The only soldering is one small circuit board.

> **Units.** Measurements are inches first, with millimetres in brackets.
> Things sold in metric sizes stay metric: M3 screws, 30 mm buttons, and the 3D-printing files.

![The finish setup](docs/img/finish_setup.png)

![What the scoreboard shows](docs/img/display_preview.png)

| Requirement | How this design meets it |
|---|---|
| Under $150 | The parts that end up in the timer cost **≈ $105–135**. Supplies and the few tools you don't have add more; the honest totals are in [§2](#2-shopping-list). |
| 0.1 s accuracy | The clock itself makes GO, so the start is exact. The finish line is sampled 250 times a second, and each crossing is back-dated to the moment the beam broke. Typical error is **±5 ms**. |
| Red digital time board | Two outdoor **P10 red LED modules** (the panels used in shop signs) make a 64 × 16 LED board. |
| Works outdoors, 70,000 lux | Benewake TF-Luna sensor, rated for **70 klux** ambient light and tested by Benewake outdoors at 90 klux. It sits inside the box behind a small sun and rain hood. The display uses outdoor-rated modules. |
| Start mechanism | The board's own countdown, so **no start gate, button or pad is needed**. SOLO mode gives you time to walk to the start line. |
| Battery powered | One USB power bank runs the board and the sensor. |
| Mostly Amazon | All the electronics come from Amazon. The PVC pipe, rebar and steel bars come from a hardware store (or Amazon). |

### Kept simple on purpose

These were left out of the main build because they add cost or work without making the times better. Each one is an add-on in [§14](#14-add-ons) if you want it later.

| Left out | Why | Add it later? |
|---|---|---|
| Beeper | The big **SET → GO** on the board is the accurate cue: light is instant, sound takes 0.1 s to travel 40 yd. | ≈ $6, three wires |
| Separate sensor post and 15 ft cable | The sensor lives in the scoreboard box. That removes a post, a cable, two wire splices and two printed parts. | — |
| Key-fob remote | SOLO mode lets one person start the countdown and walk to the line. | ≈ $12 |
| Sun visor | Outdoor P10 panels are readable in sun without one. | Free (an old yard sign) |
| Weatherproof long-range sensor | The TF-Luna covers a 5 ft lane in full sun. | ≈ $50 (TFmini Plus) |

---

## Contents
1. [How it works](#1-how-it-works) (and why one gate is enough)
2. [Shopping list](#2-shopping-list)
3. [Tools, and which soldering iron](#3-tools-and-which-soldering-iron)
4. [3D printing](#4-3d-printing)
5. [Wiring](#5-wiring)
6. [Building the box](#6-building-the-box)
7. [Building the scoreboard](#7-building-the-scoreboard)
8. [Setting up the post](#8-setting-up-the-post)
9. [Flashing the firmware](#9-flashing-the-firmware)
10. [First power-up and setup](#10-first-power-up-and-setup)
11. [Using it](#11-using-it)
12. [Accuracy, range and battery life](#12-accuracy-range-and-battery-life)
13. [Troubleshooting](#13-troubleshooting)
14. [Add-ons](#14-add-ons)
15. [Repository layout](#15-repository-layout)

---

## 1. How it works

```
 TOP VIEW                               runners run this way ──▶
              ┌──────────────────────────────────────────────┬──────┐
   START  ●   │   lane, up to 5 ft (1.5 m) wide         beam ▲│      │
   LINE       │                                              ┃│      │
              └──────────────────────────────────────────────╂┴──────┘
                                                             ┃  2 ft (0.6 m) clear
                                                             ┃
                                    SCOREBOARD POST  →  ▐█◉  faces the START line;
                                                        the sensor (◉) is inside its box
```

* **The post** stands at the finish line, 2 ft (0.6 m) outside the lane. It holds:
  * two P10 red LED panels on steel bars, facing the start line;
  * a small electronics box with **START/STOP** and **MODE** buttons on the back;
  * a **Benewake TF-Luna** time-of-flight LiDAR inside that box, looking straight across the lane through a window in the box's side;
  * the power bank.
* **The sensor works as a *virtual beam*.** Anything closer than the lane's far edge (default 98 in / 2.5 m) counts as "beam broken". There's **no reflector to line up**, and the laser is eye-safe (Class 1).
* The board shows live tenths while the clock runs, then the final time to hundredths.

**Why LiDAR instead of a laser or IR beam?**
* Cheap IR and laser break-beams are swamped by direct sun. Many industrial photo-eyes are rated for only about 10,000 lux on the receiver.
* They also need a second powered or reflective post on the far side that has to stay lined up.
* The TF-Luna is specified for 70 klux, reads 250 times a second, and needs only one post.
* The trade-off is range. In full sun a **dark-clothed** runner is detected reliably out to about **8 ft (2.5 m)**, Benewake's 10%-reflectivity outdoor figure. With the post 2 ft off the lane, that's a **5 ft (1.5 m) lane**: plenty for one runner at a time.

### Do you need a start gate? No. Here's what you gain and give up.

With the countdown, the clock starts **at the instant the board shows GO**. That's exact, because the timer itself makes the GO. What to know:

* **Reaction time is included**, about 0.15–0.3 s. It works the same way as a track meet's gun start. It's fair as long as everyone starts the same way, but it isn't comparable to "first movement" timing with a start gate.
* **Runners start on what they see.** The board shows **SET** and then **GO** in 6 in (16 cm) letters, readable from 50 yd (45 m). Watching the board is also more accurate than listening for a beep, because sound takes about 0.1 s to travel 40 yd.
* **No false-start detection.** The board can't see the start line. Instead, after "1" it holds **SET** for a random ½–1½ s, so nobody can time their start to the GO.
* **Someone has to press START/STOP.** That can be:
  * a helper at the board (COUNT mode);
  * the runner, who then walks to the start while the board counts down (**SOLO** mode).
* **LAP mode needs no countdown at all.** The first crossing starts the clock and the next one stops it. It suits out-and-back shuttles and courses that start and finish at the same spot, and the time includes **no** reaction time.
* **You can add a start gate later.** The firmware still supports wireless gate heads ([§14](#14-add-ons)).

---

## 2. Shopping list

Prices are typical US prices in late 2026. They move around, so check before
you buy. The search terms find the right part.

### A. Parts that go into the timer (≈ $105–135)

| # | Part | Qty | ≈ Cost | What to search for / look for |
|---|---|---|---|---|
| 1 | **Benewake TF-Luna LiDAR** | 1 | $25–30 | "Benewake TF-Luna LiDAR". Get a listing that **includes the 6-pin cable with Dupont (2.54 mm) ends**; most do. Also sold by Mouser, DigiKey, RobotShop, SparkFun and Waveshare. |
| 2 | **P10 LED module, outdoor, single red, 32×16, HUB12, 1/4 scan** | 2 | $30–35 for the pair | "P10 outdoor red LED module 320x160". It must say **single color red** and **HUB12** (16-pin), not HUB75 or RGB. Prefer "outdoor" and ≥ 2000 cd/m². It comes with **magnets** on the back, a ribbon cable and a power lead. |
| 3 | **ESP32 dev board**, ESP-WROOM-32, 30-pin, USB-C, **headers already soldered** | 2-pack | $12–14 | "ESP32 ESP-WROOM-32 development board 30 pin USB-C". You use one; the other is a spare. |
| 4 | **74HCT245** (DIP-20) + a DIP-20 socket | 1 + 1 | $7–10 | "74HCT245 DIP". It turns the ESP32's 3.3 V signals into the 5 V the panels expect. Get **HCT**, not HC. The socket means the soldering iron never touches the chip. |
| 5 | **30 mm arcade buttons** with microswitches **and wires** | 1 pack | $10–12 | "30mm arcade button with wires". The pre-crimped wires push onto the switch, so there's no soldering at the button. |
| 6 | **Steel flat bar, 1" × ⅛" × 36"** (25 × 3 × 914 mm) | 2 | $14–20 | Hardware store ("Everbilt 1 in. x 3 ft. plain steel flat bar"), or Amazon ("steel flat bar 1/8 x 1"). Plain, hot-rolled or zinc-plated steel only. **Not aluminum or stainless** (magnets won't stick). **No cutting needed.** |
| 7 | ¾" Schedule 40 PVC pipe, 10 ft (or 5 ft) + one ½" × 24" rebar stake | 1 + 1 | $9–12 | Hardware store. Cut the pipe in half with any saw: one half is the pole, the other is a spare. |
| | | | **≈ $105–135** | |

### B. Small parts and supplies (≈ $45–60, sold in packs; most of it is left over)

| Part | Notes |
|---|---|
| 5 × 7 cm prototype boards (pack) with 2.54 mm male + female headers | You need one board. The **female headers** let the ESP32 plug in; a strip of **male header** pins takes the sensor cable. |
| 2 × 8-pin (16-pin) 2.54 mm **shrouded box header** | The panels' ribbon plugs into it. The shroud stops it going in backwards or one row off. |
| USB-A to bare-wire power cable, **22 AWG or thicker** | Search "USB to 2 pin bare wire 22AWG". It brings power from the power bank. A thin phone cable drops too much voltage. |
| Lever connectors, **Wago 221-415** (5-port) or similar, × 2 | One for 5 V and one for GND. They join the power wires with no soldering. |
| 22 AWG **solid-core** wire | A pre-cut, pre-stripped jumper-wire kit (about $7) is easiest. |
| M3 screw + nut kit (8, 10, 12, 16 mm lengths), **Phillips heads** | Your precision screwdriver set drives them. You need about 16 screws and 8 nuts (list in [§4](#4-3d-printing)). |
| Double-sided foam tape, about 1 mm (1/16 in) thick | Holds the sensor and the circuit board in the box. |
| Zip ties + a Velcro strap, if you don't have them | For the power bank and cables. |
| 16-pin IDC ribbon cable, 20 in (50 cm), **only if needed** | Only if the ribbon that came with the panels doesn't reach (about $6). |

### C. Power

| What | Notes | If you buy one |
|---|---|---|
| USB power bank with a **USB-A port rated 5 V ⎓ 3 A**, 10,000–20,000 mAh | Runs everything: panels, ESP32 and sensor. A 20,000 mAh bank lasts about 6–8 h at full brightness. One you already own works if a USB-A port says 5 V ⎓ 2.4 A or more (see [§5.4](#54-power)). | $20–25 |

### Honest totals

| | ≈ Cost |
|---|---|
| Timer parts (A) | $105–135 |
| Supplies (B), mostly left over | $45–60 |
| Tools you don't have yet ([§3](#3-tools-and-which-soldering-iron)), bought once | $45–80 |
| **Total** | **≈ $195–275** |
| Power bank (C), only if you don't have one | + $20–25 |

**The timer itself fits the $150 budget.** The rest is a one-time cost for a
soldering iron and packs of small parts you'll keep using.

**Ways to save:**
* buy the steel and PVC at a hardware store;
* use a USB-C laptop charger you already own for the iron;
* skip the IC socket (solder the 74HCT245 straight in, 2 seconds per pin).

---

## 3. Tools, and which soldering iron

### What you already have covers most of it

| Tool | Used for |
|---|---|
| **Wire strippers** | The USB power cable, the panels' power leads, and any wire you cut to length. |
| **Precision screwdriver set** | The M3 screws (buy Phillips-head ones). |
| **Multimeter** (if you have one; a $15 one is fine) | Checking for shorts before the first power-up, and checking 5 V. Strongly recommended, not strictly required. |
| **Any saw** | Only the PVC pipe needs cutting. A hacksaw, a wood handsaw, a miter saw or a coping saw all cut ¾" PVC easily. **Nothing metal needs cutting.** |
| A hammer | Driving the rebar stake. |
| A computer and a **USB-C data cable** | Loading the firmware. |

### What to buy (≈ $45–80)

| Tool | ≈ Cost | Notes |
|---|---|---|
| **Pinecil V2** soldering iron | $26–40 | See below. |
| **USB-C PD charger, 45–65 W** | $15–20 | Skip it if you have a USB-C laptop charger of 45 W or more. A phone charger is too weak. |
| Soldering-iron **stand with brass-wool tip cleaner** | $8–10 | The Pinecil doesn't come with one. |
| **Solder: 63/37 rosin-core, 0.8 mm (0.031 in)** | $8–10 | The easiest solder to use. It contains lead, so wash your hands afterwards. |
| Safety glasses, if you don't have any | $5 | For soldering. |

**Not needed:** flush cutters (your strippers' cutter works), helping hands (tape
the board to the table), heat-shrink and flux (there are no wire splices).

### Which soldering iron to buy

**Recommended: Pinecil V2 (≈ $26 from Pine64, ≈ $35–40 on Amazon).**
* **Easy to use.**
  * It's temperature-controlled, heats up in about 10 seconds, and goes to sleep when you set it down.
  * It's pen-sized with a fine tip that suits this kind of board.
* **Power.** It runs from a USB-C "PD" charger: **65 W** is best; 45 W works but heats more slowly.
* **What reviewers say.** It's widely called the best-value first iron
  ([Tom's Hardware](https://www.tomshardware.com/best-picks/best-soldering-irons),
  [botmonster](https://botmonster.com/hardware/choose-soldering-station-electronics-projects/)).
* **Where to buy.** From the Pine64 store, or an Amazon listing sold by an authorized reseller.

**Avoid the $10–15 plug-in irons with no temperature control.** They run too hot,
burn their tips, and make soldering harder than it needs to be.

### Never soldered before? A 15-minute primer

There are about **120 joints** on the board. Expect 2–3 hours the first time.

1. **Set the iron** to about **330 °C (625 °F)** for 63/37 solder. Put the
   stand on a heat-proof surface. Wear glasses, and work by an open window or a fan.
2. **Tin the tip.** Melt a little solder onto the hot tip, then wipe it in
   the brass wool. A shiny tip moves heat. A dull, black tip doesn't.
3. **A good joint** takes 2–3 seconds:
   * Touch the tip so it heats **the pad and the pin together**.
   * Feed solder into the joint, **not onto the tip**, until it flows around the pin.
   * Remove the solder, then the iron.
   * You should see a small, shiny cone. A ball sitting on top means the pad wasn't hot enough.
4. **Practise first.** Before the real board, solder 10–20 header pins on a spare
   protoboard. That's what the pack of boards is for.
5. **Bridges:** if solder joins two neighbouring pads, drag the clean, hot tip
   between them. Check the 5 V and GND rails with the multimeter's continuity
   beeper. **No beep between 5 V and GND** is what you want.

Adafruit's free [Guide to Excellent Soldering](https://learn.adafruit.com/adafruit-guide-excellent-soldering)
has photos of good and bad joints.

---

## 4. 3D printing

This assumes you have a 3D printer with a bed of at least **7.1 × 7.1 in (180 ×
180 mm)**. All parts are in [`cad/stl/`](cad/stl). Each one comes from a
parametric OpenSCAD file in [`cad/`](cad), and `cad/build.sh` rebuilds them all.

![Printed parts](docs/img/printed_parts.png)

| File | Qty | Orientation | ≈ Print | Size |
|---|---|---|---|---|
| `display_box.stl` **or** `display_box_mirror.stl` | 1 | Floor down | 4.5 h | 6.9 × 4.4 × 1.9 in (175 × 111 × 48 mm), hood and tabs included |
| `display_box_lid.stl` | 1 | Flat | 1.3 h | 6.9 × 2.6 × 0.1 in (175 × 67 × 3 mm) |
| `bar_clamp.stl` | 2 | Standing, as exported | 1.2 h each | 1.9 × 1.4 × 1.4 in (48 × 36 × 35 mm) |
| `box_clamp.stl` | 2 | Standing, as exported | 45 min each | 1.6 × 3.7 × 0.6 in (40 × 95 × 16 mm) |
| `tripod_adapter.stl` (¼"-20) **or** `tripod_adapter_5_8.stl` (5/8"-11) | optional | Base down | 40–60 min | Only for standing it on a tripod ([§8](#8-setting-up-the-post)) |

**Which box?** The sensor window must face the lane.
* `display_box.stl`: the post stands on the runners' **left** as they run toward it (the lane is to the post's right, seen from the start line).
* `display_box_mirror.stl`: the post stands on the runners' **right**.
* Not sure yet? Print `display_box.stl`, and put the post on the runners' left.

That's about **10 h of printing and under 200 g (½ lb) of filament**. The times are
slicer estimates, and they vary by printer.

**Settings:** PETG or ASA, 0.2 mm layers, 3–4 walls, 25% gyroid infill. **No
supports are needed for any part.**
* **Don't use PLA.** It softens at about 130 °F (55 °C), and a part left in summer
  sun or a hot car gets hotter than that.
* Print the box in **white or light grey** so the sensor stays cool.
* **Measure the TF-Luna first**, with calipers or a ruler. The tray is sized for
  the datasheet's 1.38 × 0.84 × 0.53 in (35 × 21.25 × 13.5 mm) plus a little
  clearance. If yours differs, change `luna_*` in `cad/common.scad` and run
  `cad/build.sh`.
* **Bought 1½ in (38 mm) wide steel bars?** Set `bar_w = 38.1` in
  `cad/common.scad` and rebuild `bar_clamp.stl`.

**Screws and nuts for the printed parts (M3, Phillips head):**

| Where | Screws | Nuts |
|---|---|---|
| Bar clamps: pole set screw + bar lock screw | 2 × M3 × 12 mm + 2 × M3 × 10 mm | 2 |
| Box clamps: to the box tabs + pole set screw | 4 × M3 × 16 mm + 2 × M3 × 12 mm | 6 |
| Box lid | 4 × M3 × 8–10 mm (they cut their own thread) | — |

The circuit board sits on four standoffs in the box. A square of foam tape on
each one holds it. If you have M2 × 6 mm self-tapping screws, they fit the
standoffs' holes too.

### Why no plywood, and why not print a whole panel?
* **Plywood isn't needed.** The P10 modules come with **magnets** on the back,
  because real LED signs snap the modules onto a steel frame. Two plain steel
  bars do the same job. The magnets can sit anywhere along a bar, so nothing has
  to be measured or drilled.
* **Printing a full backing panel isn't practical.** The board is 25¼ × 6¼ in
  (640 × 160 mm), and most printer beds are about 9 × 9 in (220 × 220 mm). It
  would take 4–6 pieces glued together, and a big, thin plastic sheet bends and
  warps in hot sun.

---

## 5. Wiring

GPIO numbers are printed beside the pins on the ESP32 board (D23, D18 and so
on; "RX2" is GPIO16 and "TX2" is GPIO17). The full pin map is in
[`firmware/TimingGate/pins.h`](firmware/TimingGate/pins.h).

### 5.1 The whole system

Everything is inside the one box, apart from the panels and the power bank.

```
 POWER BANK ── USB-A cable ──▶ Wago 5V / Wago GND ──┬── protoboard (ESP32, 74HCT245, sensor)
  (5 V ⎓ 3 A port)                                  ├── LED panel 1 power lead
                                                    └── LED panel 2 power lead
 TF-Luna ── its own 6-pin cable ──▶ 6-pin header on the protoboard
 protoboard 2×8 header ── ribbon ──▶ RIGHT panel IN ── short ribbon ──▶ LEFT panel IN
                                     (as seen from the front)
```

### 5.2 The protoboard

```
 ESP32        74HCT245 (DIP-20)        P10 "HUB12" 16-pin (2×8 box header → ribbon)
 ─────        ────────────────         ─────────────────────────────────────────────
 GPIO23 ───── A1 pin 2 │ B1 pin 18 ─── pin 12  R   (data)
 GPIO18 ───── A2 pin 3 │ B2 pin 17 ─── pin 8   CLK
 GPIO21 ───── A3 pin 4 │ B3 pin 16 ─── pin 10  SCLK / LAT / STB
 GPIO22 ───── A4 pin 5 │ B4 pin 15 ─── pin 1   OE
 GPIO32 ───── A5 pin 6 │ B5 pin 14 ─── pin 2   A
 GPIO33 ───── A6 pin 7 │ B6 pin 13 ─── pin 4   B
       GND ── A7 pin 8, A8 pin 9 (unused inputs)
        5V ── pin 1 DIR  and  pin 20 VCC
       GND ── pin 19 /OE and  pin 10 GND             GND ── HUB12 pins 3, 5, 7, 9, 11, 13, 15
                                                     (HUB12 pins 6, 14, 16 not connected)

 Sensor header (6 male pins in a row; mark pin 1):
   pin 1 ── 5V    pin 2 ── GPIO17 (TX2)    pin 3 ── GPIO16 (RX2)    pin 4 ── GND
   pins 5 and 6 ── nothing (they only hold the sensor cable's plug)
 Buttons:  GPIO27 ── START/STOP ── GND        GPIO14 ── MODE ── GND   (switch COM + NO)
 Power:    ESP32 VIN ── 5V    ESP32 GND ── GND    (from the Wago connectors)
```

**Wire list.** Tick each one off as you solder it.

| # | From | To | Note |
|---|---|---|---|
| 1 | ESP32 GPIO23 | 74HCT245 pin 2 | Data |
| 2 | ESP32 GPIO18 | 74HCT245 pin 3 | Clock |
| 3 | ESP32 GPIO21 | 74HCT245 pin 4 | Latch |
| 4 | ESP32 GPIO22 | 74HCT245 pin 5 | Output enable |
| 5 | ESP32 GPIO32 | 74HCT245 pin 6 | Row select A |
| 6 | ESP32 GPIO33 | 74HCT245 pin 7 | Row select B |
| 7 | 74HCT245 pin 18 | Box header pin 12 | |
| 8 | 74HCT245 pin 17 | Box header pin 8 | |
| 9 | 74HCT245 pin 16 | Box header pin 10 | |
| 10 | 74HCT245 pin 15 | Box header pin 1 | |
| 11 | 74HCT245 pin 14 | Box header pin 2 | |
| 12 | 74HCT245 pin 13 | Box header pin 4 | |
| 13 | 74HCT245 pins 1 + 20 | 5 V rail | |
| 14 | 74HCT245 pins 8, 9, 10, 19 | GND rail | |
| 15 | Box header pins 3, 5, 7, 9, 11, 13, 15 | GND rail | Every odd pin except 1 |
| 16 | ESP32 VIN (5V) | 5 V rail | |
| 17 | ESP32 GND | GND rail | |
| 18 | Sensor header pin 1 | 5 V rail | |
| 19 | Sensor header pin 2 | ESP32 GPIO17 (TX2) | The ESP32 talks to the sensor |
| 20 | Sensor header pin 3 | ESP32 GPIO16 (RX2) | The sensor talks to the ESP32 |
| 21 | Sensor header pin 4 | GND rail | |
| 22 | ESP32 GPIO27 | START/STOP button | The button's other wire → GND |
| 23 | ESP32 GPIO14 | MODE button | The button's other wire → GND |
| 24 | 5 V rail / GND rail | Wago 5 V / Wago GND | One 6 in (15 cm) wire each, 22 AWG or thicker |

**Notes:**
* **Pin 1 markings:**
  * **74HCT245:** pin 1 is next to the notch or dot. Pins 1–10 run down one side and 11–20 come back up the other.
  * **Box header:** pin 1 is marked with a small triangle, and the odd pins are all in one row.
  * **Sensor header:** put a marker dot on the board next to pin 1.
* **Female headers:** plug the ESP32 into the two 15-pin female headers *before* soldering them, so their spacing comes out right automatically.
* **Button wires:** if the button wires end in a small 2-pin plug, solder a 2-pin male header for each button (one pin to its GPIO, one to GND) and plug them in. If they end bare, solder them straight to the board.
* **Layout:** put the box header at the end of the board that will face the box's **top** notch, and the sensor header at the other end, nearest the sensor.

### 5.3 The sensor cable

The TF-Luna's own cable plugs straight onto the sensor header: no cutting or splicing.

| TF-Luna pin | Signal | Sensor header pin |
|---|---|---|
| 1 | +5V | 1 |
| 2 | RXD | 2 |
| 3 | TXD | 3 |
| 4 | GND | 4 |
| 5 | CONFIG | 5 (connected to nothing). **Never let it touch GND**: that switches the sensor to I²C. |
| 6 | not used | 6 (connected to nothing) |

* **Find pin 1 on the sensor's end of the cable** using the pin drawing in the TF-Luna datasheet, and follow that wire to its Dupont plug. Wire colours aren't standardised between sellers.
* If the plugs are separate, push each one onto its numbered pin. If they're in one 6-pin housing, put a marker dot on the pin-1 side of the housing and match it to the dot on the board.

### 5.4 Power
* Put the USB cable's red wire in the **5 V** Wago and its black wire in the **GND** Wago.
* Do the same with the two panels' power leads (red to 5 V, black to GND), and with the board's 5 V and GND wires. If a lead has a ring or fork terminal on it, cut it off and strip ⅜ in (10 mm).
* Use the power bank's **5 V ⎓ 3 A** USB-A port.
* The firmware caps the panels at `POWER_BUDGET_MA` (2.2 A by default) by dimming slightly when many LEDs are lit. A normal time like `12.34` draws about 1.4 A at full brightness.
* **Only a 2.4 A port?** Set `POWER_BUDGET_MA 1800` before flashing ([§9](#9-flashing-the-firmware)).

---

## 6. Building the box

1. **Build the protoboard** (§5.2):
   * Plug the ESP32 into its headers.
   * Fit the 74HCT245 in its socket.
   * **Before any power:** with the multimeter on continuity, check there's **no beep between the 5 V and GND rails**.
2. **Board into the box:** put a square of foam tape on each of the four standoffs at the box's **top** end (the end with the notch). Press the board on, box header toward the notch.
3. **Sensor into its tray:**
   * Put a strip of foam tape on the floor of the tray, between the stops.
   * Press the TF-Luna onto it, **lens face against the window** and its cable socket facing into the box.
   * Look in through the window from outside: you should see both lenses, with the box wall covering only the edges of the sensor.
4. **Sensor cable:** plug the cable into the sensor, then onto the sensor header (§5.3). Coil the spare length loosely beside the board.
5. **Buttons:** clip the two arcade buttons into the lid.
   * The **upper** button (one groove ring) is **START/STOP**.
   * The **lower** button (two rings) is **MODE**.
   * Push the pre-crimped wires onto each switch's COM and NO tabs, then connect them to the board.
6. **Power cable:** push the bare end of the USB power cable in through the hole in the box's **bottom** end, and tie a loose knot inside so a tug can't pull it out. Put its wires into the Wagos (§5.4).
7. **Clamps:** bolt the two **box clamps** to the box's four corner tabs with 4 × M3 × 16 mm screws, with the nuts on the clamp side.
   * The clamps' plates sit flat against the box floor.
   * The collars line up with each other, so the pole can pass through both.

The lid goes on last, after the panels are wired (§7.4).

## 7. Building the scoreboard

The right half of the picture at the top of this guide shows the back of the
finished post.

### 7.1 Look at your panels
* Lay the two P10 panels face-down side by side, with the arrows on their backs pointing the same way (up).
* Find the magnets: usually 2–3 per row, in two rows. Measure each row's height above the panel's **bottom edge**, for example 1½ in and 5 in (35 and 125 mm). The two bars have to sit at these heights.
* Note where each panel's **INPUT** connector and power socket are.

### 7.2 Cut the pole
* Cut the 10 ft PVC pipe in half with any saw: **60 in (1.52 m)**. Skip this if you bought a 5 ft pipe.
* Smooth the cut end with sandpaper if it's rough.

### 7.3 Hang everything on the pole
It's easiest to assemble on a table, then stand it up.
1. Slide the **box** (by its two clamp collars) onto the pole, lid facing back.
2. Slide the **two bar clamps** on above it, with their slots facing forward (away from the box).
   * Space them to match the magnet rows you measured.
3. Push a **steel bar** sideways through each bar clamp's slot.
   * **Don't centre the bars.** Put each bar's end **12½ in (32 cm) from the pole on the lane side**, so it lines up with the panels' edge. The spare 11 in (28 cm) then sticks out on the side away from the lane, where nobody runs past it.
   * Wrap the bare end with tape so it isn't sharp.
   * Lock each bar with an M3 × 10 mm screw down through the top of the clamp.
4. Put a nut in each collar's slot, add the M3 × 12 mm set screws, and tighten.
   * The box's **top end** should be level with the panels' bottom edge.
   * Set the display's bottom edge about **46 in (1.17 m)** above the ground for now. [§8](#8-setting-up-the-post) explains how to choose the height.

### 7.4 Panels
1. **Stick the panels on.**
   * Each panel's magnets snap onto the bars.
   * Butt the two panels tightly together, centred on the pole.
   * Their arrows point up, and their bottom edges line up.
   * If a row of magnets misses a bar, loosen that bar clamp and slide it up or down.
2. **Ribbon:** connect the box header to the **right-hand panel's INPUT** (as seen from the front).
   * The ribbon passes down through the notch in the box's top wall.
   * Then run the short ribbon from that panel's OUTPUT to the left panel's INPUT.
   * The start-up test tells you if this is backwards (§10).
3. **Power:** run both panels' power leads down through the same notch to the Wago connectors.
4. **Close the lid:** 4 × M3 screws. The cables lie in the notch.
5. **Safety (recommended for events):** loop a zip tie around each bar and a
   rib or handle on the panel's back, so a bump can't knock a panel off.

### 7.5 Power bank
Strap it to the pole below the box with Velcro, and plug in the USB cable.

---

## 8. Setting up the post

**Where it goes:**
* **At the finish line, 2 ft (0.6 m) outside the lane edge**, with the display **facing the start line**.
* On the side of the lane that matches your box (`display_box.stl`: the post is on the runners' left).
* **Why 2 ft?** The sensor can't see anything closer than 8 in (20 cm), and runners should pass well clear of the panels' edge.
* **Keep the lane to 5 ft (1.5 m) wide**, so its far edge is no more than 7 ft (2.1 m) from the post.

**Height:** the beam is about **5 in (13 cm) below the panels' bottom edge**. Everything slides on the pole, so pick the beam height first:
* For kids, or mixed groups: panels' bottom edge at **46 in (1.17 m)** puts the beam at 41 in (1.04 m), chest height for most kids and hip height for adults.
* For adults: panels' bottom edge at **53 in (1.35 m)** puts the beam at 48 in (1.22 m), chest height. The torso breaks the beam instead of a swinging hand.

**On grass:**
1. Hammer the rebar stake 12 in (30 cm) into the ground at that spot. Keep it upright.
2. Slide the pole over the stake. Turn it so the sensor window looks straight across the lane, at right angles to the running direction.
3. In wind, add a guy line from the top bar clamp to a tent peg.

**Cones:**
* Put one cone on the near lane edge, 2 ft (0.6 m) from the post, on the finish line. Runners pass **beyond** it.
* Put another on the far lane edge, no more than 7 ft (2.1 m) from the post.
* Make sure nothing (fence, bench, people waiting) is within 8 ft (2.5 m) of the window across the lane, or teach the lane width ([§10](#10-first-power-up-and-setup)).

**On a tripod** (driveways, tracks, gyms, or anywhere you can't drive a stake): a sturdy laser-level tripod or light stand works. On grass, the stake is steadier.
* **Check the tripod's screw.**
  * A thin camera screw is **¼"-20**. Print `tripod_adapter.stl` and use a ¼"-20 hex nut.
  * A thick screw, about the width of a finger, on a flat head is **5/8"-11** (most construction and laser-level tripods). Print `tripod_adapter_5_8.stl` and use a 5/8"-11 hex nut.
  * Press the nut into the pocket underneath with a drop of superglue, then screw the adapter onto the tripod.
* **Join the pole** with a ¾" PVC slip coupling (about $1): the adapter's plug goes in the bottom, the pole in the top. A wrap of tape on the plug takes up any slack.
* **Use a shorter pole.** The tripod replaces the bottom of the pole. Cut the pole to **62 in minus the tripod's head height**, for example 32 in (0.81 m) for a head at 30 in (0.76 m). The spare half of the pipe is long enough.
  * The display's bottom edge can then go anywhere from **10 in above the tripod head** up to 57 in (1.45 m).
  * Some construction tripods don't go lower than about 38 in (0.97 m). Then the beam can't go below about 43 in (1.09 m), which still suits most runners.
* **Keep it from tipping.** The post weighs about 7 lb (3 kg), and the board catches wind about 4 ft up.
  * Spread the legs fully and keep the centre column down.
  * Hang a sandbag or a gallon jug of water (8 lb) from the centre of the tripod.
  * Turn the tripod so no leg points into the lane: one leg straight away from the lane, the other two out to the sides.
  * In gusty wind, add a guy line from the top bar clamp to a weight, or use the stake instead.
* Strap the power bank to the tripod's centre column.

**Sun:**
* Don't point the sensor window straight at a low sun (early morning or evening). Run the lane the other way, or put the post on the other side and print the mirrored box.
* Face the scoreboard away from the sun if you can.

---

## 9. Flashing the firmware

The firmware is in [`firmware/TimingGate/`](firmware/TimingGate). It's one
sketch, it needs **no extra libraries**, and its defaults are already set for this
kit (`BUILD_DISPLAY_UNIT 1`, `ONE_GATE_KIT 1`).

**Arduino IDE 2.x**
1. Install the [Arduino IDE](https://www.arduino.cc/en/software). Then open
   Boards Manager and install **"esp32 by Espressif Systems"** (version 3.x;
   2.x also works).
2. Plug the ESP32 in with a **data** USB-C cable. If no port appears, install the
   USB driver for your board's chip (**CP210x** or **CH340**, printed on the
   chip near the USB socket).
3. Open `firmware/TimingGate/TimingGate.ino`, choose board **"ESP32 Dev
   Module"** and your port, then click **Upload**. If it hangs at
   "Connecting…", hold the board's **BOOT** button until the upload starts.
4. **Never connect the computer and the power bank at the same time.**
   Unplug the power bank while flashing.

Flash the ESP32 *before* you build the board. That way you know it works.

**PlatformIO:** `cd firmware && pio run -e display -t upload`.

**Settings you might change** are all in
[`config.h`](firmware/TimingGate/config.h):

| Setting | What it does |
|---|---|
| `SOLO_DEFAULT_S` | Walk-back time in SOLO mode. Also changeable on the setup screen. |
| `GO_HOLD_MIN_MS` / `GO_HOLD_MAX_MS` | The random SET hold before GO. Set both to 0 for a steady 3-2-1-GO. |
| `DISPLAY_INCHES` | Inches (1) or cm (0) on the setup screen. |
| `POWER_BUDGET_MA` | Panel current cap, to suit your power bank. |
| `MIN_RUN_MS`, `REARM_DELAY_MS`, `MIN_LAP_MS` | Timing filters. |
| `BEEP_DISTANCE_FT`, `BUZZER_ACTIVE_LOW` | Only for the optional beeper ([§14](#14-add-ons)). |

---

## 10. First power-up and setup

1. **Self-test.** At power-up the board shows **"P1"** on the left panel and
   **"P2"** on the right for about a second.

   | What you see | Fix |
   |---|---|
   | P1 and P2 swapped | Set `PANEL_SWAP_ORDER 1`, or swap the ribbons. |
   | One panel upside down | That panel is mounted upside down. Its arrow should point up. |
   | Inverted: everything lit except the letters | Flip `PANEL_DATA_ACTIVE_LOW`. |
   | Nothing at all | Check the 5 V power, then try `PANEL_OE_ACTIVE_HIGH 0`. |

2. **Ready screen.** It shows the mode at top left (**CNT**), the sensor's status
   (**F**) at bottom left, and **0.00**.

   | Status letter | Meaning |
   |---|---|
   | `F` steady | The sensor is working and the beam is clear. |
   | `F` blinking | The beam is blocked. |
   | `-` | No data from the sensor. Check its cable (§13). |

3. **Beam test.** Walk through the beam. The `F` blinks while you're in it.
4. **Setup screen.** Hold **both buttons for 3 s**. It shows:

   | Line | Example | Meaning |
   |---|---|---|
   | Top | `F* 72 OK` | The sensor (`*`), its live distance in **inches**, and its state: OK, BK = blocked, -- = no data, ER = error. |
   | Bottom | `SOLO 20S` | The SOLO walk-back time. |

   The buttons on this screen:

   | Button | Action |
   |---|---|
   | **MODE**, short press | Change the SOLO time (10 / 15 / 20 / 30 / 45 / 60 s). |
   | **START/STOP**, hold | Teach the lane (below). |
   | **START/STOP**, short press | Leave the setup screen. |

5. **Teach the lane width.** This is optional, but recommended near fences, walls or
   benches.
   1. Have someone stand at the **far edge** of the lane.
   2. On the setup screen, **hold START/STOP**. The board shows `STEP OUT` with a 3-2-1. The person steps out of the beam.
   3. The board measures for 1 s and then shows **`RANGE` / `90 IN`**: their distance plus 6 in (15 cm). The setting is saved.
   4. If it saw nothing, it shows `DEFAULT` and keeps 98 in (2.5 m).

---

## 11. Using it

### Modes (short-press MODE when the clock isn't running)

| Mode | Starts when… | Stops when… | Good for |
|---|---|---|---|
| **COUNT** (`CNT`) | Someone presses START/STOP. The board counts **3 – 2 – 1**, holds **SET** for a random ½–1½ s, then shows **GO**. The clock starts exactly at GO. | The runner breaks the beam | Races and drills with a helper |
| **SOLO** | You press START/STOP, then walk to the start. The board counts down from 20 (or your setting) in big digits, then 3 – 2 – 1 – SET – GO. | The runner breaks the beam | Training alone. Walking pace is about 1½ yd (1.3 m) per second, so use 20 s for 20 yd, 30 s for 40 yd, and 45–60 s for longer. Walking back through the finish beam during the countdown is ignored. |
| **LAP** | The **first** beam break | The **next** beam break, at least 3 s later | Out-and-back shuttles, loops, and obstacle courses that start and end at the same spot. Start from a step or two behind the line (a flying start): no reaction time is included. |

### Buttons

| Button | Short press | Hold 1.5 s |
|---|---|---|
| **START/STOP** | Begin the countdown (COUNT/SOLO), or a manual start (LAP). While running: manual stop. During a countdown: cancel. | Reset / cancel the run |
| **MODE** | Next mode | Next brightness (100 → 60 → 35 → 15%) |
| **Both** | — | Hold 3 s: setup screen |

### What you'll see
* **Running:** live tenths (`12.3`, `1:05.3`).
* **Finish:** the final time blinks for 2 s. Under 100 s it shows hundredths
  (`12.34`); longer runs show `M:SS.t`.
* **Re-arming:** after a finish, the result stays on screen until the next start.
* Every result, and the session's best, is also printed to the ESP32's USB
  serial port (115200 baud), so a laptop can log a session.

---

## 12. Accuracy, range and battery life

**Timing error budget** (COUNT/SOLO, typical):

| Source | Error | Notes |
|---|---|---|
| Start | 0 ms | The clock itself makes GO, and the board shows it within a few ms. |
| LiDAR sampling (250 Hz) | 0–4 ms | |
| Detection filter | 0 ms | Needs 2 blocked readings in a row, but the crossing is back-dated to the first. |
| Serial delay | corrected | Each reading is time-stamped by when it arrived. |
| Clock drift over a run | < 0.1 ms | Crystal oscillator. |
| **Total** | **≈ ±5 ms** | 20× better than the 0.1 s target. |

What matters more in real life is how the athlete starts and finishes:
* **Reaction time** (0.15–0.3 s) is part of every COUNT/SOLO time, as at a
  track meet. LAP mode with a flying start leaves it out.
* **Which body part breaks the beam first.** A hand or knee can arrive about 1 ft (30 cm) before the torso. Every single-beam system, including commercial ones, has this.
  * Set the beam at chest height (§8) and keep the setup the same between runs.
  * The beam is only about 3 in (7 cm) wide at 7 ft (2 m).
  * To check accuracy yourself, film a run in slow motion (240 fps) and compare.

**Range:** 8 in to 8 ft (0.2–2.5 m) for dark clothing in full sun, and farther
for light clothing or shade. With the post 2 ft (0.6 m) off the lane, that's a
5 ft (1.5 m) lane.

**Battery life (estimates):** the board, ESP32 and sensor draw about 1.5–2.3 A at
full brightness.
* A 10,000 mAh bank lasts about 3–4 h.
* A 20,000 mAh bank lasts about 6–8 h.
* Lower brightness (MODE hold) lasts much longer.

**Weather:**
* The outdoor P10 fronts are IP65-rated. The box and sensor are splash-resistant: the hood keeps rain off the window, and the box's cable hole faces down.
* In steady rain, pack up. **Don't cover the window with clear plastic or tape**: the sensor sees it as something in the beam.
* The sensor works from 14 to 140 °F (−10 to 60 °C).

---

## 13. Troubleshooting

| Symptom | Fix |
|---|---|
| Ready screen shows `-` instead of `F` | No data from the sensor. Check the cable is on the sensor header the right way round (pin 1 = 5 V), that sensor pin 3 (TXD) goes to GPIO16, and that pin 5 isn't touching GND. Check for 5 V between header pins 1 and 4. |
| Beam "blocked" with nobody there | Something is inside the range: grass, a fence, a person. Teach the lane (§10.5), or turn the pole slightly. Check the sensor sits flat against the window: if it's tilted, the box wall can block the beam. |
| Fast runners in dark clothes sometimes missed | Narrow the lane to 5 ft (1.5 m), keep the post 2 ft (0.6 m) from it, and raise the beam to chest height. |
| Garbled or flickering panels | Try `PANEL_SPI_HZ 2000000`, keep the ribbon short, and check the 74HCT245 has 5 V on pins 1 and 20. |
| Panels dim, or the power bank cuts out | The bank's port can't supply enough. Use a 5 V ⎓ 3 A port, or lower `POWER_BUDGET_MA`. |
| A panel slid or fell | The bar isn't level with its magnet row. Re-measure (§7.1) and move the bar clamp. Add the safety zip ties. |
| Countdown doesn't start | Check you're in COUNT or SOLO mode. A short press of START/STOP during a countdown cancels it. |
| ESP32 won't upload | Hold BOOT while the upload starts. Use a data cable, not a charge-only one, and unplug the power bank. |

You can run the logic tests on any PC with `firmware/test_host/run_tests.sh`.
It runs the unit tests and compile-checks the firmware for every unit and kit
type and both ESP32 core versions.

---

## 14. Add-ons

None of these are needed. Each one plugs into the build without changing anything else.

* **Beeper (≈ $6).** Adds countdown beeps, a long GO beep, finish beeps and a new-best fanfare.
  * Buy a pack of **3-pin "active buzzer modules"** (pins VCC, GND, I/O), "high level trigger".
  * VCC → 5 V rail, GND → GND rail, I/O → **GPIO4**. Mount it under the box, with the wires through the power hole.
  * A "low level trigger" module also works: power it from the ESP32's **3V3** pin instead of 5 V, and set `BUZZER_ACTIVE_LOW 1`.
  * For more volume, use an SFM-27 piezo (≈ 95 dB) switched by an NPN transistor: GPIO4 → 1 kΩ → base, emitter → GND, collector → SFM-27 black, SFM-27 red → 5 V.
  * Runners should still start on the board's GO. If they must start on the beep, set `BEEP_DISTANCE_FT` to their distance from the board: sound takes 0.11 s to cover 40 yd.
* **Key-fob remote (≈ $12).** It lets you start the countdown from the start line.
  * Get a **433 MHz 1-channel relay receiver with a key fob**, rated **DC 5 V** (many are 5–30 V), with a **momentary** mode.
  * Wire VCC → 5 V, GND → GND, relay COM → GND, relay NO → **GPIO25**. It then acts exactly like the START/STOP button.
  * Check the listing for momentary mode: some kits latch only. Expect about 100 ft (30 m) of range with a stock fob.
* **Sun visor (free).** Cut a 26 × 5 in (660 × 130 mm) strip of black corrugated plastic (an old yard sign). Lay it on top of the panels so it sticks out 3 in (75 mm) in front, and zip-tie it to the top bar. It makes the digits pop in midday sun.
* **Wider lanes and a weatherproof sensor:** the Benewake **TFmini Plus** (≈ $50; IP65; 0.1–4 m at 10% reflectivity in 70 klux sun) uses the same serial protocol, so it covers lanes up to about 10 ft (3 m).
  * It's a different shape (35 × 18.5 × 21 mm): measure it and set `sens_w`, `sens_h` and `sens_d` at the top of `cad/display_box.scad`, then rebuild the box.
  * Wire its 5 V, GND, TXD and RXD to sensor-header pins 1, 4, 3 and 2. Check its datasheet for its cable's pin order.
* **Wireless start gate.** Add a gate at the start line to get "first movement" times with no reaction time, plus false-start detection.
  * Build one **gate head**:
    * an ESP32 and a second TF-Luna;
    * the prints `gate_head_body`, `gate_head_lid` and `pole_socket` (wiring in [`docs/gate_head.md`](docs/gate_head.md));
    * flashed with `BUILD_DISPLAY_UNIT 0`.
  * Reflash the scoreboard with `ONE_GATE_KIT 0`.
  * MODE then also offers **GATE** (start gate → finish) and **PAD** (lift-off from a touch pad, made with `button_puck`).
  * The gates talk over ESP-NOW radio (100–200 m line-of-sight), with no Wi-Fi router.
* **More panels:** set `PANELS_WIDE 3` for a 96-pixel-wide board, with room for a lane or athlete number. Use 48 in steel bars.

---

## 15. Repository layout

```
README.md                  this guide
docs/gate_head.md          wireless start-gate head (add-on)
docs/img/                  pictures used in this guide
firmware/
  TimingGate/              Arduino sketch (scoreboard and gate heads)
    config.h               ← all settings
    pins.h                 pin map
    app_display.cpp        scoreboard program
    app_gate.cpp           wireless gate-head program (add-on)
    race.*                 timing state machine (modes, countdown)
    tfluna.*               TF-Luna parser + beam detector
    p10_display.*, p10_scan.h   HUB12 P10 panel driver
    gfx.*                  7-segment digits + 5x7 font
    radio.*                ESP-NOW link (add-on)
  platformio.ini           PlatformIO alternative
  test_host/               PC unit tests + compile check
cad/
  display_box.scad         electronics box with the sensor tray, window and hood; button lid
  display_frame.scad       bar clamps + box clamps
  common.scad              shared sizes (PVC, screws, TF-Luna, steel bar)
  assembly_preview.scad    picture of the whole setup (not a print)
  gate_head.scad, pole_socket.scad, button_puck.scad, tripod_adapter.scad
  stl/                     ready-to-print STLs
  build.sh                 regenerate the STLs
```

---

### Sources
* **Benewake TF-Luna** datasheet and manual: 70 klux ambient immunity; 0.2–8 m at 90% and 0.2–2.5 m at 10% reflectivity outdoors at 90 klux; 250 Hz maximum frame rate.
  * [A05 datasheet (Waveshare copy)](https://files.waveshare.com/upload/c/c3/SJ-GU-TF-Luna_A05_Datasheet.pdf)
  * [Mouser product page](https://www.mouser.co.za/new/benewake/benwake-tf-luna-lidar-sensors/)
  * [Lumenier](https://www.lumenier.com/products/benewake-tf-luna-lidar)
* **TF-Luna cable** (1.25 mm 6-pin to Dupont, included in most listings; the sensor end is a JST GH connector):
  * [Meshnology listing](https://meshnology.com/products/benewake-tf-luna-lidar-rangefinder-0-2-8m-uart-i2c-5v-for-arduino-pixhawk)
  * [RobotShop forum](https://community.robotshop.com/forum/t/whats-the-electrical-connector-on-the-tf-luna-lidar-sensor/99629)
* **TFmini Plus** datasheet: [SparkFun](https://cdn.sparkfun.com/assets/d/3/5/0/7/SJ-GU-TFmini_Plus-01-A04-Datasheet_EN_updated_4.4.19.pdf)
* **Outdoor single-red P10 modules** (≈2000 cd/m², IP65):
  * [toolboom](https://toolboom.com/en/Outdoor-LED-Module-P10-Red-320-160-mm-32-16-dots-IP65-2000-nt.php)
  * [Color Vision](https://colorvision-led.en.made-in-china.com/product/RXTEmcbUuDpi/China-Wholesale-P10-Outdoor-Single-Red-Color-LED-Display-Module-320X160mm.html)
* **P10 mounting.** Magnet and screw positions aren't standardised between brands, which is why the bar clamps slide:
  * [Hikvision LED module flyer](https://www.hikvision.com/content/dam/hikvision/en/brochures-download/display-product-documents/led-displays/module/Flyer_Regular-LED-Module.pdf)
* **P10 panel current** (about 2.3–2.9 A per panel with every LED on): [auschristmaslighting.com](https://auschristmaslighting.com/threads/p10-panels-and-power-draw.7749/post-82467)
* **SFM-27 beeper** (add-on; 3–24 V, about 95 dB, up to about 30 mA at 5 V, hence the transistor): [Makers Electronics](https://makerselectronics.com/product/sfm-27-piezo-buzzer-alarm-3-24vdc-95db-30x15mm/)
* **1" × ⅛" × 3 ft steel flat bar** at hardware stores: [RONA (Precision)](https://rona.ca/en/product/precision-flat-bar-carbon-steel-multi-purpose-3-ft-l-x-1-in-w-x-1-8-in-t-142-042-63865396)
* **433 MHz 5–30 V relay receiver with momentary mode** (add-on): [Tinkersphere](https://tinkersphere.com/power/4376-dc-5v-30v-433mhz-1-channel-rf-wireless-remote-control-relay-switch-module-receiver-transmitter-kit.html)
* **Soldering irons:**
  * [Tom's Hardware](https://www.tomshardware.com/best-picks/best-soldering-irons)
  * [botmonster](https://botmonster.com/hardware/choose-soldering-station-electronics-projects/)
* **TF-Luna price reference:**
  * [camelcamelcamel](https://camelcamelcamel.com/product/B088BBJ9SQ)
  * [Waveshare](https://www.waveshare.com/tf-luna-lidar-range-sensor.htm)
