# Disc targets (mock-ups)

Stronger alternatives to Light Stick v3: the same electronics in a flat shape, so nothing acts as a lever.
These are concept mock-ups: true sizes, checked for clashes, but no print splits, joints or strip channels yet.

## Bevel halo (current)

![The bevel halo](images/bevel.png)

A glowing ring 215 mm (8.5 in) across and 61 mm thick: one printed diffuser over two level turns of the strip.
**No seams in the light, no glue, no paper, nothing to cut, all 144 LEDs.** Viewer: [`index.html`](index.html).

It's a design the user sent (a strike plate, a one-piece bevel diffuser, an LED carrier and a base), with fixes
from the light model:

- **Level rows, not a spiral.** As a 2-turn spiral, the strip lights one side of the bevel about 65 % brighter than
  the other, with a step where the ends meet. Here the bottom turn runs from 12 o'clock round, the strip climbs
  13 mm over 24°, then the top turn runs round again. The firmware drives the 6 LEDs in the climb 1.65 times brighter.
- **Natural PETG, not white.**
- **A stepped bevel.** With an even 1.6 mm bevel, its inner edge is about 10 times dimmer than its outer edge.
  Here it's 1.2 mm, with a band 2.4 mm thick from r 89 to 99 on the outside, and the striker covers the inner
  1.5 mm. The model then puts the bevel within about ±9 % from its inner edge to its outer edge.
- **A twist lock, and the striker locks it.** 3 lugs, a 30° clockwise twist under 45° ledges. The striker's 2 keys
  sit in notches in the diffuser's hidden inner edge, so it can't untwist while the 4 screws are in.

**To buy:** the base's steel spring (5/8 in across, 2½–3 in long). Everything else is from the stick's list:
the strip, bank, board, sensor, switch cable, USB joint and socket, and 6 × M3 × 10 screws per ring and base.

### How it works

- **Base** (`bv_base`, black, one print, Ø215 × 55):
  - a bay 158 mm across for the bank and its plugs, the board, the sensor, the switch and the USB joint;
  - the switch's button and the charging socket through the floor (the ring's back);
  - the carrier wall the strip winds on, rising 35 mm above the rim, and 4 screw bosses;
  - the bayonet notches and grooves round the rim; the eye at 12 o'clock and two hinge hooks at 6 o'clock on the back.
- **Strip** (`bv_strip`): two level turns at r 81.7, 69 LEDs each, plus 6 in the climb. Its wires go into the bay at 12 o'clock.
- **Diffuser** (`bv_diffuser`, natural, one print, Ø215 × 40): a 1.6 mm wall, the stepped bevel at 45°, and 3 lugs inside
  its foot. Print it bottom edge down: the bevel needs no supports.
- **Striker** (`bv_striker`, black, Ø173 × 5) with the V raised on top, 2 keys and 4 countersunk M3 × 10 screws.
- **The light** (light model, `kernel9.json` in the viewer):
  - per LED, 28 % of its light leaves through the visible bevel and 13 % through the wall;
  - one LED lights 17–27 mm of arc;
  - face on, 128 cm² glows (r 86.5 to 107.5), plus 81 cm² round the side. The stick shows 166 cm².
- **Spring base** (`bp_*`): as the saucer ring's, refitted. The plunger holds about 15 N at rest. Push the spring to half its
  length on a kitchen scale: it should read about 1½ kg (3–3½ lb). A slap pushes it down 16 mm.
- **Hung:** its centre is 240 mm below the bar and it swings at about 1 Hz. Its face tips about 9° down.
- **Mass and filament:**
  - about 600 g with the bank;
  - each ring and its base: about 330 g of black PETG, 66 g of natural and 12 g of TPU;
  - two of each: about 660 g of black, 130 g of natural and 25 g of TPU.
- **Prints:** the base, the diffuser and the striker; for the spring base, the frame, the plunger, the pin, 3 stakes and 2 TPU bumpers. The base and the diffuser are each 215 mm across,
  so they fit the 220 mm bed with little to spare.

### Files

- `bevel.scad`: the CAD. Set `part` to a name in its dispatch list; `info` echoes the derived sizes.
- `../tools/build_bevel.py`: exports `mesh/bv_*.json` and `mesh/bp_*.json` for the viewer, and runs the checks:
  - clashes: on its own, as the diffuser drops on, hung, and on the base both resting and slapped flat;
  - whether the lugs hold the diffuser down, and whether the striker's keys stop it untwisting;
  - the plunger's contact and the spring's force;
  - print sizes, with each part turned to its smallest footprint;
  - filament by colour, the glowing area, and the swing.

### Before printing it for real

1. Print the diffuser first (66 g of natural). Wind the strip round anything about 16 cm across, stand the diffuser
   over it and switch on. Check how even the bevel is, and whether the climb at 12 o'clock shows.
2. Test the spring in the printed cylinder and plunger.
3. Then add clips for the strip's edges and the cables, and a cradle for the bank.

## Saucer ring

![The saucer ring](images/saucer.png)

The wide ring with a bought face: a **12 in clear vinyl plant saucer, upside down**. One piece, so there are no
seams where it glows, and vinyl bends instead of cracking. Everything printed sits behind it. **No glue.**
305 mm across and 36 mm thick, with a glowing face 58 mm wide. Viewer: [`saucer.html`](saucer.html).

**To buy:** one saucer per ring, about $2.24
([Mainstays 12 in clear saucer, Walmart](https://www.walmart.com/ip/Mainstays-12-Clear-Heavy-Duty-Plastic-Circular-Plant-Saucer/443001877)),
plus the base's steel spring (or the free TPU loop). Everything else is from the stick's list or the house:

- the strip, bank, board, sensor, switch cable, USB cable and socket;
- 6 × M3 × 10 screws per ring and base (12 of the 14), and 15 zip ties per ring;
- baking paper (a 15 in roll) and white printer paper.

### How it works

- **The face:** the saucer's flat bottom is the face and its sloped side is the edge. Baking paper under it spreads the light: a disc, plus a second ring from 110 mm out.
- **The light:**
  - The strip makes one turn on a wall just inside the saucer's slope, LEDs facing in. The turn is 862 mm round, so 123 of the 144 LEDs fit.
  - Cut the last 21 off at the copper pads with scissors (no soldering) and keep them as spares.
  - The saucer is 30 mm deep inside, so the light has room to spread. The light model puts the glow within about ±10 % from the hub to the edge, with the second paper ring.
  - The face glows from r 72 to 130: 371 cm² face on. The printed ring had 522 cm², and the stick shows 166 cm².
- **No glue:**
  - The back prints in 4 natural-PETG quarters. Their joints sit behind the paper, so they don't show.
  - 15 zip ties through the saucer's lip hold the quarters' outer edges, along with the bail and hinge clips.
  - The hub drops in through the middle and twists 30°, so 4 lugs lock under the quarters' inner edges.
  - The cover's 4 M3 screws go through the saucer into the hub. That clamps the face and stops the hub twisting back.
  - The base's plunger lip takes 2 more M3 screws instead of glue.
- **Inside:**
  - Each quarter carries part of the strip's wall, part of a cone that hides the strip behind the saucer's slope, and 3 of the 12 posts that stop a slap pushing the face in more than 1 mm.
  - The hub is 132 mm across inside. The bank and its plugs lie on the floor, with the switch box, the sensor and the socket beside them. The board and the USB joint sit on top of the bank.
- **Spring base** (`sp_*`): as the printed ring's, with the pin 3 mm lower.
  - The plunger pushes on the back's flat underside and holds about 33 N at rest.
  - Push the spring to half its length on a kitchen scale: it should read about 3–3½ kg (7–8 lb).
- **Mass and filament:**
  - About 830 g with the bank and the saucer (the printed ring is 960 g).
  - Each ring and its base: about 214 g of natural PETG, 247 g of black PETG and 12 g of TPU.
  - Two of each need 428 g of natural and 494 g of black.
- **Prints:** 8 for the ring (4 quarters of 155 × 155 mm, the hub, the cover, the bail and the hinge) and the base's 9. Everything fits the 220 mm bed.

### Files

- `saucer.scad`: the CAD.
  - The saucer's sizes are at the top (`SC`): measure yours and refit.
  - Set `part` to a name in its dispatch list. `assembly` shows the ring on its base, and `info` echoes the derived sizes.
- `../tools/build_saucer.py`: exports `mesh/sc_*.json` and `mesh/sp_*.json` for the viewer, and runs the checks:
  - clashes: on its own, as the hub drops in, hung, and on the base both resting and slapped flat;
  - whether the twist lock holds;
  - the plunger's contact and the spring's force;
  - print sizes, with each part turned to its smallest footprint;
  - filament by colour, and the swing.

### Before printing it for real

1. Buy one saucer and measure it: across the top, across the bottom, the depth and the lip's width.
2. Test the glow with nothing printed. Stand the saucer upside down on printer paper and tape the strip round the inside of its rim, LEDs facing in. Put the baking paper under the face and switch on.
3. Test the spring in the printed cylinder and plunger.
4. Then add the lap joints, the clips for the strip and the cables, and the bank's cradle.

## Wide ring, all printed

![The wide ring](images/ring.png)

A flat glowing ring, 333 mm across and 24 mm thick (38 mm at the hub). Viewer: [`ring.html`](ring.html).
Its face prints in 4 glued quarters, so the seams sit in the glow: the saucer ring above replaces it.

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
