# Gate boxes

One printed box per gate. It holds the power bank, the ESP32 and the TF-Luna, and
screws onto a tripod. Both gates use the same box; only the lid's label differs.

![Gate box, lid lifted](img/stacked_box.png)

![Lid off and bank out: the sensor on its pedestal, the ESP32 on its cradle](img/stacked_box_inside.png)

![From the back: the bank's ports between the two corner lips](img/stacked_box_back.png)

- **Power bank:** lies flat on top, resting on ledges round the walls. Its port
  end faces the back, between two small corner lips, so you can always reach
  the USB plug: that's the on/off switch. It also charges right there.
- **TF-Luna:** lies on its long side on a pedestal, lenses forward, 1 in (25 mm)
  behind the front window, so the box shades it from the sun.
- **ESP32:** sits pins-down on a small cradle behind the sensor, USB-C facing the
  back. The USB cable goes out through a slot in the back wall and loops up to
  the bank.
- **Held down by the bank:** the bank sits just above the sensor and the board,
  so neither can move if the box gets knocked or turned over.
- **Tripod:** a ¼"-20 nut sits in a pocket in the floor. The tripod's screw comes
  up through a thin skin of plastic and pulls the nut down onto it.

Outside size: 6.1 × 2.9 × 2.2 in (154 × 74 × 55 mm), 3.4 in (87 mm) across the
lid's screw lugs. The beam comes out about 1 in (27 mm) above the tripod's head.

## 1. Printing

**Filament:** natural PETG for every part. No PLA: it sags in a hot car.

**Slicer:** Orca-Flashforge, printer "Flashforge Adventurer 5M, 0.4 nozzle", the
**Generic PETG** profile, glue stick on the plate (as for the sticks). Then set:

- 0.2 mm layers
- 3 walls
- 15 % gyroid infill
- **no supports, no brim**

**One gate per plate.** Load the body, one lid and one cradle together and press
Arrange: they fit on the Adventurer's plate side by side.

| Plate | Files | Lay them on the plate | ≈ Time | ≈ Filament |
|---|---|---|---|---|
| Gate 1 | `cad/stl/stacked_box_body.stl` <br> `cad/stl/stacked_box_lid_start.stl` <br> `cad/stl/stacked_box_cradle.stl` | all as they come: <br> body floor down <br> lid flat side down, letters up <br> cradle open side down | **5 h 15 min** | 125 g |
| Gate 2 | the same, with `stacked_box_lid_finish.stl` | the same | **5 h 15 min** | 125 g |

That's about **10½ h and 250 g (½ lb)** for both gates. On its own, the body is
3 h 15 min, the lid 1 h and the cradle 1 h. The times are slicer estimates at the
Adventurer 5M's speeds; Orca's own figure may differ a little.

Every window and slot has a pointed or 45° top, and the ledges and lugs have
45° undersides, so nothing needs supports and nothing bridges more than 6 mm.

### Order

1. **Fit test, 40 min** (`cad/stl/fit_test.stl`), if you haven't printed it yet.
   It checks the bank, the TF-Luna, the nut and the screw holes, and it can save
   a wasted 5-hour plate. How to read it is at the top of `cad/fit_test.scad`.
   Send me the results if anything is off.
   - Its BANK frame is the same width as this box's bank space.
   - Its LUNA pocket is the same as the pocket on the sensor's pedestal.
2. **Gate 1:** the START plate, about 5¼ h.
3. **Check gate 1** with the real parts (section 3, steps 1, 2, 6 and 7; the board
   can wait). If anything is tight or loose, tell me before printing gate 2.
4. **Gate 2:** the FINISH plate.

## 2. Hardware (per gate)

| Item | Notes |
|---|---|
| 1 × ¼"-20 hex nut | Already on the list (3 bought: one spare). |
| 4 × M3 × 10 mm pan-head screws | They cut their own thread in the lugs. |
| The 1 ft USB-A to USB-C cable | Bank to ESP32. |
| The TF-Luna's cable with the 6 loose sockets | Sensor to ESP32. |

## 3. Assembly

Do the bench test in [`firmware/README.md`](../firmware/README.md) (section 5)
first, with the parts loose on the table. Then:

1. **Nut.** Put 3 small dots of super glue (gel is easiest) on the ¼"-20 nut's outside
   edges, keeping it out of the threads. Press it to the bottom of the six-sided pocket
   in the square block in the middle of the floor. It should sit flat and not turn.
   Let it dry 10 minutes before you use a tripod.
   - The pocket is a slip fit, so without glue the nut falls out whenever the box is
     upside down, and the tripod screw can push it up as you start the thread.
2. **TF-Luna.** Plug its cable in. Lay the sensor in the shallow pocket on top of
   the pedestal at the front, on its long side, lenses toward the window.
   - Its cable can leave from either end or from the back: there's room on all
     three sides.
   - If the plug hits the pocket's low rim, turn the sensor upside down (lenses
     still toward the window). The window is centred, so it works either way up.
3. **Wires.** Push the 4 sockets onto the ESP32's pins (firmware README, section 1).
4. **ESP32.** Set it pins-down on the cradle:
   - the end with the metal can toward the sensor
   - the USB-C socket toward the back
   - each corner inside its little fence

   The sockets hang down inside the cradle, and the wires come out at its sides.
   Then set the cradle on the floor between the four small corner stops, over the
   nut's block.
5. **USB cable.** Plug the USB-C end into the ESP32. Lay the cable down into the
   slot in the middle of the back wall, so it comes out the back.
   - Tuck the spare cable in behind the cradle.
   - Keep everything below the ledges, or the bank won't sit flat.
6. **Power bank.** Ports facing back, lower it in flat until it rests on the
   ledges, front end against the front wall.
   - Its port end sits between the two small corner lips at the back.
   - The notches in the side walls are for your fingers, to lower it in and lift
     it out.
7. **Lid.** Flat side down, letters up. Put in the 4 screws and stop as soon as
   they're snug. PETG strips if you keep going.
8. **On:** loop the cable up and plug its USB-A end into the bank.

**To switch off,** pull the USB-A plug out of the bank. The corner lips hold the
bank in.

**To charge,** plug the charger into the bank's input at the back. The box stays
closed.

The blue LED is under the bank now. Natural PETG lets some light through, so in
the shade you may see the side walls glow. The tablet's Setup page shows the same
information.

## 4. On the tripod

- Screw the box onto the tripod's ¼"-20 screw until it's snug. A short phone-tripod
  screw is fine: only 1.2 mm of plastic is under the nut.
- Point the window straight across the lane.
- Set the tripod so the beam is 18–24 in off the ground. The beam is about 1 in
  above the tripod's head.
- **A tripod with a big 5/8"-11 screw** (laser-level and construction tripods) needs
  a 5/8"-11 female to ¼"-20 male adapter, about $5–8. The box has no room for a 5/8"
  nut.

## 5. If something doesn't fit

The sizes that matter are at the top of `cad/stacked_box.scad`. Tell me what's off
and I'll send new files, or change the number yourself and run `cad/build.sh`.

| Problem | Number | Fix |
|---|---|---|
| Bank too tight between the walls, or rattles | `bank_cw` (1.5) | +0.5 looser, −0.5 tighter |
| Lid won't sit flat because the bank is too thick | `bank_ct` (0.8) | +0.5 |
| Bank won't sit flat on its ledges because the USB-C plug is very big | `cmp_h` (36) | +2 |
| Nut falls out, or won't go in | `nut_af` (11.6) | use the fit test's pick |
| Lid screws strip or split the lugs | `pilot_d` (2.6) | use the fit test's pick |
| TF-Luna too tight in its pocket | `luna_c` (0.6) | +0.3 |
| ESP32 board isn't 51.74 × 29 mm | `pcb` in `cad/gate_box.scad`, which makes the cradle | your measurement: then reprint just the cradle (1 h) |
| The board's pin headers reach the pads under its ends | `pad_y` in `cad/gate_box.scad` | send me a photo of the underside |

## Other box shapes

We compared three other shapes before choosing this one: `cad/gate_box.scad`,
`cad/flush_box.scad` and `cad/sensor_box.scad`. They aren't built. Their sizes are
in [`img/size_vs_phone_side.png`](img/size_vs_phone_side.png).
