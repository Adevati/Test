# DIY Sunlight-Proof Finish Gate + Red LED Scoreboard

This is a **one-gate finish timer** for sprints, shuttle runs and obstacle courses, for backyard use and small competitions.
* **How a run works.** The scoreboard counts the runner down (**3 – 2 – 1 – SET – GO**) and the clock starts at GO. An eye-safe LiDAR "beam" at the finish line stops it.
* **Hardware.** It runs on one USB power bank, reads to **0.01 s**, and has a **25 × 6¼ in (640 × 160 mm) red LED board** with 6¼ in (160 mm) tall digits.
* **No woodwork.** There's **no plywood and no drilling**: the LED panels stick to two steel bars with their own magnets, and printed clamps hold everything on a PVC pole.

> **Units.** Measurements are inches first, with millimetres in brackets.
> Things sold in metric sizes stay metric: M3 screws, 30 mm buttons, and the 3D-printing files.

![The finish setup](docs/img/finish_setup.png)

![What the scoreboard shows](docs/img/display_preview.png)

| Requirement | How this design meets it |
|---|---|
| Under $150 | The parts that end up in the timer cost **≈ $125–145**. Starting with no tools or supplies costs more; the honest totals are in [§2](#2-shopping-list). |
| 0.1 s accuracy | The clock itself makes GO, so the start is exact. The finish line is sampled 250 times a second, and each crossing is back-dated to the moment the beam broke. Typical error is **±5 ms**. |
| Red digital time board | Two outdoor **P10 red LED modules** (the panels used in shop signs) make a 64 × 16 LED board. |
| Works outdoors, 70,000 lux | Benewake TF-Luna sensor, rated for **70 klux** ambient light and tested by Benewake outdoors at 90 klux. A 1.4 in (35 mm) sun hood shades it. The display uses outdoor-rated modules, with an optional visor. |
| Start mechanism | The board's own countdown, so **no start gate, button or pad is needed**. SOLO mode gives you time to walk to the start line. An optional $12 key-fob remote can start it from the start line. |
| Battery powered | One USB power bank runs the board and the sensor. |
| Mostly Amazon | All the electronics come from Amazon. The PVC pipe, rebar and steel bars come from a hardware store (or Amazon). |

---

## Contents
1. [How it works](#1-how-it-works) (and why one gate is enough)
2. [Shopping list](#2-shopping-list)
3. [Tools, and which soldering iron](#3-tools-and-which-soldering-iron)
4. [3D printing](#4-3d-printing) (and why there's no plywood)
5. [Wiring](#5-wiring)
6. [Building the sensor pod](#6-building-the-sensor-pod)
7. [Building the scoreboard](#7-building-the-scoreboard)
8. [Setting up the posts](#8-setting-up-the-posts)
9. [Flashing the firmware](#9-flashing-the-firmware)
10. [First power-up and setup](#10-first-power-up-and-setup)
11. [Using it](#11-using-it)
12. [Accuracy, range and battery life](#12-accuracy-range-and-battery-life)
13. [Troubleshooting](#13-troubleshooting)
14. [Upgrades](#14-upgrades) (remote, wireless start gate, bigger board)
15. [Repository layout](#15-repository-layout)

---

## 1. How it works

```
 TOP VIEW                                   runners run this way ──▶
               ┌────────────────────────────────────────────────┬──────────┐
   START  ●    │   lane, up to 6½ ft (2 m) wide            beam ▲│          │
   LINE        │                                                ┃│          │
               └────────────────────────────────────────────────╂┴──────────┘
                                                  SENSOR POST → ◉  8–16 in (0.2–0.4 m)
                                                                │  outside the lane edge
                                     15 ft (4.5 m) USB cable →  │
                                                                │
                                              SCOREBOARD POST → ▐█  faces the START line,
                                                                    3–6 ft (1–2 m) further out
```

* **Sensor post.** A **Benewake TF-Luna** time-of-flight LiDAR sits in a printed pod on a ¾" PVC pole at hip-to-chest height, pointed straight across the lane.
  * It works as a *virtual beam*: anything closer than the lane width (default 98 in / 2.5 m) counts as "beam broken".
  * There's **no reflector and no second post to line up**, and the laser is eye-safe (Class 1).
* **Scoreboard post.** It holds:
  * two P10 red LED panels on steel bars;
  * a small electronics box with **START/STOP** and **MODE** buttons;
  * a loud beeper;
  * the power bank.

  It runs the clock and reads the sensor directly over the cable, so there's no radio to pair. It shows live tenths while the clock runs, then the final time to hundredths.

**Why LiDAR instead of a laser or IR beam?**
* Cheap IR and laser break-beams are swamped by direct sun. Many industrial photo-eyes are rated for only about 10,000 lux on the receiver.
* Both kinds also need a second powered or reflective post that has to stay lined up.
* The TF-Luna is specified for 70 klux, reads 250 times a second, and needs only one post.
* The trade-off is range. In full sun a **dark-clothed** runner is detected reliably out to about **8 ft (2.5 m)**, which is Benewake's 10%-reflectivity outdoor figure. Keep lanes to 6½ ft (2 m) or less.

### Do you need a start gate? No. Here's what you gain and give up.

With the countdown, the clock starts **at the instant the board shows GO**. That's exact, because the timer itself makes the GO. That makes a start gate, button or pressure pad optional. What to know:

* **Reaction time is included**, about 0.15–0.3 s. It works the same way as a track meet's gun start. It's fair as long as everyone starts the same way, but it isn't comparable to "first movement" timing with a start gate.
* **Watch the board, not the beep.** Light is instant. Sound takes about **0.1 s to travel 40 yd**, so someone who starts on the beep from far away gets a slower time.
  * The board shows **SET** and then **GO** in 6 in (16 cm) letters, and you can read them easily from 50 yd (45 m).
  * If your athletes must start on the beep, set `BEEP_DISTANCE_FT` and the timer corrects for it (see [§12](#12-accuracy-range-and-battery-life)).
* **No false-start detection.** The board can't see the start line. Instead, after "1" it holds **SET** for a random ½–1½ s, so nobody can time their start to the GO.
* **Someone has to press START/STOP.** That can be:
  * a helper at the board (COUNT mode);
  * the runner, who then walks to the start while the board counts down (**SOLO** mode);
  * the optional key-fob remote, from the start line ([§14](#14-upgrades)).
* **LAP mode needs no countdown at all.** The first crossing starts the clock and the next one stops it. It suits out-and-back shuttles and courses that start and finish at the same spot, and the time includes **no** reaction time.
* **You can add a start gate later.** The firmware still supports wireless gate heads ([§14](#14-upgrades)).

---

## 2. Shopping list

Prices are typical US prices in late 2026. They move around, so check before
you buy. The search terms find the right part.

### A. Parts that go into the timer (≈ $125–145)

| # | Part | Qty | ≈ Cost | What to search for / look for |
|---|---|---|---|---|
| 1 | **Benewake TF-Luna LiDAR** | 1 | $25–30 | "Benewake TF-Luna LiDAR". Get a listing that **includes the 6-pin cable**. Also sold by Mouser, DigiKey, RobotShop, SparkFun and Waveshare. |
| 2 | **P10 LED module, outdoor, single red, 32×16, HUB12, 1/4 scan** | 2 | $30–35 for the pair | "P10 outdoor red LED module 320x160". It must say **single color red** and **HUB12** (16-pin), not HUB75 or RGB. Prefer "outdoor" and ≥ 2000 cd/m². It comes with **magnets** on the back, a ribbon cable and a power lead. |
| 3 | **ESP32 dev board**, ESP-WROOM-32, 30-pin, USB-C, **headers already soldered** | 2-pack | $12–14 | "ESP32 ESP-WROOM-32 development board 30 pin USB-C". You use one; the other is a spare. |
| 4 | **74HCT245** (DIP-20) + a DIP-20 socket | 1 + 1 | $7 | "74HCT245 DIP". It turns the ESP32's 3.3 V signals into the 5 V the panels expect. Get **HCT**, not HC. |
| 5 | **30 mm arcade buttons** with microswitches **and wires** | 1 pack | $10–12 | "30mm arcade button with wires". Packs with pre-crimped wires plug straight onto the switch, so there's no soldering at the button. |
| 6 | **SFM-27 piezo beeper**, 3–24 V, ≈ 95 dB | 1 pack | $7–8 | "SFM-27 buzzer". Much louder than the tiny PCB buzzers, so you can hear the countdown from the start line. |
| 7 | **USB 2.0 extension cable, A-male to A-female, 15 ft (4.5 m)** | 1 | $7–9 | You cut it to make a plug-in sensor cable (4 wires inside, sturdy keyed plug). |
| 8 | **Steel flat bar, 1" × ⅛"** (25 × 3 mm), 24–36 in (0.6–0.9 m) long | 2 | $14–20 | Hardware store ("Everbilt 1 in. x 3 ft. plain steel flat bar"), or Amazon ("steel flat bar 1/8 x 1"). Plain, hot-rolled or zinc-plated steel only. **Not aluminum or stainless** (magnets won't stick). |
| 9 | ¾" Schedule 40 PVC pipe, 10 ft + two ½" × 24" rebar stakes | 1 + 2 | $13 | Hardware store. These make the two poles. |
| | | | **≈ $125–145** | |

### B. Small parts and supplies (≈ $55–70, sold in packs; most of it is left over)

| Part | Notes |
|---|---|
| 5 × 7 cm prototype boards (pack) with 2.54 mm male + female headers | You need one board. Use **female headers** so the ESP32 plugs in. |
| 2 × 8-pin (16-pin) 2.54 mm **shrouded box header** | The panels' ribbon plugs into it. The shroud stops it going in backwards. |
| NPN transistor (2N2222A / PN2222 / 2N3904 / S8050) + **1 kΩ** resistor | Switches the beeper. |
| USB-A to bare-wire power cable, **22 AWG or thicker** | Search "USB to 2 pin bare wire 22AWG". It brings power from the power bank. A thin phone cable drops too much voltage. |
| Lever connectors, **Wago 221-415** (5-port) × 2 | One for 5 V and one for GND. They join the power wires with no soldering. |
| 22 AWG hook-up wire, a few colours (solid core is easiest on the board) | |
| Heat-shrink tubing assortment | Insulates the splices. |
| M3 screw + nut kit (8, 10, 12, 16 mm lengths) | You need about 20 screws and 10 nuts. The full list is in [§4](#4-3d-printing). |
| Double-sided foam tape, about 1 mm (1/16 in) thick | Stops the sensor rattling. |
| Zip ties + Velcro straps | For the power bank, beeper and cables. |
| 16-pin IDC ribbon cable, 20 in (50 cm), **only if needed** | Only if the ribbon that came with the panels doesn't reach (about $6). |
| Black corrugated plastic (an old yard sign), 26 × 5 in (660 × 130 mm), *optional* | Sun visor. |

### C. Power

| What | Notes | If you buy one |
|---|---|---|
| USB power bank with a **USB-A port rated 5 V ⎓ 3 A**, 10,000–20,000 mAh | Runs everything: panels, ESP32 and sensor. A 20,000 mAh bank lasts about 6–8 h at full brightness. | $20–25 |

### Honest totals

| | ≈ Cost |
|---|---|
| Timer parts (A) | $125–145 |
| Supplies (B), mostly left over for future projects | $55–70 |
| Power bank (C), if you don't have one | $20–25 |
| Tools ([§3](#3-tools-and-which-soldering-iron)), bought once | $120–140 |
| **Starting with nothing at all** | **≈ $320–380** |

**The timer itself fits the $150 budget.** The rest is a one-time cost for tools
and packs you'll keep using.

**Ways to save:**
* buy the steel at a hardware store (about $10 a bar);
* skip the Wago connectors and solder the power joins instead;
* skip the optional tools;
* borrow a multimeter.

---

## 3. Tools, and which soldering iron

### Which soldering iron to buy

**Recommended: Pinecil V2 (≈ $30) plus a 65 W USB-C PD charger.**
* **Easy to use.**
  * It's temperature-controlled, heats up in about 10 seconds, and goes to sleep when you set it down.
  * It's pen-sized with a fine tip that suits this kind of board.
* **Power.** It runs from a USB-C "PD" charger.
  * A **65 W** charger is best. 45 W works, but heats more slowly.
  * A modern USB-C laptop charger works. Otherwise a 65 W charger is about $15–20.
* **What reviewers say.** It's widely called the best-value first iron: "nothing else at $30 is close"
  ([Tom's Hardware](https://www.tomshardware.com/best-picks/best-soldering-irons),
  [botmonster](https://botmonster.com/hardware/choose-soldering-station-electronics-projects/)).
* **Where to buy.** From the Pine64 store, or an Amazon listing sold by an authorized reseller.
* **Add a stand with brass-wool tip cleaner** (about $10). The Pinecil doesn't come with one.

**If you'd rather have a bench station:** the **Hakko FX-888DX** (≈ $105–150).
* It's a sturdy classic, with the stand included and fast heat recovery.
* It's overkill for this project, but it'll last decades
  ([microcontrollerslab](https://microcontrollerslab.com/best-soldering-irons-stations-diy-electronics-buying-guide/)).

**Avoid the $10–15 plug-in irons with no temperature control.** They run too hot,
burn their tips, and make soldering harder than it needs to be.

### Everything else

| Tool | ≈ Cost | Needed? | Used for |
|---|---|---|---|
| Soldering iron + 65 W USB-C charger + stand | $45–60 | **Yes** | The protoboard and the two sensor-cable splices |
| Solder: **63/37 rosin-core, 0.8 mm (0.031 in)** | $8–10 | **Yes** | The easiest solder to use. It contains lead, so wash your hands afterwards. |
| Wire strippers (20–30 AWG) | $10 | **Yes** | |
| Flush cutters | $7 | **Yes** | Trimming leads and zip ties |
| Multimeter with a continuity beeper | $15–25 | **Yes** | Checking 5 V and finding shorts |
| Small screwdriver set (Phillips #1, plus a 2.5 mm hex key if your M3 screws are hex) | $10 | **Yes** | |
| Hacksaw | $10–12 | **Yes** | Cuts the PVC pipe and, if needed, the steel bars |
| Hammer or 2–3 lb mallet | $10 | **Yes** | Driving the rebar stakes |
| Safety glasses | $5 | **Yes** | Soldering and hammering |
| Tape measure | $5 | **Yes** | |
| Flux pen (rosin, no-clean) | $7 | Nice | Makes the wire splices easier |
| "Helping hands" or a small PCB holder | $10 | Nice | Holds the board while you solder. Blu-Tack also works. |
| Lighter or a small heat gun | — | Nice | Shrinks heat-shrink tubing. The side of the iron also works. |

You also need a computer (Windows, Mac or Linux) and a **USB-C data cable** to
load the firmware, plus the 3D printer ([§4](#4-3d-printing)).

### Never soldered before? A 15-minute primer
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
   protoboard. That's what the 5-pack is for.
5. **Splicing two wires:**
   * Strip ¼ in (6 mm) from each wire.
   * **Slide the heat-shrink on first.**
   * Twist the strands together side by side, add a touch of flux, and heat the twist until solder soaks in.
   * Let it cool, slide the heat-shrink over, and shrink it.
6. **Bridges:** if solder joins two neighbouring pads, drag the clean, hot tip
   between them. Check every joint on the 5 V and GND rails with the
   multimeter's continuity beeper. No beep between 5 V and GND is what you want.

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
| `sensor_pod_body.stl` | 1 | **Roof down**, as exported | 1.5 h | 3.4 × 2.1 × 1.0 in (86 × 52 × 25 mm), hood included |
| `sensor_pod_base.stl` | 1 | Plate down, tube up, as exported | 1.5 h | 2.0 × 2.1 × 1.7 in (51 × 52 × 44 mm) |
| `bar_clamp.stl` | 2 | Standing, as exported | 1.2 h each | 1.9 × 1.4 × 1.4 in (48 × 36 × 35 mm) |
| `box_clamp.stl` | 2 | Standing, as exported | 45 min each | 1.6 × 3.7 × 0.6 in (40 × 95 × 16 mm) |
| `display_box.stl` | 1 | Floor down | 4 h | 6.9 × 3.7 × 1.9 in (175 × 95 × 48 mm), tabs included |
| `display_box_lid.stl` | 1 | Flat | 1.3 h | 6.9 × 2.6 × 0.1 in (175 × 67 × 3 mm) |
| `tripod_adapter.stl` | optional | Base down | 40 min | Only for hard surfaces (§8) |

That's about **12 h of printing and 230 g (½ lb) of filament**. The times are
slicer estimates, and they vary by printer.

**Settings:** PETG or ASA, 0.2 mm layers, 3–4 walls, 25% gyroid infill. **No
supports are needed for any part.**
* **Don't use PLA.** It softens at about 130 °F (55 °C), and a part left in summer
  sun or a hot car gets hotter than that.
* Print the sensor pod in **white or light grey** so the sensor stays cool.
* **Measure the TF-Luna first**, with calipers or a ruler. The pod is sized for
  the datasheet's 1.38 × 0.84 × 0.53 in (35 × 21.25 × 13.5 mm) plus a little
  clearance. If yours differs, change `luna_*` in `cad/common.scad` and run
  `cad/build.sh`.
* **Bought 1½ in (38 mm) wide steel bars?** Set `bar_w = 38.1` in
  `cad/common.scad` and rebuild `bar_clamp.stl`. Wider bars are fine, and they
  even make lining up with the magnets easier.

**Screws and nuts for the printed parts (M3):**

| Where | Screws | Nuts |
|---|---|---|
| Sensor pod base → body | 4 × M3 × 10 mm (they cut their own thread) | — |
| Sensor pod set screw | 1 × M3 × 12 mm | 1 |
| Bar clamps: pole set screw + bar lock screw | 2 × M3 × 12 mm + 2 × M3 × 10 mm | 2 |
| Box clamps: to the box tabs + pole set screw | 4 × M3 × 16 mm + 2 × M3 × 12 mm | 6 |
| Display box lid | 4 × M3 × 8–10 mm (they cut their own thread) | — |

### Why no plywood, and why not print a whole panel?
* **Plywood isn't needed.** The P10 modules come with **magnets** on the back,
  because real LED signs snap the modules onto a steel frame. Two plain steel
  bars do the same job. The magnets can sit anywhere along a bar, so nothing has
  to be measured or drilled.
* **Printing a full backing panel isn't practical.** The board is 25¼ × 6¼ in
  (640 × 160 mm), and most printer beds are about 9 × 9 in (220 × 220 mm). It
  would take 4–6 pieces glued together, and a big, thin plastic sheet bends and
  warps in hot sun. Steel bars are stiffer, cheaper, faster to set up, and need
  no tools.

---

## 5. Wiring

GPIO numbers are printed beside the pins on the ESP32 board (D23, D18 and so
on; "RX2" is GPIO16 and "TX2" is GPIO17). The full pin map is in
[`firmware/TimingGate/pins.h`](firmware/TimingGate/pins.h).

### 5.1 The whole system

```
 SENSOR POD                       15 ft USB extension (cut)            DISPLAY BOX
 TF-Luna ──splice── USB-A plug ═══════════════════════▶ USB-A socket ── protoboard
                                                                 │
 POWER BANK ── USB-A pigtail ──▶ Wago 5V / Wago GND ──┬── protoboard (ESP32, 74HCT245, beeper)
  (5 V ⎓ 3 A port)                                    ├── LED panel 1 power lead
                                                      └── LED panel 2 power lead
 protoboard 2×8 header ── ribbon ──▶ RIGHT panel IN ── short ribbon ──▶ LEFT panel IN
                                     (as seen from the front)
```

### 5.2 Scoreboard protoboard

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

 Beeper:   GPIO4 ──[1 kΩ]── NPN base;  NPN emitter ── GND;  NPN collector ── beeper BLACK (−)
                                                               beeper RED (+) ── 5V
 Buttons:  GPIO27 ── START/STOP ── GND        GPIO14 ── MODE ── GND   (switch COM + NO)
 Sensor:   USB-A socket pigtail:  RED ── 5V   BLACK ── GND   GREEN ── GPIO16 (RX2)   WHITE ── GPIO17 (TX2)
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
| 7 | 74HCT245 pin 18 | Header pin 12 | |
| 8 | 74HCT245 pin 17 | Header pin 8 | |
| 9 | 74HCT245 pin 16 | Header pin 10 | |
| 10 | 74HCT245 pin 15 | Header pin 1 | |
| 11 | 74HCT245 pin 14 | Header pin 2 | |
| 12 | 74HCT245 pin 13 | Header pin 4 | |
| 13 | 74HCT245 pins 1 + 20 | 5 V rail | |
| 14 | 74HCT245 pins 8, 9, 10, 19 | GND rail | |
| 15 | Header pins 3, 5, 7, 9, 11, 13, 15 | GND rail | Every odd pin except 1 |
| 16 | ESP32 VIN (5V) | 5 V rail | |
| 17 | ESP32 GND | GND rail | |
| 18 | ESP32 GPIO4 | 1 kΩ → NPN base | |
| 19 | NPN emitter | GND rail | |
| 20 | NPN collector | Beeper black wire | Through the box's bottom hole |
| 21 | Beeper red wire | 5 V rail | |
| 22 | ESP32 GPIO27 | START/STOP button | The button's other wire → GND |
| 23 | ESP32 GPIO14 | MODE button | The button's other wire → GND |
| 24 | Sensor socket red / black | 5 V rail / GND rail | |
| 25 | Sensor socket green / white | GPIO16 / GPIO17 | |
| 26 | 5 V rail / GND rail | Wago 5 V / Wago GND | 22 AWG or thicker |

**Notes:**
* **Pin 1 markings:**
  * **74HCT245:** pin 1 is next to the notch or dot. Pins 1–10 run down one side and 11–20 come back up the other.
  * **Box header:** pin 1 is marked with a small triangle, and the odd pins are all in one row.
* **Transistor legs:** for the TO-92 transistors listed, hold the flat face toward you with the legs down. The legs are **E, B, C** (emitter, base, collector). Check your part's datasheet.
* **Female headers:** plug the ESP32 into the two 15-pin female headers *before* soldering them, so their spacing comes out right automatically.
* **Layout:** put the box header at the end of the board that will face the box's **top** notch.

### 5.3 Sensor cable (made from the USB extension)
1. Cut the 15 ft extension cable **12 in (30 cm) from the socket end**.
   * The short piece, with the **socket**, goes into the display box.
   * The long piece, with the **plug**, goes to the sensor pod.
2. Strip the outer jacket back 1½ in (40 mm) on both cut ends. Inside are red,
   black, green and white wires, plus foil and a bare shield wire. Cut the shield
   and foil off.
3. **Join colour to colour at both ends.** Because both pieces come from one cable, a colour always meets the same colour through the plug, even on a cable whose colours aren't standard.

   | Cable wire | Display box end (§5.2) | Sensor end: TF-Luna 6-pin cable |
   |---|---|---|
   | Red | 5V | pin 1, +5V |
   | Black | GND | pin 4, GND |
   | Green | GPIO16 (RX2) | pin 3, TXD |
   | White | GPIO17 (TX2) | pin 2, RXD |
   | — | — | pins 5 and 6: cut them short and insulate each one **separately**. Pin 5 must never touch GND, because grounding it switches the sensor to I²C. |

4. **Check pin 1 on your TF-Luna cable** against its datasheet. Wire colours
   on these leads aren't standardised between sellers.
5. Label the socket **"SENSOR ONLY"**. Never plug a phone or USB device into it,
   and never plug the sensor into a USB charger.

### 5.4 Power
* Put the USB-A pigtail's red wire in the **5 V** Wago and its black wire in the **GND** Wago.
* Do the same with the two panels' power leads (red to 5 V, black to GND), and with the board's 5 V and GND wires.
* Use the power bank's **5 V ⎓ 3 A** USB-A port.
* The firmware caps the panels at `POWER_BUDGET_MA` (2.2 A by default) by dimming slightly when many LEDs are lit. A normal time like `12.34` draws about 1.4 A at full brightness.

### 5.5 Optional: key-fob remote
Wire a 433 MHz 1-channel relay receiver ([§14](#14-upgrades)):
* **VCC** → 5 V Wago, **GND** → GND Wago.
* Relay **COM** → GND, relay **NO** → **GPIO25**.

The remote then acts exactly like the START/STOP button.

---

## 6. Building the sensor pod

1. **Splice** the TF-Luna's cable to the long USB-extension piece as in §5.3.
   * Thread the cable through the pod's back-wall hole **before** soldering.
   * Slide the heat-shrink on before you solder each wire.
2. **Strain relief:** tighten a zip tie around the USB cable just inside the hole,
   so a yank on the cable pulls on the zip tie, not the splices.
3. **Sensor:**
   * Hold the body upside down (roof on the table, open side up).
   * Drop the TF-Luna into the pocket between the corner posts, **lenses against the window**, with its cable going back through the gap in the rib.
   * Put a strip of foam tape on the sensor's top (the side facing you) so it can't rattle.
   * Tuck the splices into the space behind the rib.
4. **Base:** put the base plate on, flat face against the body, so the socket
   tube points away. Fix it with 4 × M3 × 10 mm screws into the corner posts.
5. Drop an M3 nut into the slot on the socket tube and add the M3 × 12 mm set
   screw.

## 7. Building the scoreboard

The right half of the picture at the top of this guide shows the back of the
finished display post.

### 7.1 Look at your panels
* Lay the two P10 panels face-down side by side, with the arrows on their backs pointing the same way (up).
* Find the magnets: usually 2–3 per row, in two rows. Measure each row's height above the panel's **bottom edge**, for example 1½ in and 5 in (35 and 125 mm). The two bars have to sit at these heights.
* Note where each panel's **INPUT** connector and power socket are.

### 7.2 Electronics box
1. **Build the protoboard** (§5.2):
   * Plug the ESP32 into its headers.
   * Fit the 74HCT245 in its socket.
   * Mount the board on the four standoffs at the end of the box **away from** the button holes. That end is the box's top.
2. **Buttons:** clip the two arcade buttons into the lid.
   * The **upper** button (one groove ring) is **START/STOP**.
   * The **lower** button (two rings) is **MODE**.
   * Push the pre-crimped wires onto each switch's COM and NO tabs.
3. **Cables in the bottom wall:** pass these through the three holes, and tie a loose knot (or a zip tie) inside each for strain relief:
   * the power pigtail;
   * the sensor socket pigtail;
   * the beeper's leads.
4. **Clamps:** bolt the two **box clamps** to the box's four corner tabs with 4 × M3 × 16 mm screws, with the nuts on the clamp side.
   * The clamps' plates sit flat against the box floor.
   * The collars line up with each other, so the pole can pass through both.

### 7.3 Hang it on the pole
Use the 52 in (1.32 m) display pole from [§8](#8-setting-up-the-posts). It's easiest to assemble on a table, then stand it up.
1. Slide the **box** (by its two clamp collars) onto the pole, lid facing back.
2. Slide the **two bar clamps** on above it, with their slots facing forward (away from the box).
   * Space them to match the magnet rows you measured.
   * Put the upper clamp's top no higher than about 1 in (25 mm) below the pole's top.
3. Push a **steel bar** sideways through each bar clamp's slot and centre it.
   Lock it with an M3 × 10 mm screw down through the top of the clamp.
4. Put a nut in each collar's slot, add the M3 × 12 mm set screws, and tighten.
   * The box's top should sit just under the panels' bottom edge.
   * The display's bottom edge should end up about 46 in (1.17 m) above the ground.

### 7.4 Panels
1. **Stick the panels on.**
   * Each panel's magnets snap onto the bars.
   * Butt the two panels tightly together, centred on the pole.
   * Their arrows point up, and their bottom edges line up.
   * If a row of magnets misses a bar, loosen that bar clamp and slide it up or down.
2. **Ribbon:** connect the box header to the **right-hand panel's INPUT** (as seen from the front).
   * The ribbon passes up through the notch in the box's top wall.
   * Then run the short ribbon from that panel's OUTPUT to the left panel's INPUT.
   * The start-up test tells you if this is backwards (§10).
3. **Power:** run both panels' power leads down through the same notch to the Wago connectors.
4. **Close the lid:** 4 × M3 screws. The cables lie in the notch.
5. **Safety (recommended for events):** loop a zip tie around each bar and a
   rib or handle on the panel's back, so a bump can't knock a panel off.

### 7.5 Beeper, power bank and visor
* **Beeper:** zip-tie the SFM-27 to the pole just under the box, **facing the start line**.
* **Power bank:** strap it to the pole lower down with Velcro, and plug in the pigtail.
* **Visor (optional):** lay the 26 × 5 in (660 × 130 mm) black plastic strip on top of the panels so it sticks out 3 in (75 mm) in front. Poke two pairs of holes near its back edge and zip-tie it down around the top steel bar. The shade over the LEDs is what makes the digits pop in midday sun.

---

## 8. Setting up the posts

**Cut the 10 ft PVC pipe** with the hacksaw:
* **display pole: 52 in (1.32 m)**;
* **sensor pole: 40–47 in (1.02–1.19 m)**.

The sensor ends up about ½ in (12 mm) above the pole top.
* At 40 in (1 m) it's hip height for adults and chest height for kids.
* For adults, chest height (about 48 in / 1.2 m) is better: the torso breaks the beam instead of a swinging hand.

**On grass:**
1. **Sensor post:** hammer a rebar stake 12 in (30 cm) into the ground, 8–16 in (0.2–0.4 m) outside the lane edge, exactly on the finish line.
   * Slide the PVC pole over the stake and the sensor pod onto the pole.
   * Aim the hood straight across the lane, level, and tighten the set screw.
2. **Display post:** put it 3–6 ft (1–2 m) further from the lane and a little past the finish line, with the display **facing the start line**.
   * Drive its stake 12–15 in (30–38 cm) deep.
   * A 36 in (0.9 m) stake, if you can find one, makes the display post noticeably steadier. In wind, add a guy line from the top clamp to a tent peg.
3. **Cable:** run the sensor cable down the sensor pole, along the ground (tape it or pin it with a tent peg where people walk), and up into the display box's socket.
4. **Cones:**
   * Place a cone 16 in (0.4 m) out from the sensor post. Runners pass **beyond** it, so nobody runs inside the sensor's 8 in (20 cm) blind zone.
   * Mark the far edge of the lane too. Keep the lane within **6½ ft (2 m)** of the sensor.
   * Make sure nothing (fence, bench, people waiting) is inside the sensor's range on the far side. The default range is 98 in (2.5 m), and you can teach a shorter one (§10).

**On hard surfaces:** stand each pole in a patio-umbrella base or a bucket of
sand. Or print `tripod_adapter.stl`:
* press a ¼"-20 nut into it and screw it onto a camera tripod or light stand;
* the sensor pod slides straight on;
* for the display pole, join it to the adapter with a ¾" PVC slip coupling, and use a sturdy stand with a sandbag.

**Sun:**
* Don't point the sensor straight at a low sun (early morning or evening). Turn the lane, or put the sensor post on the other side.
* Face the scoreboard away from the sun if you can.

---

## 9. Flashing the firmware

The firmware is in [`firmware/TimingGate/`](firmware/TimingGate). It's one
sketch, it needs **no extra libraries**, and its defaults are already set for this
one-gate kit (`BUILD_DISPLAY_UNIT 1`, `ONE_GATE_KIT 1`).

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
| `BEEP_DISTANCE_FT` | Corrects for sound delay if athletes start on the beep (§12). |
| `DISPLAY_INCHES` | Inches (1) or cm (0) on the setup screen. |
| `MIN_RUN_MS`, `REARM_DELAY_MS`, `MIN_LAP_MS` | Timing filters. |
| `POWER_BUDGET_MA` | Panel current cap, to suit your power bank. |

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
   | `-` | No data from the sensor. Check the cable (§13). |

3. **Beam test.** Walk through the beam. The `F` blinks and the board **chirps**.
4. **Setup screen.** Hold **both buttons for 3 s**. It shows:

   | Line | Example | Meaning |
   |---|---|---|
   | Top | `F* 72 OK` | The wired sensor (`*`), its live distance in **inches**, and its state: OK, BK = blocked, -- = no data, ER = error. |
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
   3. The board measures for 1 s and then shows **`RANGE` / `78 IN`**: their distance plus 6 in (15 cm). The setting is saved.
   4. If it saw nothing, it shows `DEFAULT` and keeps 98 in (2.5 m).

---

## 11. Using it

### Modes (short-press MODE when the clock isn't running)

| Mode | Starts when… | Stops when… | Good for |
|---|---|---|---|
| **COUNT** (`CNT`) | Someone presses START/STOP (or the remote). The board counts **3 – 2 – 1** with a beep each second, holds **SET** for a random ½–1½ s, then shows **GO** with a long beep. The clock starts exactly at GO. | The runner breaks the beam | Races and drills with a helper |
| **SOLO** | You press START/STOP, then walk to the start. The board counts down from 20 (or your setting) in big digits, chirping every 5 s, then 3 – 2 – 1 – SET – GO. | The runner breaks the beam | Training alone. Walking pace is about 1½ yd (1.3 m) per second, so use 20 s for 20 yd, 30 s for 40 yd, and 45–60 s for longer. Walking back through the finish beam during the countdown is ignored. |
| **LAP** | The **first** beam break | The **next** beam break, at least 3 s later | Out-and-back shuttles, loops, and obstacle courses that start and end at the same spot. Start from a step or two behind the line (a flying start): no reaction time is included. |

### Buttons

| Button | Short press | Hold 1.5 s |
|---|---|---|
| **START/STOP** | Begin the countdown (COUNT/SOLO), or a manual start (LAP). While running: manual stop. During a countdown: cancel. | Reset / cancel the run |
| **MODE** | Next mode | Next brightness (100 → 60 → 35 → 15%) |
| **Both** | — | Hold 3 s: setup screen |

### What you'll see and hear
* **Running:** live tenths (`12.3`, `1:05.3`).
* **Finish:** two beeps, and the final time blinks for 2 s. Under 100 s it
  shows hundredths (`12.34`); longer runs show `M:SS.t`.
* **New best** this session: a five-beep fanfare. Changing mode starts a new session.
* **Re-arming:** after a finish, the result stays on screen until the next start.
* Every result is also printed to the ESP32's USB serial port (115200 baud),
  so a laptop can log a session.

---

## 12. Accuracy, range and battery life

**Timing error budget** (COUNT/SOLO, typical):

| Source | Error | Notes |
|---|---|---|
| Start | 0 ms | The clock itself makes GO. The board shows GO and beeps within a few ms. |
| LiDAR sampling (250 Hz) | 0–4 ms | |
| Detection filter | 0 ms | Needs 2 blocked readings in a row, but the crossing is back-dated to the first. |
| Serial delay | corrected | Each reading is time-stamped by when it arrived. |
| Clock drift over a run | < 0.1 ms | Crystal oscillator. |
| **Total** | **≈ ±5 ms** | 20× better than the 0.1 s target. |

What matters more in real life is how the athlete starts and finishes:
* **Reaction time** (0.15–0.3 s) is part of every COUNT/SOLO time, as at a
  track meet. LAP mode with a flying start leaves it out.
* **Sound delay.** The beep travels about 1 ft per millisecond (1,125 ft/s, 343 m/s):
  * **0.03 s** at 10 yd;
  * **0.11 s** at 40 yd;
  * **0.27 s** at 100 yd.

  Starting on the board's **GO** avoids it, because light is instant. If your athletes start on the beep from a fixed distance, set `BEEP_DISTANCE_FT`. The clock then starts when the sound reaches them.
* **Which body part breaks the beam first.** A hand or knee can arrive about 1 ft (30 cm) before the torso. Every single-beam system, including commercial ones, has this.
  * Mount the sensor at chest height and keep the setup the same between runs.
  * The beam is only about 3 in (7 cm) wide at 6½ ft (2 m).
  * To check accuracy yourself, film a run in slow motion (240 fps) and compare.

**Range:** 8 in to 8 ft (0.2–2.5 m) for dark clothing in full sun, and farther
for light clothing or shade. Keep runners within 6½ ft (2 m).

**Battery life (estimates):** the board, ESP32 and sensor draw about 1.5–2.3 A at
full brightness.
* A 10,000 mAh bank lasts about 3–4 h.
* A 20,000 mAh bank lasts about 6–8 h.
* Lower brightness (MODE hold) lasts much longer.

**Weather:**
* The outdoor P10 fronts are IP65-rated, but the TF-Luna and the printed boxes are only splash-resistant. In rain, bag the sensor pod with the window uncovered and the hood facing downwind.
* The sensor works from 14 to 140 °F (−10 to 60 °C).

---

## 13. Troubleshooting

| Symptom | Fix |
|---|---|
| Ready screen shows `-` instead of `F` | No data from the sensor. Check the splice colours, that TF-Luna TXD goes to green and on to GPIO16, and that pin 5 isn't touching GND. Check for 5 V on the socket's red and black wires. |
| Beam "blocked" with nobody there | Something is inside the range: grass, a fence, a person. Teach the lane (§10.5), or aim the pod slightly upward. |
| Fast runners in dark clothes sometimes missed | Narrow the lane (runners within 6½ ft / 2 m), raise the sensor to chest height, and check the hood isn't clipping the beam. |
| Garbled or flickering panels | Try `PANEL_SPI_HZ 2000000`, keep the ribbon short, and check the 74HCT245 has 5 V on pins 1 and 20. |
| Panels dim, or the power bank cuts out | The bank's port can't supply enough. Use a 5 V ⎓ 3 A port, or lower `POWER_BUDGET_MA`. |
| Beeper silent | Check the transistor's E-B-C order and the beeper's polarity (red to 5 V). |
| A panel slid or fell | The bar isn't level with its magnet row. Re-measure (§7.1) and move the bar clamp. Add the safety zip ties. |
| Countdown doesn't start | Check you're in COUNT or SOLO mode. A short press of START/STOP during a countdown cancels it. |
| ESP32 won't upload | Hold BOOT while the upload starts. Use a data cable, not a charge-only one, and unplug the power bank. |

You can run the logic tests on any PC with `firmware/test_host/run_tests.sh`.
It runs the unit tests and compile-checks the firmware for every unit and kit
type and both ESP32 core versions.

---

## 14. Upgrades

* **Key-fob remote (≈ $12, recommended for solo training).** It lets you start the countdown from the start line.
  * Get a **433 MHz 1-channel relay receiver with a key fob**, rated **DC 5 V** (many are 5–30 V), with a **momentary** mode.
  * Wire it as in §5.5, pair the fob, and set momentary mode as its instructions say.
  * Mount it in a small bag or box on the pole.
  * Check the listing for momentary mode: some kits latch only. Expect about 100 ft (30 m) of range with a stock fob, so test it at your distance.
* **Wireless start gate.** Add a gate at the start line to get "first movement" times with no reaction time, plus false-start detection.
  * Build one **gate head**:
    * an ESP32 and a second TF-Luna;
    * the prints `gate_head_body`, `gate_head_lid` and `pole_socket` (wiring in [`docs/gate_head.md`](docs/gate_head.md));
    * flashed with `BUILD_DISPLAY_UNIT 0`.
  * Reflash the scoreboard with `ONE_GATE_KIT 0`.
  * MODE then also offers **GATE** (start gate → finish) and **PAD** (lift-off from a touch pad, made with `button_puck`).
  * The gates talk over ESP-NOW radio (100–200 m line-of-sight), with no Wi-Fi router.
* **Weatherproof, longer-range sensor:** the Benewake TFmini Plus (IP65, up to 40 ft / 12 m, 70 klux) uses the same serial protocol. It costs about $50.
* **More panels:** set `PANELS_WIDE 3` for a 96-pixel-wide board, with room for a lane or athlete number. Use 36 in steel bars.

---

## 15. Repository layout

```
README.md                  this guide
docs/gate_head.md          wireless start-gate head (upgrade)
docs/img/                  pictures used in this guide
firmware/
  TimingGate/              Arduino sketch (scoreboard and gate heads)
    config.h               ← all settings
    pins.h                 pin map
    app_display.cpp        scoreboard program
    app_gate.cpp           wireless gate-head program (upgrade)
    race.*                 timing state machine (modes, countdown)
    tfluna.*               TF-Luna parser + beam detector
    p10_display.*, p10_scan.h   HUB12 P10 panel driver
    gfx.*                  7-segment digits + 5x7 font
    radio.*                ESP-NOW link (upgrade)
  platformio.ini           PlatformIO alternative
  test_host/               PC unit tests + compile check
cad/
  sensor_pod.scad          finish-sensor housing (body + base with pole socket)
  display_frame.scad       bar clamps + box clamps for the scoreboard
  display_box.scad         electronics box + button lid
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
* **TFmini Plus** datasheet: [SparkFun](https://cdn.sparkfun.com/assets/d/3/5/0/7/SJ-GU-TFmini_Plus-01-A04-Datasheet_EN_updated_4.4.19.pdf)
* **Outdoor single-red P10 modules** (≈2000 cd/m², IP65):
  * [toolboom](https://toolboom.com/en/Outdoor-LED-Module-P10-Red-320-160-mm-32-16-dots-IP65-2000-nt.php)
  * [Color Vision](https://colorvision-led.en.made-in-china.com/product/RXTEmcbUuDpi/China-Wholesale-P10-Outdoor-Single-Red-Color-LED-Display-Module-320X160mm.html)
* **P10 mounting.** Magnet and screw positions aren't standardised between brands, which is why the bar clamps slide:
  * [Hikvision LED module flyer](https://www.hikvision.com/content/dam/hikvision/en/brochures-download/display-product-documents/led-displays/module/Flyer_Regular-LED-Module.pdf)
* **P10 panel current** (about 2.3–2.9 A per panel with every LED on): [auschristmaslighting.com](https://auschristmaslighting.com/threads/p10-panels-and-power-draw.7749/post-82467)
* **SFM-27 beeper** (3–24 V, about 95 dB; up to about 30 mA at 5 V, hence the transistor driver):
  * [Makers Electronics](https://makerselectronics.com/product/sfm-27-piezo-buzzer-alarm-3-24vdc-95db-30x15mm/)
  * [Kunkune](https://kunkune.co.uk/shop/uncategorized/sfm-27-buzzer-alarm-90db-electronic-dc-3-24v/)
* **1" × ⅛" × 3 ft steel flat bar** at hardware stores: [RONA (Precision)](https://rona.ca/en/product/precision-flat-bar-carbon-steel-multi-purpose-3-ft-l-x-1-in-w-x-1-8-in-t-142-042-63865396)
* **433 MHz 5–30 V relay receiver with momentary mode:** [Tinkersphere](https://tinkersphere.com/power/4376-dc-5v-30v-433mhz-1-channel-rf-wireless-remote-control-relay-switch-module-receiver-transmitter-kit.html)
* **Soldering irons:**
  * [Tom's Hardware](https://www.tomshardware.com/best-picks/best-soldering-irons)
  * [botmonster](https://botmonster.com/hardware/choose-soldering-station-electronics-projects/)
  * [microcontrollerslab](https://microcontrollerslab.com/best-soldering-irons-stations-diy-electronics-buying-guide/)
* **TF-Luna price reference:**
  * [camelcamelcamel](https://camelcamelcamel.com/product/B088BBJ9SQ)
  * [Waveshare](https://www.waveshare.com/tf-luna-lidar-range-sensor.htm)
