# Disc targets (mock-ups)

Stronger alternatives to Light Stick v3: the same electronics in a flat shape, so nothing acts as a lever.
These are concept mock-ups: true sizes, checked for clashes, but no print splits, joints or strip channels yet.

## Wide ring (current)

![The wide ring](images/ring.png)

A flat glowing ring, 333 mm across and 24 mm thick (38 mm at the hub). Viewer: [`index.html`](index.html).

**Nothing new to buy but one steel spring for the base,** a few dollars. Every other part is from the stick's
list or the house:

- the uncut strip, bank, board, sensor, switch cable, USB cable and socket;
- 4 × M3 × 10 screws per ring, epoxy and a glue stick;
- white printer paper, about 4 sheets per ring.

### How it works

- **The light:**
  - The uncut 1 m strip makes one flat turn round the inside of the rim, LEDs facing in. The rim is 1020 mm round, leaving a 20 mm gap at 6 o'clock for the wires.
  - The light runs inward between white printer paper on the back plate and the natural-PETG face, and leaves through the face.
  - The result is a band 69 mm wide (r 86 to 155), 522 cm² face on. That's about 3 times the stick's 166 cm² seen from the side.
- **Even glow:**
  - The face is 1.0 mm thick at the hub and rises in 7 steps to 3.4 mm at the rim. Paper also goes round the hub wall.
  - A Monte Carlo model of the light box puts the band within about ±8 % from edge to edge.
  - With a plain 2 mm face it was 4 times brighter at the rim than at the hub. Paper round the hub wall made the biggest difference.
  - The thicknesses are a guess at natural PETG's transmission, so a glow wedge settles them first.
- **Structure:**
  - The face stands on 12 natural-PETG posts at the hour positions, over a back ribbed underneath, with the rim wall all round.
  - The back is natural PETG behind the paper, so the back glows faintly. It's natural rather than black to save black filament.
- **Hub:**
  - A black cup, 172 mm across, holds the bank, board, sensor, switch box and USB joint.
  - The button and the USB-C socket come out of the back. The front cover with the V has 4 screws.
- **Hanging:** a bail at 12 o'clock takes the stick's carabiner. The ring faces along the bar and swings at about 0.9 Hz.
- **Spring base** (`pad_*`):
  - The ring's hinge clip at 6 o'clock hooks onto a printed pin, or an M6 bolt. To unhook it, slide the ring toward you.
  - A printed plunger on a steel compression spring pushes on the back's rib at 6 o'clock and holds the ring at 20°.
  - A slap pushes it down 14 mm onto two TPU bumpers under the ribs at 3 and 9 o'clock, then it springs back.
  - 3 printed stakes hold the base down.
- **The spring to buy:** about 5/8 in (16 mm) across or less, and 2½–3 in (64–76 mm) long.
  - On a kitchen scale, pushing it to half its length should read about 3½–4 kg (8–9 lb).
  - At rest it holds about 38 N.
  - Free alternative: a TPU loop, but TPU can slowly take a set under load and in the sun.
- **Mass and filament:**
  - About 960 g with the bank (the stick is about 690 g).
  - Each ring and its base: about 390 g of natural PETG, 370 g of black PETG and 12 g of TPU.
- **Prints:** 16 pieces for the ring and 9 for the base.
  - The face, back and rim are each 4 quarters (each about 167 × 167 mm), glued with epoxy. Everything fits the 220 mm bed.

### Files

- `ring.scad`: the CAD. Set `part` to a name in its dispatch list; `assembly` shows the ring on its base, and `info` echoes the plunger's heights.
- `../tools/build_ring.py`: exports `mesh/ring_*.json` and `mesh/pad_*.json` for the viewer, and runs the checks:
  - clashes: on its own, hung, and on the base both resting and slapped flat;
  - the plunger's contact and the spring's force;
  - print sizes;
  - filament by colour;
  - the swing.

### Before printing it for real

1. **A glow wedge:** a 30° slice of the back, face and rim, with paper on the back.
   - Lay part of the strip along its rim and switch on.
   - Adjust the face's steps until the band glows evenly.
2. **A spring test:** the cylinder and plunger with your spring.
3. **Then the real parts:**
   - the quarter splits and joints;
   - the strip's channel;
   - the wire path from 6 o'clock into the hub;
   - the bank's cradle;
   - the screw holes.

## Earlier mock-ups

The **halo disc** (200 mm, a glowing rim), its TPU-loop spring base and the **big hoop** (361 mm on three spokes).
CAD: `disc.scad`, checks: `../tools/build_disc.py`, viewer: [`halo.html`](halo.html), image: `images/mockups.png`.
