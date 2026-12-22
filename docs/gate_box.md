# Gate boxes

One small printed box per gate holds the ESP32 and the TF-Luna. It screws onto a
tripod. The power bank stays outside, in a printed holder zip-tied to a tripod
leg, and a short USB cable runs up to the box. Both gates use the same box; only
the lid's label differs.

**You drill the screw holes yourself.** Nobody publishes where the ESP32 board's
holes are, and a ruler can't find them closely enough. So the board sits on four
wide, solid posts and the sensor on a thick, solid wall. You hold each part in
place, mark through its own holes, and drill small pilot holes. Whatever the
exact positions, they line up.

![Gate box: the TF-Luna on the outside of the front wall, under the lid's roof](img/drill_box.png)

![Lid off: the ESP32 screwed to its four posts, the sensor's cable coming in through the slot in the front wall, the USB cable leaving at the back](img/drill_box_open.png)

![The bank holder zip-tied to a tripod leg, the power bank standing in it](img/bank_holder.png)

- **ESP32:** pins down on four posts, 28 mm above the floor so the wire sockets
  hang below it. Its antenna end (the silver can) rests against a small stop.
  Four small screws go through its corner holes into the posts.
- **TF-Luna:** on the **outside** of the 6 mm-thick front wall, standing on a
  shelf, plug on top, lenses facing out. Two small screws go through its ear
  holes into the wall. Nothing is in front of the lenses. Its cable drops into a
  slot in the top of the front wall.
- **Lid:** reaches out over the sensor as a roof, with short sides, to keep sun
  and rain off it. Two tabs under it close the cable slots on top of the
  cables. Four M3 screws hold it on.
- **USB cable:** leaves through a slot in the back wall and goes down to the bank.
- **Tripod:** a ¼"-20 nut sits in a block in the floor. The tripod's screw comes
  up through a thin skin of plastic and pulls the nut down onto it.
- **Power bank:** stands in the holder, ports up, on a tripod leg. Its button,
  its charging socket and the cable are all easy to reach.

Box: 3.6 × 1.8 × 1.6 in (92 × 46 × 40 mm); 4.2 in (108 mm) long with the shelf
and the roof. The beam comes out about ½ in (12 mm) above the tripod's head.

Bank holder: 1.8 in (47 mm) tall, with windows in its walls to save plastic. The
bank stands about 4 in out of its top.

## 1. Printing

**Filament:** natural PETG for every part. No PLA: it sags in a hot car.

**Slicer:** Orca-Flashforge, printer "Flashforge Adventurer 5M, 0.4 nozzle", the
**Generic PETG** profile, glue stick on the plate. Then set:

- 0.2 mm layers
- 3 walls
- 15 % gyroid infill, **but the box body at 100 %** (below)
- **no supports, no brim**

**Box body at 100 % infill.** Then wherever you drill, it's solid plastic, and the
screws bite. In Orca, right-click the body on the plate, choose **Add settings →
Strength**, and set **Sparse infill density** to 100 %. If it won't slice, set
the sparse infill pattern to **Rectilinear** there as well.

| Plate | Files | Lay them on the plate | ≈ Time | ≈ Filament |
|---|---|---|---|---|
| Gate 1 | `cad/stl/drill_box_body.stl` <br> `cad/stl/drill_box_lid_start.stl` | as they come: <br> body floor down <br> lid top face down (tabs up) | **3 h 20 min** | 72 g |
| Gate 2 | the same, with `drill_box_lid_finish.stl` | the same | **3 h 20 min** | 72 g |
| Holders | `cad/stl/bank_holder.stl`, twice | as it comes (open end up) | **1 h 55 min** | 30 g |

On its own, the body is 2 h 40 min (59 g), the lid 40 min (13 g), and one bank
holder 1 h (15 g). The times are slicer estimates at the Adventurer 5M's
speeds; Orca's own figure may differ a little.

The holders are optional: you can zip-tie a bank straight to a leg.

Every hole has a pointed top or is small, and nothing hangs out over air, so
nothing needs supports. The only bridges are the lid's letters, whose strokes
are 2 mm wide.

No fit check this time: nothing has to fit tightly. Print gate 1, build it, and
tell me if anything's off before you print gate 2.

## 2. Hardware (per gate)

| Item | Notes |
|---|---|
| 1 × ¼"-20 hex nut | Already on the list (3 bought: one spare). |
| 4 × M3 × 10 mm pan-head screws | The lid. They cut their own thread. |
| 6 × **M2 × 6 mm** pan-head screws | 4 for the board, 2 for the sensor. Self-tapping is best; machine screws (old-laptop screws) work too. |
| 2 zip ties, 8 in or longer | The bank holder to a tripod leg. |
| The 1 ft USB-A to USB-C cable | Bank to ESP32. |
| The TF-Luna's cable with the 6 loose sockets | Sensor to ESP32. |

**The small screws.** The sensor's ear holes are 2.2 mm, so its screws must be
M2. M2.5 laptop screws are too thick for the sensor but fit the board's holes
(about 2.8 mm). #2 sheet-metal screws (2.2 mm) are too thick for the sensor too.

- **Self-tapping** M2 screws (sold for plastic, coarse thread) grip best and
  strip least.
- **Machine screws** (like laptop screws) also work: they cut their own thread
  in PETG. Turn them in gently and stop at snug, because the fine thread strips
  more easily.
- **6 mm** long under the head. Longer screws need a deeper hole: move the tape
  on the bit to match.
- **M2 × 12 mm** (what the hardware store had) works too:
  - **Board:** put the tape at 7/16 in (11 mm). The posts are 26 mm tall and solid.
  - **Sensor:** spin two M2 nuts up each screw, tight under the head. They stay
    outside, between the head and the sensor's ear, as a thick washer. Put the
    tape at 5/16 in (8 mm): that's through the 6 mm wall and a little beyond. The
    screw threads into the wall, and its tip ends about 1 mm past the inside,
    beside the lid's corner screw post, clear of everything. (No nut goes inside:
    the corner post sits right behind each hole, so a nut couldn't sit flat.)

**The drill bit.** About the thickness of the screw's core, without the threads:

| Screw | Bit |
|---|---|
| M2 | **1/16 in** (1.6 mm) |
| M2.5 | 5/64 in (2.0 mm) |

Hold the bit behind the screw: you should see the threads stick out on both
sides. Too big and the screw won't bite; too small and it may split the plastic.

## 3. Assembly

Do the bench test in [`firmware/README.md`](../firmware/README.md) (section 5)
first, with the parts loose on the table. Leave the wires plugged in: the sensor
and the board go in together.

**Drilling:** wrap a bit of tape round the bit ¼ in (6 mm) from its tip, and stop
when the tape touches the plastic. Drill slowly, straight in, and back the bit out
now and then to clear the chips. A hand drill or a pin vise is fine.

**Marking:** a fine marker or a sharp pencil through the hole, or a pointed nail
pressed in to make a dimple. A dimple keeps the bit from wandering.

1. **Nut.** Put 3 small dots of super glue (gel is easiest) on the ¼"-20 nut's
   outside edges, keeping it out of the threads. Press it to the bottom of the
   six-sided pocket in the block on the floor. It should sit flat and not turn.
   Let it dry 10 minutes before you use a tripod.
2. **ESP32.** The sensor hangs outside the front for now, still wired up.
   - Set the board on the 4 posts, **pins down**, its wires hanging between them.
     The silver can goes toward the sensor end; push that end against the stop.
   - Mark through its 4 corner holes, lift it off, and drill each mark straight
     down to the tape.
   - Set it back and put in its 4 screws. Stop as soon as they're snug.
3. **TF-Luna.**
   - Lay its cable down into the slot in the front wall.
   - Stand the sensor on the shelf outside, its back flat against the wall, plug
     on top, under the slot. Lenses face out.
   - Hold it there and mark through its 2 ear holes. Take it away and drill both
     marks straight in to the tape. It's fine if the bit comes out inside.
   - Put in its 2 screws, snug.
4. **USB cable.** Plug the USB-C end into the ESP32. Lay the cable down into the
   slot in the back wall, so it comes out the back.
5. **Lid.** Letters up, the roof over the sensor. The two tabs under the lid go
   into the cable slots, on top of the cables. Put in the 4 screws and stop as
   soon as they're snug. PETG strips if you keep going.
6. **Bank holder** (once per tripod).
   - On the holder's back, two ribs each have two holes. Thread one zip tie
     through the top hole of both ribs, and the other through the bottom holes.
   - Hold it against a tripod leg, near the top, the leg between the ribs. Pull
     both zip ties tight round the leg and cut the tails.
   - Drop the bank in, **ports up**. It lifts straight out, so take it out
     before you fold or carry the tripod.
7. **On:** plug the USB cable's big end into the bank.

**To switch off,** pull the USB-A plug out of the bank.

**To charge,** lift the bank out, or plug the charger in where it stands.

**If the bank turns itself off,** press its button twice (low-power mode, the
light turns green).

The blue LED is inside. Natural PETG lets some light through, so in the shade
you may see the walls glow. The tablet's Setup page shows the same information.

## 4. On the tripod

- Screw the box onto the tripod's ¼"-20 screw until it's snug. A short phone-tripod
  screw is fine: only 1.2 mm of plastic is under the nut.
- Point the sensor straight across the lane.
- Set the tripod so the beam is 18–24 in off the ground. The beam is about ½ in
  above the tripod's head.
- Leave the cable from the box to the bank a little slack, so a bump doesn't
  pull on the board.
- **A tripod with a big 5/8"-11 screw** (laser-level and construction tripods) needs
  a 5/8"-11 female to ¼"-20 male adapter, about $5–8. The box has no room for a 5/8"
  nut.

## 5. If something doesn't fit

The sizes that matter are at the top of `cad/drill_box.scad`. Tell me what's off
and I'll send new files, or change the number yourself and run `cad/build.sh`.

| Problem | Number | Fix |
|---|---|---|
| A board hole misses its post | `bp_y` (8, 16.5): the posts' inner and outer edges, from the middle | widen, e.g. 7, 17.5 |
| The board's sockets touch the floor | `post_z` (floor + 26) | +2 |
| The USB cable won't lie in its slot | `bslot`, 1st number (6) | +2 |
| The sensor's cable won't lie in its slot | `fslot`, 1st number (8) | +2 |
| Bank too tight or loose in its holder | `cup_in`, 1st and 2nd numbers (+2.5, +3) | +1 looser, −1 tighter |
| Holder wobbles on the leg | `rib`, 3rd number (17): the gap between the ribs | about ¾ of the leg's width |
| Lid screws won't go through the lid | `lid_hole` (3.7) | +0.3, or drill the holes out with a 9/64 in bit |
| Lid screws strip or split the posts | `pilot_d` (2.6) | +0.2 if they split, −0.2 if they strip |
| Nut falls out, or won't go in | `nut_af` (11.6) | use the fit test's pick |

## Other box shapes

Before this one we tried boxes that held the bank inside: `cad/side_box.scad`
(the bank in its own side bay, the sensor and board held by clamp bars) and
`cad/stacked_box.scad` (the bank lying flat on top). Both depended on sizes we
couldn't measure, so they're no longer built. We also compared
`cad/gate_box.scad`, `cad/flush_box.scad` and `cad/sensor_box.scad`. Their sizes
are in [`img/size_vs_phone_side.png`](img/size_vs_phone_side.png).
