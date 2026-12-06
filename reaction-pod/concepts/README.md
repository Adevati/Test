# Ninja-rig touch targets: two mock-ups

Open `index.html` (served over HTTP, it loads `mesh/*.json`) to see both in 3D, on the rig bar and on the ground.

Both use the pod's electronics (XIAO ESP32-C3, VL53L0X proximity sensor, LiPo) and the BTF-LIGHTING 144 LEDs/m strip, and both mount on a 1.6 in (40.6 mm) steel rig bar or stand on the ground. These are mock-ups: the outer shapes, mounts, light zones and where the parts go. They are not print-ready CAD yet.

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

## Files

- `concepts.scad`: every mock-up part, in OpenSCAD. It reuses `v_glyph()` from `../cad/pod.scad`.
- `../tools/build_concepts.py`: renders the parts to `mesh/*.json` and copies the pod meshes the bell reuses.
