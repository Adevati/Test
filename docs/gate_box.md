# Gate boxes

One printed box per gate. It holds the power bank, the ESP32 and the TF-Luna, and
screws onto a tripod. Both gates use the same box; only the lid's label differs.

![Gate box: the lens window and visor at the front, the finger hole for the bank above it](img/side_box.png)

![Lid off, the near wall cut away: the bank in its bay, the ESP32 and the sensor screwed down](img/side_box_inside.png)

![From the back: the bank's port end, the turn latch, and the USB cable leaving its slot](img/side_box_back.png)

- **Power bank:** stands on its long edge in its own bay along one side, ports
  facing the back. It slides in and out from the back, and nothing else touches
  it. A turn latch on the back holds it in. To take it out, turn the latch down
  and push it out with a finger through the round hole in the front.
- **TF-Luna:** stands upright on the floor at the front, between two posts, its
  cable plug on top. Its two lenses sit in the window holes, and its face covers
  the rest of the holes from inside, so no dirt gets in. A clamp bar with 2 screws
  holds it down. A small visor above the window keeps high sun off the lenses.
- **ESP32:** sits pins-down on four corner pads inside four corner fences, with
  room under it for the wire sockets. A clamp bar with 2 screws presses on its
  metal can. The USB cable leaves through a slot in the back wall, and a tongue
  on the lid closes the slot over the cable.
- **Tripod:** a ¼"-20 nut sits in a pocket in the floor. The tripod's screw comes
  up through a thin skin of plastic and pulls the nut down onto it.

Outside size: 6.0 × 2.5 × 3.0 in (153 × 65 × 76 mm). It's 3.1 in (78 mm) across
the lid's screw lugs, and the visor sticks out 0.3 in (8 mm) at the front. The
beam comes out about ½ in (11 mm) above the tripod's head.

Every part has room to spare round it (the bank 2.6 mm across and 3.4 mm in
height), because the sizes are the makers' published ones, not caliper
measurements. The clamp bars take up the slack.

## 1. Printing

**Filament:** natural PETG for every part. No PLA: it sags in a hot car.

**Slicer:** Orca-Flashforge, printer "Flashforge Adventurer 5M, 0.4 nozzle", the
**Generic PETG** profile, glue stick on the plate. Then set:

- 0.2 mm layers
- 3 walls
- 15 % gyroid infill
- **no supports, no brim**

**One gate per plate.** Load the body, one lid, both bars and the latch together
and press Arrange. They fit on the Adventurer's plate.

| Plate | Files | Lay them on the plate | ≈ Time | ≈ Filament |
|---|---|---|---|---|
| Fit check | `cad/stl/side_box_fit_check.stl` | as it comes | 1 h | 19 g |
| Gate 1 | `cad/stl/side_box_body.stl` <br> `cad/stl/side_box_lid_start.stl` <br> `cad/stl/side_box_sensor_bar.stl` <br> `cad/stl/side_box_board_bar.stl` <br> `cad/stl/side_box_latch.stl` | all as they come: <br> body floor down <br> lid top face down (tabs up) <br> bars and latch flat | **7 h 45 min** | 170 g |
| Gate 2 | the same, with `side_box_lid_finish.stl` | the same | **7 h 45 min** | 170 g |

On its own, the body is 6 h 20 min, the lid 1 h 20 min, and the two bars and the
latch 11 minutes together. The times are slicer estimates at the Adventurer 5M's
speeds; Orca's own figure may differ a little.

Every hole has a pointed top or is small, and the lugs, latch block and visor
have 45° undersides, so nothing needs supports. The only bridges are the lid's
letters, whose strokes are 2 mm wide.

### Order

1. **Fit check, 1 h.** It's the front of the box, 40 mm tall: the window, the
   sensor's posts and the start of the bank's bay.
   - Set the sensor between the posts, lenses into the holes, and push it flat
     against the wall. Look in from the front: you should see only the lenses,
     with no gaps round the sensor's face.
   - Screw the sensor bar on (section 3, step 2). Snug, the sensor can't move.
   - Drop one end of the power bank into the narrow bay from the top. It should go
     in without force, with a little play.
   - If anything is off, tell me before the long print.
2. **Gate 1:** the START plate.
3. **Check gate 1** with the real parts (all of section 3). If anything is tight
   or loose, tell me before printing gate 2.
4. **Gate 2:** the FINISH plate.

## 2. Hardware (per gate)

| Item | Notes |
|---|---|
| 1 × ¼"-20 hex nut | Already on the list (3 bought: one spare). |
| 9 × M3 × 10 mm pan-head screws | 4 for the lid, 2 for each clamp bar, 1 for the latch. They cut their own thread. |
| The 1 ft USB-A to USB-C cable | Bank to ESP32. |
| The TF-Luna's cable with the 6 loose sockets | Sensor to ESP32. |

For the bars and the latch, **#4 × ½" pan-head sheet-metal screws** work as well
as M3 × 10. The lid needs M3.

## 3. Assembly

Do the bench test in [`firmware/README.md`](../firmware/README.md) (section 5)
first, with the parts loose on the table. Leave the wires plugged in: the sensor
and the board go in together.

1. **Nut.** Put 3 small dots of super glue (gel is easiest) on the ¼"-20 nut's
   outside edges, keeping it out of the threads. Press it to the bottom of the
   six-sided pocket in the square block on the floor. It should sit flat and not
   turn. Let it dry 10 minutes before you use a tripod.
2. **TF-Luna.** Its cable stays plugged in.
   - Stand it on the floor at the window end, between the two posts, **plug on
     top** and lenses toward the window.
   - Push it forward until both lenses sit in the window holes and its face is
     flat against the wall.
   - Lay the **sensor bar** (the one with a notch in its middle) across the two
     posts, rib down, notch toward the back, so it clears the plug.
   - Put in its 2 screws. Stop as soon as they're snug: the bar only needs to
     touch the sensor.
3. **ESP32.** Set it pins-down on the 4 corner pads:
   - the end with the metal can toward the sensor
   - the USB-C socket toward the back
   - each corner inside its little fence

   The wire sockets hang down under it. Lay the **board bar** (the straight one)
   across the two tall posts, rib down, over the metal can. Put in its 2 screws,
   snug.
4. **USB cable.** Plug the USB-C end into the ESP32. Lay the cable down into the
   slot in the back wall, so it comes out the back.
5. **Lid.** Letters up. The tongue under the lid goes into the cable slot, on top
   of the cable. Put in the 4 screws and stop as soon as they're snug. PETG
   strips if you keep going.
6. **Power bank.** Ports toward you, slide it into the narrow bay from the back,
   all the way in.
   - Screw the **latch** onto the back of the box, beside the bay. Turn it so it
     covers the bank's top corner. Tighten until it turns only when you push it.
   - To take the bank out, turn the latch down, then push the bank out with a
     finger through the round hole in the front.
7. **On:** loop the cable round and plug its USB-A end into the bank.

**To switch off,** pull the USB-A plug out of the bank.

**To charge,** plug the charger into the bank's input at the back. The box stays
closed.

**To press the bank's button** (its low-power mode), turn the latch down and slide
the bank back until you can reach the button. Then slide it in again.

The blue LED is inside. Natural PETG lets some light through, so in the shade
you may see the walls glow. The tablet's Setup page shows the same information.

## 4. On the tripod

- Screw the box onto the tripod's ¼"-20 screw until it's snug. A short phone-tripod
  screw is fine: only 1.2 mm of plastic is under the nut.
- Point the window straight across the lane.
- Set the tripod so the beam is 18–24 in off the ground. The beam is about ½ in
  above the tripod's head.
- **A tripod with a big 5/8"-11 screw** (laser-level and construction tripods) needs
  a 5/8"-11 female to ¼"-20 male adapter, about $5–8. The box has no room for a 5/8"
  nut.

## 5. If something doesn't fit

The sizes that matter are at the top of `cad/side_box.scad`. Tell me what's off
and I'll send new files, or change the number yourself and run `cad/build.sh`.

| Problem | Number | Fix |
|---|---|---|
| Bank too tight in its bay, or rattles | `bank_c`, 2nd number (2.6) | +1 looser, −1 tighter |
| Lid won't sit flat because the bank is too tall | `bank_c`, 3rd number (3.4) | +1 |
| Latch won't turn over the bank (bank too long) | `bank_c`, 1st number (2.0) | +1, or a washer behind the latch |
| Lenses don't line up with the window holes | `lu_lens`, 3rd number (8.8): the lenses' height above the sensor's bottom | your measurement |
| Sensor too tight between its posts | `s_gap` (0.7) | +0.3 |
| A clamp bar doesn't hold, or presses too hard | `bar_i` (0.6) | +0.3 firmer, −0.3 softer |
| Bar or latch screws strip or split the posts | `clamp_d` (2.4) | +0.2 if they split, −0.2 if they strip |
| Lid screws strip or split the lugs | `pilot_d` (2.6) | the same |
| Nut falls out, or won't go in | `nut_af` (11.6) | use the fit test's pick |
| ESP32 board isn't 51.74 × 29 mm | `pcb` | your measurement |

## Other box shapes

Before this one we tried `cad/stacked_box.scad`: the bank lay flat on top and held
the sensor and board down. It was too tight round the bank, and nothing was
screwed down, so it's no longer built. We also compared `cad/gate_box.scad`,
`cad/flush_box.scad` and `cad/sensor_box.scad`. Their sizes are in
[`img/size_vs_phone_side.png`](img/size_vs_phone_side.png).
