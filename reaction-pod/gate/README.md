# Finish gate: a one-post timer with a big LED board

A finish timer for sprints, shuttles and obstacle courses. The board counts the runner down, **3 – 2 – 1 – SET – GO**, and the clock starts at GO. A LiDAR "beam" across the finish line stops it, and the time shows in 6 in (160 mm) digits.

![The finish gate](images/gate_overview.png) ![The board showing a time](images/gate_board.png)

**This is version 2, made simpler.** Compared with the first design:
- **One board:** the spare XIAO ESP32-C3 from the sticks' 3-pack runs everything. It replaces the ESP32 dev board.
- **No circuit board to build:** the protoboard, 74HCT245 chip, socket, header pins and the 16-pin shrouded header are all gone.
- **Display:** two plug-and-play WS2812B 16 × 16 panels replace the P10 panels, the steel bars and the bar clamps.
- **One button**, not two.
- **About 15 solder joints**, all on the XIAO.

**The trade-off:** the P10 panels were made for shop signs in the sun. These panels are bright in shade, cloud and evening, but **in direct midday sun the digits are harder to read** from far away. The black louver grid in front of the panels shades each LED and helps a lot. If you mostly run in full sun, face the board away from the sun (see [Setting up](#8-setting-up-the-post)).

## Contents

1. [How it works](#1-how-it-works)
2. [Parts](#2-parts)
3. [Check the parts when they arrive](#3-check-the-parts-when-they-arrive)
4. [Printing](#4-printing)
5. [Wiring](#5-wiring)
6. [Flashing the firmware](#6-flashing-the-firmware)
7. [Assembly](#7-assembly)
8. [Setting up the post](#8-setting-up-the-post)
9. [Using it](#9-using-it)
10. [Troubleshooting](#10-troubleshooting)
11. [Reference](#11-reference)

---

## 1. How it works

```
 TOP VIEW                                   runners run this way  ──▶
                ┌─────────────────────────────────────────┐
   START  ●     │  lane, up to 6 ft (1.9 m) wide      beam ▲
   LINE         │                                         ┃
                └─────────────────────────────────────────╂─
                                                          ┃  2 ft (0.6 m)
                                       THE POST  →   ▐█◉  board faces the start line;
                                                          the sensor box looks across the lane
```

**The post** stands at the finish line, 2 ft (0.6 m) outside the lane. On it:
- **The board** at the top, 4 ft (1.25 m) up, facing the start line. It's two 16 × 16 LED panels side by side, 32 × 16 LEDs in all, behind a black louver grid.
- **The box**, 3 ft (0.9 m) up. Inside is a **Benewake TF-Luna** LiDAR looking straight across the lane through a window, and the XIAO that runs everything. The **button** is on top.
- **The power bank**, strapped to the pole under the box.

**The beam.** The TF-Luna measures distance 250 times a second.
- Anything nearer than the lane's far edge "breaks the beam". There's no reflector or second post to line up, and the laser is eye-safe (Class 1).
- **It learns what's normally there.** Every 2½ seconds, while the clock isn't running, it notes anything that stays in view, like a fence or a wall. It then sets its limit to 80 % of that distance, so the fence never counts as a runner. A runner passing by is in view for well under that, so passers-by aren't learned.
- In full sun it sees **dark clothes out to 8 ft (2.5 m)**. That's Benewake's figure for 10 % reflectivity at 90,000 lux. With the post 2 ft from the lane, the lane can be up to 6 ft wide.

**Timing.**
- **The clock starts** the moment GO lights up, so the start is exact.
- **The finish is back-dated** to the first sensor reading that saw the runner, not the moment the XIAO got round to reading it. In the tests, 40 simulated runs all came out **0 to 8 ms** from the true time.
- **Reaction time is included** in RACE and SOLO, like a track meet's gun start, about 0.15–0.3 s. Everyone starts the same way, so it's fair. LAP mode has no reaction time.
- **No false-start detection:** the board can't see the start line. Instead, SET is held for a random ½ to 1½ seconds, so nobody can time their start to the GO.
- **Times show to hundredths.** The clock shows tenths while it runs.

**What the board shows.** This is drawn by the firmware's own code (see [Reference](#11-reference)):

![What the board shows](images/board_states.png)

---

## 2. Parts

The full list, with Amazon links, is in the [shopping list](../stick/SHOPPING.md#5-timing-gate). In short:

**Electronics**
- 2 × **BTF-LIGHTING WS2812B 16 × 16 panels** (the 2-pack)
- **Benewake TF-Luna** with its cable
- The spare **XIAO ESP32-C3** from the sticks' 3-pack
- **1 × 30 mm arcade button**, Sanwa OBSF-30 or similar. Not the 24 mm size: it won't fit the lid.
- **BTF-LIGHTING 3-pin JST SM extension cable**, which plugs into the first panel
- **USB-A plug (male) to bare-wire cable, 22 AWG** (yours is 1 ft, which is enough)
- 2 × **Wago 221-415** lever connectors
- A **330 Ω resistor** from the sticks' resistor kit
- **22 AWG silicone wire** from the sticks' wire

**Hardware**
- **¾ in Schedule 40 PVC:** 1.31 m (51½ in) of it
- **½ in × 24 in rebar stake**
- **M3 Phillips pan-head screws:**
  - 6 × M3 × 35, with 6 nuts, for the pole clamps
  - 12 × M3 × 10: 8 hold the grids, 4 hold the lid

**Power**
- A **power bank with a USB-A port rated 5 V ⎓ 3 A** (see [Power](#power)).

**Printing**
- About 174 g of black PETG for the 2 grids and the grid test, and about 285 g of natural PETG for the 2 backs, the box and the lid.
  - Only the grids need to be black: their louvers shade the LEDs. The rest can be any PETG: natural, white or black.

---

## 3. Check the parts when they arrive

Each check takes a minute.

- **Panels:** measure across 16 LEDs in a row, from the centre of the first to the centre of the last. It should be **150 mm** (10 mm apart).
  - Then print `grid_test.stl` (about 30 minutes) and lay it over a corner of the panel. Each LED should sit in its own cell.
- **Panel leads:** each panel has an **IN** end and an **OUT** end. Look for the arrows on the back, or the "DIN"/"DOUT" labels.
  - Each panel goes in with both ends on its **bottom** edge ([Assembly](#7-assembly), steps 3–5).
- **TF-Luna cable:** one end is a small 6-pin plug that fits the sensor. The other end has 6 separate wires.
  - Note which wire is **pin 1** (5 V). It's the end of the plug nearest the "1" on the sensor's label.
  - The pins are 1: +5 V, 2: RXD, 3: TXD, 4: GND, 5: config (leave it unconnected), 6: unused.
- **Button:** check it snaps into a 30 mm hole. Its 2 tabs are the switch.

---

## 4. Printing

All the files are in [`stl/print/`](stl/print), in print orientation. **None need supports.** Use the stick's printer setup (Orca-Flashforge, glue stick on the plate, PETG at 240 / 70 °C, 0.2 mm layers).

- **`grid_test.stl`** first, in black, as a check (see above).
- **`grid.stl` × 2, black PETG,** face down.
  - **3 walls.** The louvers are 1.2 mm thick, so they print as solid walls.
  - 15 % infill (only the bezel has any).
  - Print them one at a time, or both if they fit side by side. About 83 g and 3 h each.
- **`back.stl` × 2, natural PETG** (or any colour), plate down with the two ears up.
  - 3 walls, 25 % infill.
  - The pole hole in each ear has a pointed top so it prints without supports. That's on purpose.
  - About 85 g and 3 h each.
- **`box.stl`, natural PETG** (or any colour), standing on its floor.
  - 3 walls, 20 % infill.
  - A light colour stays cooler in the sun: natural or white. Black works too.
  - About 106 g and 3½ h.
- **`lid.stl`, natural PETG** (or any colour), top face down. 3 walls, 20 % infill. About 9 g and 20 minutes.

**All of it: about 16 h of printing.** The grid test takes about 20 minutes and 8 g. The times are the slicer's estimates on the Adventurer 5M; Orca shows its own when you slice.

**The right-hand grid and back are the same files as the left.** You turn them upside down when you put the board together.

---

## 5. Wiring

```
 POWER BANK ── USB-A to bare wire ──┐
                                     │
        ┌──────── Wago "5 V" ────────┴───── Wago "GND" ────────┐
        │  USB red                      USB black              │
        │  XIAO 5V                      XIAO GND               │
        │  TF-Luna pin 1 (+5 V)         TF-Luna pin 4 (GND)    │
        │  panel cable red              panel cable white      │
        └──────────────────────────────────────────────────────┘

 XIAO D10 ── 330 Ω ── panel cable green (data) ──▶ panel 1 IN
 XIAO D2  ── TF-Luna pin 3 (TXD)                   panel 1 OUT ──plug──▶ panel 2 IN
 XIAO D3  ── TF-Luna pin 2 (RXD)
 XIAO D1  ── button ── XIAO GND
```

- **Solder 6 wires to the XIAO**, each about 10 cm of 22 AWG silicone wire. Do this before it goes in the box.
  - **5V and GND** go to the Wagos.
  - **GND** carries **two** wires: one to the Wago and one to the button.
  - **D1** goes to the other button tab.
  - **D2 and D3** go to the TF-Luna.
  - **D10** goes to the 330 Ω resistor. Put the resistor at the XIAO end and cover it with heat-shrink.
- **TF-Luna:** cut the plugs off pins 1–4 of its cable. Solder pins 2 and 3 to the XIAO, and put pins 1 and 4 in the Wagos.
  - Tape over pins 5 and 6 separately. Pin 5 must stay unconnected, which keeps the sensor in serial mode.
  - **Cross them over:** TF-Luna **TXD (pin 3) goes to D2**, and **RXD (pin 2) goes to D3**.
- **Button:** solder a wire to each tab, or use 2.8 mm (0.110 in) push-on connectors if you have them. Either tab can be either wire.
- **Panel cable:** cut the plug off the far end of the JST extension cable, about 50 cm from the panel. Then:
  - red goes to the 5 V Wago
  - white goes to the GND Wago
  - green goes to the resistor
  - If your cable's colours differ, the middle wire is data.
- **The panels' extra power leads** (a loose red and white pair at each end) aren't needed. Cover each bare end with heat-shrink, or tape them, so they can't touch.
- **Before the first power-up:** set the multimeter to continuity and check there's **no beep between the two Wagos**.

### Power

- The firmware caps the panels at **2.5 A** (`LED_MAX_MA`). With the XIAO and the TF-Luna, the total stays under 2.7 A.
  - A finish time in green uses about 75 % of full brightness at that cap.
  - "GO" uses about 65 %.
- **The bank's USB-A port must say 5 V ⎓ 3 A.**
  - A 2.4 A port works if you lower the cap: set `LED_MAX_MA` to 2000, or use 60 % brightness (hold the button 3 s).
- **Battery life with a 20,000 mAh bank:** about 6–8 hours of normal use. That's 4–5 hours with a time on the board non-stop at 100 %, or about 12 hours on the ready screen.
  - The panels draw about 0.4 A even when dark, so most banks never switch themselves off.
- **The 1 ft USB cable is enough:** strap the bank to the pole right under the box.

---

## 6. Flashing the firmware

The firmware is in [`firmware/FinishGate/`](firmware/FinishGate). Use the same Arduino IDE set-up as the sticks: "esp32 by Espressif Systems" **3.x** and **Adafruit NeoPixel**.

1. Open `firmware/FinishGate/FinishGate.ino`.
2. Choose **Tools → Board → esp32 → XIAO_ESP32C3**, then the port.
3. Click **Upload**.
   - If it won't connect, hold the XIAO's **B** button while plugging it in, then upload again.
4. **Never have the USB-C cable and the power bank connected at the same time.** Unplug the bank's cable from its Wago, or just unplug the bank, before you connect a computer.

**Settings you might change** are in [`config.h`](firmware/FinishGate/config.h):
- `LANE_MAX_CM`: how far the beam reaches. It's 250 cm by default.
- `SOLO_SHORT_S` and `SOLO_LONG_S`: the SOLO walk-back times, 15 s and 30 s.
- `SET_HOLD_MIN_MS` and `SET_HOLD_MAX_MS`: the random SET hold. Set both to 0 for a steady 3-2-1-GO.
- `LED_MAX_MA`: the current cap.
- `MIN_RUN_MS`: crossings sooner than this after GO are ignored. It's 1 s by default.

The timing logic has its own tests, which run on a computer. See [`firmware/test/README.md`](firmware/test/README.md).

---

## 7. Assembly

![The clamp behind the board](images/gate_back.png) ![The box from the lane side](images/gate_box.png)

1. **Cut the pole.** Cut 1.31 m (51½ in) of the ¾ in PVC, with square ends.
2. **The box.**
   - Stick the Wagos to the floor with foam tape, levers up, behind the sensor slot.
   - Stick the XIAO to the left wall (seen from the window), USB-C facing up.
   - Slide the TF-Luna down into its slot, lenses against the window.
   - Feed the bank's USB cable up through the floor hole, and the panel cable in through the hole high in the right wall.
   - Wire it all up (see [Wiring](#5-wiring)).
   - Snap the button into the lid, connect its wires, and screw the lid on with 4 × M3 × 10.
3. **Mark the tops of the grids.** Each grid has one thin edge: that's the seam, where the two halves meet.
   - Hold one grid with its face towards you and the thin edge on the **right**. This is the **left** half. Put a strip of tape on its top edge and write "TOP" on it.
   - Hold the other with the thin edge on the **left**. This is the **right** half. Mark its top edge the same way.
4. **Put the panels in.** Do this for each half:
   1. Lay the grid face down on a towel.
   2. Lay the panel in it, **LEDs down**, with **both of its leads at the bottom edge** (the edge opposite the tape). Each LED drops into a cell.
   3. Feed the leads through the back plate's corner slots, and lay the **back** on top.
   4. Fit 4 × M3 × 10 screws through the back plate into the grid. They cut their own thread. Make them snug, not tight.
   - Both panels now face the same way, with their leads at the bottom, which is what the firmware expects.
5. **Join the panels.** Seen from the front:
   - One panel has its **IN** lead at its **outer** corner. That's panel 1. Its OUT lead is at the seam.
   - The other panel's IN lead is at the seam. Plug panel 1 OUT into it.
   - Plug the panel cable into panel 1 IN.
6. **On the pole.**
   1. Slide the box onto the pole from the top. Its clamp is a closed ring.
   2. Put the two board halves round the top of the pole, ears together. The pole's top is level with the top ears.
   3. Fit 4 × M3 × 35 screws through the ears, heads in the round pockets and nuts in the hex pockets. Tighten them evenly until the gap at the seam closes and the board can't turn.
   4. Set the box 0.9 m (3 ft) up, to the bottom of the box, and tighten its 2 × M3 × 35.
   5. Run the panel cable along the pole with a couple of zip ties.
7. **Power bank:** strap it to the pole under the box with a Velcro strap, and plug in the USB cable.

---

## 8. Setting up the post

1. **Drive the rebar stake** 12 in (30 cm) into the ground, 2 ft (0.6 m) outside the lane, on the finish line.
2. **Slide the pole over it.**
3. **Turn the board** to face the start line.
4. **Turn the box** so the window looks straight across the lane, at right angles to the running direction. Loosen its 2 screws, turn it, and tighten them again.
   - The box can face either way, so the post can go on either side of the lane.
5. **Mark the lane with cones:**
   - the near edge, 2 ft (0.6 m) from the post
   - the far edge, no more than 8 ft (2.5 m) from the post
6. **Sun:** where you can, have the board's back to the sun, so the sun doesn't shine straight onto the panels. Don't point the sensor window straight into a low sun.
7. **Plug in the power bank.** The board shows **GATE** for a moment, then the ready screen.
   - If GATE looks scrambled, mirrored or split, set the layout (see [Troubleshooting](#10-troubleshooting)).
8. **Check the beam:** walk across the lane. The dot in the top-right corner turns **red** while you're in the beam, and **green** when it's clear.

---

## 9. Using it

### The button

- **Short press, when ready:** start the countdown (RACE and SOLO), or arm the gate (LAP).
- **Short press, during a countdown:** cancel.
- **Short press, while running:** stop by hand. The time shows in orange and doesn't count as a best.
- **Hold 1 second, while running:** cancel the run, with no time.
- **Hold 1 second:** change the mode. While you hold, the board shows the mode you'll get when you let go.
- **Hold 3 seconds:** change the brightness: 100 → 60 → 30 → 12 %.
- **Hold while plugging in the power:** set the panel layout (see [Troubleshooting](#10-troubleshooting)).

The mode and brightness are remembered when the power is off.

### Modes

- **RACE:** for a helper at the gate.
  - Press the button: the board counts **3 – 2 – 1** (red, orange, yellow) and holds **SET** for a random time. Then it shows **GO**, and the clock starts.
  - The first runner through the beam stops it.
  - Crossings in the first second after GO are ignored, so someone near the gate can't stop it by mistake.
- **SOLO 15 / SOLO 30:** for training alone.
  - Press the button, then walk back to the start while the board counts down in big blue numbers. Then comes 3 – 2 – 1 – SET – GO.
  - It's 15 or 30 seconds from the press to SET. Walking pace is about 1½ yd (1.3 m) a second, so use 15 s for 20 yd and 30 s for 40 yd.
  - Walking back through the beam is ignored.
- **LAP:** for shuttles and courses that start and finish at the gate.
  - Press the button: the board shows **LAP ARMED**.
  - The **first** crossing starts the clock, and the next one, at least 3 seconds later, stops it.
  - Start from a step or two behind the line. No reaction time is included.

### What you see

- **Ready:** the mode, then **READY** (green), **BLOCKED** (red, something in the beam) or **NO LIDAR** (orange, no sensor).
- **Results:** a result flashes, then stays up until the next run.
  - **Gold:** a new best for the session.
  - **Green:** a normal time.
  - **Orange:** stopped by hand.
- **The session best resets** when you change mode or turn it off.
- **Every result is also printed** to the XIAO's USB serial port at 115200 baud, if a computer is plugged in.

---

## 10. Troubleshooting

- **GATE is scrambled, mirrored, upside down or split:** the panels are wired a different way than the firmware expects. Set the layout on the board:
  1. Hold the button while you plug in the power bank, then let go.
  2. The board shows GATE, a layout number (L0 to L15) and a blinking SET.
  3. Short-press until **GATE reads normally**, the right way up, with the red dot in the top-left corner.
  4. Hold the button for 1 second to save.
- **Flickering, random colours or dead pixels after the first few:** the data signal is weak.
  - The XIAO sends 3.3 V and the panels want close to 3.5 V. It usually works with a short wire, but not always.
  - Check the 330 Ω resistor is at the XIAO end, and keep the green wire away from the 5 V wire.
  - **If it still flickers, add a booster LED** from the leftover stick strip:
    1. Cut one LED off a spare strip.
    2. Power its 5 V pad through a **1N4001 diode** (stripe towards the LED), from the 5 V Wago. Its GND pad goes to the GND Wago.
    3. Wire XIAO D10 → 330 Ω → the booster's DIN, and the booster's DOUT → the panel's data.
    4. Set `BOOSTER_LEDS 1` in `config.h` and flash again.
    - The diode drops the booster's supply to about 4.3 V, so it accepts the XIAO's 3.3 V signal. It then passes a full-strength signal on to the panels.
- **NO LIDAR:** check the TF-Luna's 5 V and GND, and that TXD and RXD are crossed over (TXD to D2, RXD to D3).
- **BLOCKED with nobody there:**
  - Something is in the beam: grass, a bag, a person.
  - Or something right against the window (WINDOW): check the sensor sits flat against the window.
  - Wait 3 seconds after clearing it: the gate learns the lane again.
- **A runner wasn't caught:**
  - Keep the far edge of the lane within 8 ft (2.5 m) of the post.
  - Check the box points straight across the lane.
  - Fast runners in dark clothes on the far side are the hardest. Narrow the lane, or move the post closer.
- **The XIAO restarts when a time comes up**, or the bank switches off: the bank's port can't give 3 A. Use 60 % brightness, or set `LED_MAX_MA` to 2000.
- **The digits are hard to read in the sun:** face the board away from the sun, and use 100 % brightness.

---

## 11. Reference

**Files**
```
gate/
  README.md               this guide
  gate.scad               the CAD (OpenSCAD): grid, back, box, lid, grid_test
  board_lit.scad          the lit LEDs in the assembly picture (generated)
  stl/print/              ready-to-print files
  images/                 the pictures in this guide
  firmware/
    FinishGate/
      FinishGate.ino      the sketch: pins, serial, panels, button
      gate_core.h         the logic: sensor frames, lane learning, crossings, modes, fonts, layout, current cap
      config.h            settings
    test/
      test_gate.cpp       tests for gate_core.h
      preview.cpp         prints what the board shows, for images/board_states.png
      mock/               stand-in Arduino headers for the compile check
tools/build_gate.py       exports the STLs and checks the parts fit
tools/gate_preview.py     draws images/board_states.png
```

**Changing the design:** edit `gate.scad`, then run `python3 tools/build_gate.py`. It writes the STLs and reports any parts that overlap, or that won't fit the 220 × 220 mm bed.

**Key sizes**
- **Board:** 339 × 175 mm. The two halves are 169 × 175 mm each.
- **LEDs:** 32 × 16 at 10 mm pitch.
- **Digits:** 160 × 60 mm.
- **Louvers:** 8 mm deep. An LED is hidden beyond about 47° off-axis.
- **Seam:** the board's two halves meet with 4 mm more than one LED gap.
  - The decimal point always sits on the seam, so no digit is split.
- **Heights:** board centre 1.25 m, beam 0.9 m, pole 1.31 m.
- **Box:** 71 × 55 × 72 mm inside the clamp. The clamp is the same on the box and the board, for ¾ in Schedule 40 PVC (26.7 mm).

**Sources**
- **TF-Luna** (0.2–2.5 m on a 10 % black target, 70 klux, serial mode with pin 5 unconnected): [datasheet (Waveshare copy)](https://files.waveshare.com/upload/c/c3/SJ-GU-TF-Luna_A05_Datasheet.pdf), [Waveshare wiki](https://www.waveshare.com/wiki/TF-Luna_LiDAR_Range_Sensor), [product manual](https://cdn.shopify.com/s/files/1/0672/9409/files/TF-Luna_LiDAR_8m_Product_Manual.pdf)
- **WS2812B input threshold:** 0.7 × VDD on older datasheets, 0.63 × VDD on V5 ([Watterott V5 datasheet](https://learn.watterott.com/kb/ws281x/WS2812B-v5.pdf))
- **Sanwa OBSF-30:** 2.8 mm (0.110 in) tabs, a 30 mm hole, for panels 2–4 mm thick ([The Pi Hut](https://thepihut.com/collections/latest-raspberry-pi-products/products/official-sanwa-arcade-button), [Arcade Renovations](https://www.arcaderenovations.com/sanwa-snap-in-button-pink-obsf-30-p.html))
- **BTF 16 × 16 panel:** 160 × 160 mm, GRB colour order ([desertcart listing](https://www.desertcart.lk/products/33521540-btf-lighting-ws2812b-rgb-5050smd-individually-addressable-digital-16x16-256))
- **Sun and LED signs:** contrast matters as much as brightness, and black louvers help ([Daktronics](https://www.daktronics.com/blog/the-power-of-brightness-contrast))
