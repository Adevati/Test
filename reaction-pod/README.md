# Reaction pod: two light zones, one V

A DIY reaction / cone pod in a Tron style, built as a cheaper alternative to BlazePods. A pod lights up, you run over and hit it, and the next one lights up.
Each pod has **two separately lit rings**:
- a glowing ring around the top face
- a glowing band around the side

Each ring has its own LED strip and its own sealed light box, so the top and side can show different colours (blue team / orange team, cone colour, hit flash).

![Pod with blue top ring and orange side band](images/render_blue_orange.png)

- **Size:** Ø127 × 34 mm. A TPU bumper on the side and a TPU foot ring underneath.
- **Strike cap:** this build uses the **proximity** cap.
  - **Proximity (chosen):** the cap is locked rigid on 3 printed spacers. A VL53L0X distance sensor looks up through a Ø7 open window inside the V. Nothing moves.
  - **Push (alternative):** the cap floats on 3 keyboard (MX-style) switches and moves 2.5 mm to a hard stop. The same pod takes either cap.
  - An optional MPU-6050 accelerometer on the deck adds slap and kick detection at the cap's edge.
- **Logo:** the V is debossed 1 mm into the cap. Swap filament at 1.0 mm (or paint it) to colour it.
- **Electronics:** everything sits inside, all from Amazon. XIAO ESP32-C3, 1200 mAh LiPo (603450), VL53L0X sensor, slide switch. The LEDs run straight off the battery, so there is no boost or level shifter. USB-C charges from underneath.

Open `index.html` through a local web server (`python3 -m http.server` in this folder, then visit `localhost:8000`) to orbit the real CAD. The viewer has exploded and section views, both cap types, and colour swatches for each ring.

## Printed parts

All sizes are in mm. Every part fits the Adventurer 5M bed (220 × 220) with plenty of room. Ready-to-print files, already laid flat, are in `stl/print/`.

| Part | File | Material | Size (print orientation) | How to print |
|---|---|---|---|---|
| Top body | `top_body.stl` | Black PETG | Ø124.0 × 30.0 | Upside down, bezel on the bed. 4 walls, 20 % gyroid. The M3 screws thread straight into its 3 bosses. |
| Halo (top ring) | `halo.stl` | Translucent / natural PETG | Ø100.6 OD, Ø88.4 ID × 3.0 | Flat, 100 % infill. Press-fits on 8 crush ribs. |
| Side band | `band.stl` | Translucent / natural PETG | Ø121.0 OD, Ø117.0 ID × 12.7 | Upright, solid 2 mm wall (5 perimeters with a 0.4 nozzle). |
| Strike cap, push | `cap_push.stl` | Black PETG | Ø83.4 × 5.0 (face Ø81.6) | Face down. Filament swap at 1.0 mm colours the V. |
| Strike cap, proximity | `cap_prox.stl` | Black PETG | Ø83.4 × 6.5 | Face down. Ø7 open sensor window inside the V. |
| Sensor deck | `deck.stl` | Black PETG | Ø87.2 × 14.5 | Upright. The 3 switch towers double as hard stops. |
| Base | `base.stl` | Black PETG | Ø123.4 × 13.3 | Upright. Battery pocket, XIAO cradle, slide-switch seat, USB-C opening. |
| Side bumper | `bumper.stl` | TPU 95A | Ø127.0 OD, Ø123.2 ID × 10.5 | Upright, 20–25 mm/s. Snaps into the base channel. |
| Foot ring | `foot.stl` | TPU 95A | Ø118.1 OD, Ø107.9 ID × 3.5 | Flat. Presses into the dovetail groove. |
| Lock spacer ×3 | `lock_spacer.stl` | PETG | 20 × 20 × 2.5 | Proximity cap only. Locks the cap rigid. |

For 4 proximity pods, print 4 of everything except `cap_push.stl`, plus 12 lock spacers. A push cap can be swapped in later without changing anything else.

### Print settings

- **PETG:** 0.2 mm layers, 4 walls, 20 % gyroid, 240 / 80 °C. No supports on any part.
- **Diffusers (halo, band):** natural or "translucent white" PETG at **100 % infill**, so light spreads evenly with no infill pattern showing. Print a test slice first (see Checks).
- **TPU 95A:** 20–25 mm/s, retraction short or off, 2 walls.
- **Tolerances:** sliding fits have 0.2 mm clearance per side. Press fits use crush ribs (halo) and crush bumps (deck), so small printer differences are taken up by the plastic, not by sanding.

## Key dimensions

| Feature | Value (mm) |
|---|---|
| Overall diameter / height | Ø127.0 / 34.0 |
| Strike face | Ø81.6, 4.0 thick |
| Top ring (halo), visible | Ø88.4 → Ø100.6 (6.1 wide), flush with the face |
| Side band, visible | Ø121.0, z 12.0 → 21.0 (9.0 tall), 3 mm behind the bumper |
| Side strip land (shared wall OD) | Ø105.0, z 10.5 → 22.5 |
| Top strip land (tower OD) | Ø88.0, z 17.8 → 29.8 |
| LED-to-diffuser gap, side | 4.0 |
| LED-to-reflector gap, top | 4.5 |
| LED strip width accepted | 10 or 12 mm |
| Cap travel (push) | 2.5 to a hard stop |
| Lower electronics bay | Ø101 × 9.0 high |
| Upper bay (deck to cap) | Ø84 × 14.5 high |
| Battery pocket | 52.5 × 35.6 × 9 high (603450 cell is 50 × 34 × 6) |
| Main walls / floor | 2.0 / 2.5 |
| USB-C plug opening (underside) | 8.5 × 13.0 |
| Screws | 3 × M3×10 countersunk, from below, at r48, 30°/150°/270°. They thread into Ø2.7 × 9 pilots. Set `use_inserts = true` for Ø4.2 heat-set insert holes. |
| Proximity sensor pocket | 25.8 × 18.3 × 2.5 under the cap. Takes the 13.3 × 10.5 GY-530 board, or larger boards up to that size. |
| Sensor window | Ø7, open, at (0, 6) inside the V |
| Slide switch seat | SS12D00G3 body 8.6 × 3.6 × 3.5, held lever-down 1 mm above the floor. The lever tip ends 0.5 mm inside the underside recess, 2 mm above the ground. |
| Switch positions | r28 at 90°/210°/330°, 14.0 plate cut-out, 1.5 plate |

![Full section](images/section_full.png)
![Rim detail](images/section_edge.png)

**How the light works.** One black wall (Ø101–105) carries the side strip on its outside face. On its inside face it carries the white reflector for the top light box, so neither zone leaks into the other.
- **Side band:** the strip shines straight out at the band from a 4 mm gap.
- **Top ring:** the strip faces outward onto white tape, and the bounced light comes up through the halo. This is an indirect light box, so you don't see LED dots on the top ring.

## Amazon shopping list (4 pods)

Prices are approximate (December 2026 snapshots) and change often.

| Item | Buy | ≈ Price | Where it goes |
|---|---|---|---|
| [Seeed XIAO ESP32-C3](https://www.amazon.com/dp/B0DGX3LSC7) | 3-pack + 1 single (or two 3-packs) | $25 | Base cradle, USB-C down. Includes the Wi-Fi antenna. |
| [BTF-LIGHTING WS2812B, 144 LEDs/m, **black PCB, IP30**, 1 m](https://www.amazon.com/dp/B01CDTEJR0) | 3 reels | $51 | Side 330 mm (47 LEDs) and top 277 mm (39 LEDs) per pod. 3 reels cover 4 pods if you cut carefully. |
| [603450 LiPo, 3.7 V 1200 mAh, protected, JST 2.0](https://www.amazon.com/dp/B09FLG39NX) | 4 (a multi-pack is cheaper) | $40 | Base pocket, under the deck. **Must be 603450 (6 mm thick).** |
| [VL53L0X distance sensor, GY-530 board](https://www.amazon.com/dp/B0B4WCFB8L) | 5-pack | $16 | Pocket under the cap, looking up through the V |
| [SS12D00G3 mini slide switch, 3 mm lever](https://www.amazon.com/dp/B0F83SHDK9) | 20-pack | $5 | Base seat, lever down into the finger recess |
| [M3 × 10 countersunk screws](https://www.amazon.com/s?k=m3+x+10mm+countersunk+screws) | 100-pack | $7 | 3 per pod, from underneath |
| [White vinyl electrical tape](https://www.amazon.com/s?k=white+electrical+tape) | 1 roll (or any white tape) | $4 | Reflector inside the top light box |
| *Optional:* [MPU-6050 (GY-521)](https://www.amazon.com/s?k=GY-521+MPU-6050) | 5-pack | $10 | Deck pad, for kick and slap detection at the cap edge |

**Total: about $150 for four, about $37 a pod**, plus about $3–4 of filament per pod. The packs leave spares: 1–2 XIAOs, 1 sensor and 16 switches.

Tools and supplies assumed:
- soldering iron, solder and flux
- a few metres of 26–30 AWG wire
- double-sided foam tape
- a USB-C cable

**Getting nearer $30 a pod:**
- **Strip ($13 a pod):** the biggest cost, and what makes the pod look good. Watch for a 2 m reel or a sale.
- **Batteries ($10 a pod as singles):** a multi-pack of 603450 cells usually brings this down to about $5–7.

## Wiring

- **Battery +** → slide switch middle pin. Switch outer pin → XIAO `BAT+` pad (underside) and the `5V` pad of both strips.
- **Battery −** → XIAO `BAT−` pad, both strips' `GND`, sensor `GND`.
- XIAO `3V3` → sensor `VIN`. XIAO `D4` → sensor `SDA`. XIAO `D5` → sensor `SCL`.
- XIAO `D2` → top ring `DIN`. XIAO `D3` → side band `DIN`. A 330 Ω resistor in each data line is cheap insurance.
- *Optional battery gauge:* two 220 kΩ resistors in series from switched + to GND, with the middle to `D1`.
- *Optional MPU-6050:* same 4 wires as the sensor (`3V3`, `GND`, `D4`, `D5`).

Pins `D0`, `D8` and `D9` are left free because they affect how the ESP32-C3 starts up.

**Power without a boost.** WS2812B LEDs run on 3.5–5.3 V, so a single LiPo (3.5–4.2 V) drives them directly. The XIAO's 3.3 V data signal is high enough at that voltage, so no level shifter is needed. Blue and green are slightly dimmer near empty. In firmware:
- Cap the LED current at about 500 mA (`FastLED.setMaxPowerInVoltsAndMilliamps(4, 500)`). That stays within the slide switch's 0.5 A rating and gives about 2 hours of continuous light, more in drills.
- Turn the LEDs off below 3.5 V.

**Charging.** The switch sits between the battery and everything else, so switch the pod **on** to charge it through the XIAO's USB-C port.

## Assembly

1. Line the inside of the top light box (the outer wall, Ø101) with white tape.
2. Wrap the top strip around the tower (Ø88) inside the light box, LEDs facing out. Feed its 3 leads down through the floor hole at 128°.
3. Wrap the side strip around the shared wall (Ø105), LEDs facing out. Feed its leads through the wall slot at 128°. Leave about 10 cm of slack so the top can sit beside the base while you work.
4. Press the halo into its slot from the top until it sits on the two ledges.
5. **Base:**
   - Press the slide switch into its seat, lever down.
   - Stick the battery into its pocket with foam tape.
   - Stand the XIAO in its cradle, USB-C down.
6. **Wiring:** solder everything (see Wiring). Then test before closing up: flash the firmware, switch on, and check both rings and the sensor.
7. **Deck:**
   - Stick the optional MPU-6050 on the centre pad.
   - Pass the XIAO through its slot.
   - Drop the deck onto the 3 column pins.
8. **Cap:**
   - Stick the VL53L0X face-up in the pocket under the cap. Look through the window from above and centre the sensor's two tiny openings in the hole before pressing it down.
   - Set the 3 lock spacers on the towers.
9. **Close up:**
   - Set the cap on the spacers with its key tab at 90°.
   - Set the band on the base step.
   - Lower the top body over everything. The tower lip captures the cap.
10. Drive the 3 M3×10 countersunk screws up from underneath, snug but not tight: they cut their own thread. Roll the bumper onto the base and press the foot ring into its groove.

## Checks before printing 4 of everything

- **Diffuser test.** Print a 30 mm slice of the band and hold it 4 mm from a lit strip. If you see dots, use a whiter filament or thicker walls (2.4 mm).
- **Halo fit.** The crush ribs stand 0.35 mm proud. If it's too tight, sand them. If it's loose, put three drops of clear CA under the halo.
- **Sensor.** The VL53L0X measures distance, so it reacts the same to a dark shoe and a pale hand.
  - Trigger at about 50 mm. It reads less reliably right at contact, so it should fire as the hand comes in.
  - Leave the window open: a cover adds reflections.
  - Test one pod in direct sun before printing four.
- **Parts as delivered.** Listings can be a millimetre off. Check the battery (≤ 51 × 35 × 6.5) and the sensor board (≤ 25.8 × 18.3) before printing four bases and caps.
- **Push cap (if you build one):** MX stem height varies by brand, so the 3 grub screws in the cap set the preload.

## Changing the design

Everything is parametric in `cad/pod.scad` (OpenSCAD 2021.01 or newer). All parts are modelled in their assembled position. `print_orient=true` lays a part flat for printing.

```sh
python3 tools/build.py      # export every part to stl/print, stl/assembly, stl/ghosts and mesh/ (viewer)
python3 tools/check_fit.py  # pairwise interference check, both caps, at rest and pressed
python3 tools/section.py    # redraw images/section_*.png
```

`mesh/*.json` holds the same assembled meshes as `stl/assembly` and `stl/ghosts`, in a compact form the viewer loads: indexed Float32 vertices, base64-encoded. Print from `stl/print`, not from these.

`build.py` and `check_fit.py` need `openscad`, `trimesh` and `manifold3d`. `section.py` also needs `matplotlib`, `scipy` and `networkx`. The check passes when it reports "no unexpected interference" for every cap state. These designed overlaps are expected:
- the halo crush ribs
- the deck crush bumps
- the snug bumper
- the foot dovetail
- the switch preload in the pressed state

**V logo.** The built-in V is an original glyph, so there are no licence issues. To use a font instead, install a free font and set `v_font`, for example `"Russo One"` or `"Tektur:style=Bold"`. Both are SIL Open Font License, which allows free commercial use. Then rebuild.

**Side USB port.** Charging is from underneath: flip the pod and plug in. If you'd rather charge from the side, move the XIAO cradle to the rim and cut the port through the base wall below the band. The bumper then needs a matching notch.
