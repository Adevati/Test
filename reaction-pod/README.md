# Reaction pod: two light zones, one V

A DIY reaction / cone pod in a Tron style, built as a cheaper alternative to BlazePods. A pod lights up, you run over and hit it, and the next one lights up.
Each pod has **two separately lit rings**:
- a glowing ring around the top face
- a glowing band around the side

Each ring has its own LED strip and its own sealed light box, so the top and side can show different colours (blue team / orange team, cone colour, hit flash).

![Pod with blue top ring and orange side band](images/render_blue_orange.png)

- **Size:** Ø127 × 34 mm. A TPU bumper on the side and a TPU foot ring underneath.
- **Strike cap:** pick one per pod.
  - **Push:** the cap floats on 3 keyboard (MX-style) switches. It moves 2.5 mm to a hard stop.
  - **Proximity:** the cap is locked rigid, and a VCNL4040 looks out through a Ø7 window inside the V.
  - The LIS3DH accelerometer is fitted in both versions, so slaps and kicks register either way.
- **Logo:** the V is debossed 1 mm into the cap. Swap filament at 1.0 mm (or paint it) to colour it.
- **Electronics:** everything sits inside. XIAO ESP32-C3, 2000 mAh LiPo, 5 V boost, level shifter, slide switch. USB-C charges from underneath.

Open `index.html` through a local web server (`python3 -m http.server` in this folder, then visit `localhost:8000`) to orbit the real CAD. The viewer has exploded and section views, both cap types, and colour swatches for each ring.

## Printed parts

All sizes are in mm. Every part fits the Adventurer 5M bed (220 × 220) with plenty of room. Ready-to-print files, already laid flat, are in `stl/print/`.

| Part | File | Material | Size (print orientation) | How to print |
|---|---|---|---|---|
| Top body | `top_body.stl` | Black PETG | Ø124.0 × 30.0 | Upside down, bezel on the bed. 4 walls, 20 % gyroid. Press in 3 M3 heat-set inserts. |
| Halo (top ring) | `halo.stl` | Translucent / natural PETG | Ø100.6 OD, Ø88.4 ID × 3.0 | Flat, 100 % infill. Press-fits on 8 crush ribs. |
| Side band | `band.stl` | Translucent / natural PETG | Ø121.0 OD, Ø117.0 ID × 12.7 | Upright, solid 2 mm wall (5 perimeters with a 0.4 nozzle). |
| Strike cap, push | `cap_push.stl` | Black PETG | Ø83.4 × 5.0 (face Ø81.6) | Face down. Filament swap at 1.0 mm colours the V. |
| Strike cap, proximity | `cap_prox.stl` | Black PETG | Ø83.4 × 6.5 | Face down. Ø7 sensor window inside the V. |
| Sensor deck | `deck.stl` | Black PETG | Ø87.2 × 14.5 | Upright. The 3 switch towers double as hard stops. |
| Base | `base.stl` | Black PETG | Ø123.4 × 13.3 | Upright. Battery bay, XIAO cradle, USB-C and switch openings. |
| Side bumper | `bumper.stl` | TPU 95A | Ø127.0 OD, Ø123.2 ID × 10.5 | Upright, 20–25 mm/s. Snaps into the base channel. |
| Foot ring | `foot.stl` | TPU 95A | Ø118.1 OD, Ø107.9 ID × 3.5 | Flat. Presses into the dovetail groove. |
| Lock spacer ×3 | `lock_spacer.stl` | PETG | 20 × 20 × 2.5 | Proximity cap only. Locks the cap rigid. |

For 4 pods, print 4 of everything except the caps. Print as many push and proximity caps as you want: the two types swap without any other change.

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
| Battery pocket | 62.4 × 37.4 × 8 |
| Main walls / floor | 2.0 / 2.5 |
| USB-C plug opening (underside) | 8.5 × 13.0 |
| Screws | 3 × M3×10 countersunk, from below, into heat-set inserts (Ø4.2 × 6.5 holes) at r48, 30°/150°/270° |
| Switch positions | r28 at 90°/210°/330°, 14.0 plate cut-out, 1.5 plate |

![Full section](images/section_full.png)
![Rim detail](images/section_edge.png)

**How the light works.** One black wall (Ø101–105) carries the side strip on its outside face. On its inside face it carries the white reflector for the top light box, so neither zone leaks into the other.
- **Side band:** the strip shines straight out at the band from a 4 mm gap.
- **Top ring:** the strip faces outward onto white tape, and the bounced light comes up through the halo. This is an indirect light box, so you don't see LED dots on the top ring.

## Bought parts (per pod)

| Item | Size | Where it goes |
|---|---|---|
| WS2812B strip, 144/m, 10–12 mm wide | Side ≈ 330 mm (47 LEDs), top ≈ 277 mm (39 LEDs) | Side: shared wall. Top: tower. |
| LiPo 2000 mAh (Adafruit 2011) | 60 × 36 × 7, plus 1 mm foam | Base floor, under the deck |
| XIAO ESP32-C3 + its antenna | 21 × 17.5, standing upright | Base cradle, USB-C facing down |
| 5 V boost (Pololu U3V16F5 class) | 25 × 13.8 × 8.1 | Base floor |
| Level shifter (74AHCT125 board) | 20 × 10 × 6 | Base floor |
| Mini slide switch | 15 × 8 × 8 envelope | Base floor, lever through underside slot |
| LIS3DH accelerometer | 25.4 × 17.8 | Deck centre pad (both cap types) |
| Push cap: 3 × MX-style switch + 3 × M3×6 grub screw | 14 × 14 plate cut-out | Deck towers |
| Proximity cap: VCNL4040 breakout + Ø10 × 1 clear acrylic disc | 25.3 × 17.8 | Cradle under the cap |
| White vinyl tape, 12 mm | ~320 mm | Top light box reflector wall |
| 3 × M3 heat-set insert, 3 × M3×10 countersunk | | Top body bosses / base underside |
| 2 × 3-pin JST-SH or similar | | So the top can come off |

## Assembly

1. Heat-set the 3 M3 inserts into the top body bosses.
2. Line the inside of the top light box (the outer wall, Ø101) with white vinyl tape.
3. Wrap the top strip around the tower (Ø88) inside the light box, LEDs facing out. Feed its leads down through the floor hole at 128°.
4. Wrap the side strip around the shared wall (Ø105), LEDs facing out. Feed its leads through the wall slot at 128°. Add JST connectors so the top can come off.
5. Press the halo into its slot from the top until it sits on the two ledges.
6. **Base:** place the battery on foam, then the XIAO in its cradle (USB-C down), the slide switch, the boost and the level shifter.
7. **Deck:**
   - Clip the 3 switches in. Skip this for the proximity cap.
   - Stick the LIS3DH on the centre pad.
   - Pass the XIAO through its slot.
   - Drop the deck onto the 3 column pins.
8. Close up the top:
   - Set the cap on the switch towers with its key tab at 90°.
   - Set the band on the base step.
   - Lower the top body over everything. The tower lip captures the cap.
9. Drive the 3 M3×10 countersunk screws up from underneath. Roll the bumper onto the base and press the foot ring into its groove.
10. **Push cap only:** turn each grub screw until its switch clicks after about 1.5 mm of cap press.

## Checks before printing 4 of everything

- **Diffuser test.** Print a 30 mm slice of the band and hold it 4 mm from a lit strip. If you see dots, use a whiter filament or thicker walls (2.4 mm).
- **Halo fit.** The crush ribs stand 0.35 mm proud. If it's too tight, sand them. If it's loose, put three drops of clear CA under the halo.
- **Switch height.** MX stem height varies by brand, so the 3 grub screws set the preload. Kailh Choc switches also fit the 14 mm cut-out but need M3×10 grub screws.
- **Power.** 86 LEDs at full white draw over 5 A. Cap the firmware at about 1.5 A (FastLED `setMaxPowerInVoltsAndMilliamps(5, 1500)`) and use a boost rated for it. Single team colours at 50 % brightness are well under that.
- **Prox window.** Leave it open or fit a 1 mm clear acrylic disc. Printed clear PETG scatters IR and causes false triggers.

## Changing the design

Everything is parametric in `cad/pod.scad` (OpenSCAD 2021.01 or newer). All parts are modelled in their assembled position. `print_orient=true` lays a part flat for printing.

```sh
python3 tools/build.py      # export every part to stl/print, stl/assembly, stl/ghosts and mesh/ (viewer)
python3 tools/check_fit.py  # pairwise interference check, cap at rest and pressed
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
