# Gate boxes

One printed box per gate. It holds the power bank, the ESP32 and the TF-Luna, and
screws onto a tripod. Both gates use the same box; only the lid's label differs.

![Gate box, lid lifted](img/gate_box.png)

![Inside, with the near wall left out](img/gate_box_inside.png)

- **Power bank:** stands on its long edge in a slot along one side. Its port end
  sticks out the back about ¾ in (21 mm), so you can always reach the USB plug:
  that's the on/off switch.
- **TF-Luna:** stands on its short end at the front, behind a window and a short
  sun hood.
- **ESP32:** sits pins-down on a small cradle behind the sensor, USB-C facing the
  back. The USB cable goes straight out through a slot in the back wall and loops
  round to the bank.
- **Tripod:** a ¼"-20 nut sits in a pocket in the floor. The tripod's screw comes
  up through a thin skin of plastic and pulls the nut down onto it.

Outside size: 6.1 × 2.3 × 3.1 in (155 × 59 × 80 mm), including the hood. The
beam comes out about 1 in (25 mm) above the tripod's head.

## 1. Printing

**Filament:** natural PETG for every part. No PLA: it sags in a hot car.

**Slicer:** Orca-Flashforge, printer "Flashforge Adventurer 5M, 0.4 nozzle", the
**Generic PETG** profile, glue stick on the plate (as for the sticks). Then set:

- 0.2 mm layers
- 3 walls
- 15 % gyroid infill
- **no supports, no brim**

| File | Qty | Lay it on the plate | ≈ Time | ≈ Filament |
|---|---|---|---|---|
| `cad/stl/gate_box_body.stl` | 2 | as it comes: floor down, hood at the front | 6 h 10 min | 140 g |
| `cad/stl/gate_box_lid_start.stl` | 1 | as it comes: label side down, fins up | 1 h 20 min | 25 g |
| `cad/stl/gate_box_lid_finish.stl` | 1 | the same | 1 h 20 min | 25 g |
| `cad/stl/gate_box_cradle.stl` | 2 | as it comes: open side down | 1 h alone, less with others | 6 g |

That's about **17 h and 340 g (¾ lb)** for both gates. The times are slicer
estimates at the Adventurer 5M's speeds; Orca's own figure may differ a little.

Every window and slot has a pointed or 45° top, so nothing bridges more than 6 mm.
Orca may still show a few short bridges inside the lid's letters. That's
normal: it only affects the bottom of the engraving.

### Order (done by Tuesday night)

1. **Fit test, 40 min** (`cad/stl/fit_test.stl`), if you haven't printed it yet.
   It checks the bank, the TF-Luna, the nut and the screw holes, and it can save
   a wasted 6-hour body. How to read it is at the top of `cad/fit_test.scad`.
   Send me the results if anything is off.
2. **Gate 1:** one body, the START lid and one cradle on one plate, about 8½ h.
   They all fit on the Adventurer's plate together. Start it in the evening.
3. **Check gate 1** with the real parts (section 3, steps 1, 2 and 6; the board
   isn't here yet). If anything is tight or loose, tell me before printing gate 2.
4. **Gate 2:** the same with the FINISH lid.

## 2. Hardware (per gate)

| Item | Notes |
|---|---|
| 1 × ¼"-20 hex nut | Already on the list (3 bought: one spare). |
| 4 × M3 × 10 mm pan-head screws | They cut their own thread in the posts. |
| The 1 ft USB-A to USB-C cable | Bank to ESP32. |
| The TF-Luna's cable with the 6 loose sockets | Sensor to ESP32. |

## 3. Assembly

Do the bench test in [`firmware/README.md`](../firmware/README.md) (section 5)
first, with the parts loose on the table. Then:

1. **Nut.** Drop the ¼"-20 nut into the six-sided pocket in the floor of the
   electronics side and press it to the bottom. It should sit flat and not turn.
2. **TF-Luna.** Plug its cable in. Hold it lenses toward the window, **cable end
   up**, and lower it between the two ribs until it sits on the floor against the
   front wall.
   - Cable end down won't work: the cable would hit the floor.
3. **Wires.** Push the 4 sockets onto the ESP32's pins (firmware README, section 1).
4. **ESP32.** Set it pins-down on the cradle:
   - the end with the metal can toward the sensor
   - the USB-C socket toward the back
   - each corner inside its little fence

   The sockets hang down inside the cradle, and the wires come out at its sides.
   Then set the cradle on the floor between the four small corner stops.
5. **USB cable.** Plug the USB-C end into the ESP32 and lay the cable down into
   the slot in the back wall.
6. **Power bank.** Ports facing back, slide it into the side slot from the back
   until it touches the front wall. It pushes past a springy bump in the middle
   wall, which holds it there.
7. **Lid.** The holes only line up one way round. Put in the 4 screws and stop as
   soon as they're snug. PETG strips if you keep going.
8. **On:** plug the cable's USB-A end into the bank.

**To switch off,** pull the USB-A plug out of the bank. Press on the end of the bank
with your thumb as you pull, or the bank comes out with the plug.

The blue LED is under the lid. Natural PETG lets some light through, so in the
shade you can see it glow. The tablet's Setup page shows the same information.

## 4. On the tripod

- Screw the box onto the tripod's ¼"-20 screw until it's snug. A short phone-tripod
  screw is fine: only 1.2 mm of plastic is under the nut.
- Point the hood straight across the lane.
- Set the tripod so the beam is 18–24 in off the ground. The beam is about 1 in
  above the tripod's head.
- **A tripod with a big 5/8"-11 screw** (laser-level and construction tripods) needs
  a 5/8"-11 female to ¼"-20 male adapter, about $5–8. The box has no room for a 5/8"
  nut.

## 5. If something doesn't fit

The sizes that matter are at the top of `cad/gate_box.scad`. Tell me what's off and
I'll send new files, or change the number yourself and run `cad/build.sh`.

| Problem | Number | Fix |
|---|---|---|
| Bank too tight or rattles in its slot | `bank_ct` (1.4) | +0.4 looser, −0.4 tighter |
| Lid won't sit flat because the bank is too tall | `bank_ch` (1.5) | +0.5 |
| Nut falls out, or won't go in | `nut_af` (11.6) | use the fit test's pick |
| Lid screws strip or split the posts | `pilot_d` (2.6) | use the fit test's pick |
| TF-Luna too tight between the ribs | `luna_c` (0.6) | +0.3 |
| ESP32 board isn't 51.74 × 29 mm | `pcb` | your measurement: then reprint just the cradle (1 h) |
| The board's pin headers reach the pads under its ends | `pad_y` | send me a photo of the underside |
