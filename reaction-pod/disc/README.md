# Disc targets (mock-ups)

A stronger alternative to Light Stick v3: the same electronics packed into a disc, so nothing acts as a lever.
These are concept mock-ups: true sizes, and checked for clashes, but no screw holes, strip channels or print
splits yet.

![The mock-ups](images/mockups.png)

## The designs

- **Halo disc** (`halo_*`): 200 mm across, 54 mm thick.
  - The uncut 1 m strip winds twice round a black core wall, LEDs facing out.
  - A natural-PETG rim 16 mm in front of the LEDs glows round the edge and on a ring on each face.
  - A black front plate with the V and a black back shell trap the rim between them.
  - The bank lies flat behind the front plate. Everything else sits in a bay behind it.
  - The button and the USB-C charging socket are in the middle of the back.
  - A bail at 12 o'clock hangs it from the stick's carabiner.
  - About 630 g with the bank (the stick is about 690 g).
- **Spring base** (`base_*`): the halo disc hooks onto an M6 × 130 bolt at the base's near edge.
  - A TPU spring loop props it at 20°, facing the kid. A slap snaps it flat onto three TPU bumpers, then it springs back.
  - Three landscape staples hold the base down.
- **Big hoop** (`hoop_*`): 361 mm across.
  - One flat turn of strip round a ring 1020 mm long. The electronics and controls sit in a 150 mm hub on three spokes.
  - It prints in 22 pieces, so it's the weakest of the three. About 880 g.

## Files

- `disc.scad`: the CAD. Set `part` to any name in its dispatch list; `pad_assembly` shows the halo on its base.
- `../tools/build_disc.py`: exports `mesh/*.json` for the viewer and runs the checks:
  - clashes: hung, and on the base both resting and slapped flat;
  - the spring's contact;
  - print sizes;
  - masses and the swing.
- `index.html`: the 3D viewer: designs, poses, the firmware's looks laid round the ring, X-ray, and the stick for scale.

## Before printing it for real

1. A rim test piece: a 60° slice of the rim and core wall, with a piece of strip stuck on. Check the glow.
2. A spring test: the TPU loop on its own. A 6-year-old should flatten it with one hand.
3. Then the real parts:
   - screw holes;
   - the strip's channel (the stick's profile, wound round the core wall);
   - wire paths;
   - print splits.
