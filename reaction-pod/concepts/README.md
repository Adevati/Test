# Ninja-rig touch targets: two designs, full and lean

Open `index.html` (served over HTTP, it loads `mesh/*.json`) to see all four in 3D, on the rig bar and on the ground.

All four use the pod's electronics (XIAO ESP32-C3, VL53L0X proximity sensor, LiPo). The full versions use the BTF-LIGHTING 144 LEDs/m strip; the lean ones use 60 LEDs/m to reach about $20–22 a unit. All of them mount on a 1.6 in (40.6 mm) steel rig bar or stand on the ground. These are mock-ups: the outer shapes, mounts, light zones and where the parts go. They are not print-ready CAD yet.

## Touch Bell

The reaction pod on a new **rig plinth** (Ø126 × 23.5 mm), made to replace the bell at a touch point.

- **Rig:** a 10.5 mm deep groove (118° wrap) seats on the bar at any angle. A 1 mm TPU liner grips without scratching. 8 magnets (10 × 3 mm) sit just behind the liner, and a 25 mm hook-and-loop strap runs through two slots and a tunnel inside the plinth, then round the bar.
- **Ground:** sits flat on the plinth.
- **Light:** 124 LEDs in 3 zones: top ring 39, side band 47, and a new underglow ring 38.
- **Changes from the pod:** USB-C (short panel-mount extension) and a 2 A power switch move to the plinth side. The 3 screws become M3 × 35. The pod's floor magnets and TPU foot are dropped.
- About $46 a unit, $185 for four.

## Light Gate

A 0.91 m glowing pole with a lit crown. You touch the V on top, or the tip when it hangs from the rig.

- **Pole:** a ¾ in Schedule 40 PVC spine (the timing gate's pipe) with 3 strips round it (321 LEDs), behind 4 translucent Ø48 sleeves split by black collars.
- **Head:** Ø70 × 78 mm, with a crown band and a top ring (44 LEDs). Holds the XIAO, a 2000 mAh 103450 LiPo, the sensor under a V cap, USB-C and a 2 A switch.
- **Ground:** a Ø216 sand-filled foot with a TPU flex collar, so it tips and springs back when hit. Outdoors, it slides over the timing gate's ½ in rebar stake.
- **Rig:** a snap-on clamp (wraps about 220° of the bar) with 4 magnets and a strap. The pole hangs about 0.95 m below the bar.
- About $85–90 a unit, $345 for four. The LED strip is over half of that.

## Lean Bell (about $21.50)

Its own Ø117 × 42 mm dome instead of the pod on a plinth.

- **Rig:** the same 118° groove and 1 mm TPU liner as the Touch Bell, with 4 magnets and a 20 mm strap through two slots and a tunnel in the base.
- **Ground:** sits flat on its base.
- **Light:** 28 LEDs on 60/m strip: 12 under the top ring, 16 behind the side band. No underglow.
- **Inside:** XIAO standing on end (USB-C reached through the underside), 1200 mAh 603450 LiPo lying flat, VL53L0X under the V cap, SS12D00G3 switch with its lever recessed in the underside.
- Per unit: electronics $14.66, LEDs $2.61, magnets $0.80, strap $0.80, plastic $2.50. About $135 to buy for four.

## Light Stick (about $22)

> **Now build-ready, redesigned:** see [`stick/`](../stick/README.md). It's 30 cm tall, with 105 LEDs at 144/m and an 18650 cell. There's no proximity sensor: a slap tips it over or sets it swinging, and a motion sensor counts the hit. The mock-up below is kept for reference.

A 43 cm stick: a Ø60 lit tube in two printed halves and a Ø64 head with a lit crown band.

- **Ground:** slides over a ½ in rebar stake (or a ½ in dowel set in a board indoors) through the hole in its end cap.
- **Rig:** hangs head-down from a cord loop round the bar, a carabiner and a bridle through the end cap. The head is about 0.5 m below the bar.
- **Light:** 2 strips back to back on a 352 mm length of ¾ in PVC, each running up into the crown: 42 LEDs on 60/m strip. The countdown works on the tube.
- **Inside:** 1200 mAh LiPo on edge, XIAO lying flat on it with USB-C through the head wall, the sensor under the V cap, and the switch in the head wall.
- Per unit: electronics $14.66, LEDs $3.92, plastic $2.70, cord and carabiner $0.60. The PVC comes from the timing gate's spare. About $125 to buy for four.

4 Lean Bells and 2 Light Sticks cost about $170 to buy. A Lean Bell on 144/m strip (67 LEDs) would be about $27.

## Files

- `concepts.scad`: every mock-up part (`bell_*`, `gate_*`, `lb_*`, `ls_*`), in OpenSCAD. It reuses `v_glyph()` from `../cad/pod.scad`.
- `../tools/build_concepts.py`: renders the parts to `mesh/*.json` and copies the pod meshes the bell reuses.
