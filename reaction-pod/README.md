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
- **Electronics:** everything sits inside, all from Amazon. XIAO ESP32-C3 (or XIAO ESP32-C6: the slot fits either), 1200 mAh LiPo (603450), VL53L0X sensor, slide switch. The LEDs run straight off the battery, so there is no boost or level shifter. USB-C charges from underneath.
- **Magnetic base:** six 10 × 3 mm magnets in the floor let the pod stick to steel: posts, racks, fences with flat rails, a garage door or the timing gate's steel bars. Nothing inside the pod is affected by them (see [Magnets](#magnets)).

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
| Base | `base.stl` | Black PETG | Ø123.4 × 13.3 | Upright. Battery pocket, XIAO cradle, slide-switch seat, USB-C opening, 6 magnet pockets. |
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
| Screws | 3 × M3×10 pan or button head, from below, at r48, 30°/150°/270°. Ø6.6 counterbore to z 2.9, so the head stays at least 0.5 above the ground. They thread into Ø2.7 × 10 pilots. Set `use_inserts = true` for Ø4.2 heat-set insert holes. |
| Magnet pockets | 6 × Ø10.3, open to the inside, 0.6 floor skin underneath, in Ø13 bosses that rise to z 5.6. At (±42.9, 3), (±18.4, 39.4), (±34.8, −25.8). Magnet face to ground: 2.1. |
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

Prices are approximate (December 2026 snapshots) and change often. Prices move, so check them before you order.

| Item | Buy | ≈ Price | Where it goes |
|---|---|---|---|
| [Seeed XIAO ESP32-C3](https://www.amazon.com/dp/B0DGX3LSC7) + 1 [Seeed XIAO ESP32-C6](https://www.amazon.com/s?k=Seeed+Studio+XIAO+ESP32-C6) | 1 × C3 3-pack + 1 single C6 | $24–27 | Base cradle, USB-C down. The C3 comes with a stick-on Wi-Fi antenna; the C6 has one built in. See [The C6 pod](#the-c6-pod). |
| [BTF-LIGHTING WS2812B, 144 LEDs/m, **black PCB, IP30**, 1 m](https://www.amazon.com/dp/B01CDTEJR0) | 3 reels | $51 | Side 330 mm (47 LEDs) and top 277 mm (39 LEDs) per pod. 3 reels cover 4 pods if you cut carefully. |
| 603450 LiPo, 3.7 V 1200 mAh, protected, for example the [JLJLUP LP603450 4-pack](https://www.amazon.com/s?k=JLJLUP+LP603450+1200mAh+4Pcs) (Prime) | 1 × 4-pack | $23 | Base pocket, under the deck. **Must be 603450 (6 mm thick).** You cut the plug off, so the connector type doesn't matter. |
| [VL53L0X distance sensor, GY-530 board](https://www.amazon.com/dp/B0B4WCFB8L) | 5-pack | $15 | Pocket under the cap, looking up through the V |
| [SS12D00G3 mini slide switch, 3 mm lever](https://www.amazon.com/dp/B0F83SHDK9) | 20-pack | $5 | Base seat, lever down into the finger recess |
| [Neodymium disc magnets, 10 × 3 mm](https://www.amazon.com/s?k=10x3mm+neodymium+magnets) (N35 or stronger) | 1 pack of 50 or more, for all 4 pods | $10 | 6 per pod, in the base floor (about $2.50 a pod) |
| M3 × 10 pan- or button-head screws | 12, from the timing gate's M3 kit (or a [small pack](https://www.amazon.com/s?k=m3+x+10mm+pan+head+phillips+screws), $6) | $0 | 3 per pod, from underneath |
| Reflector: white tape, aluminium foil tape or a strip of printer paper | whatever you have | $0 | Lines the top light box |
| *Optional:* [MPU-6050 (GY-521)](https://www.amazon.com/s?k=GY-521+MPU-6050) | 5-pack | $10 | Deck pad, for kick and slap detection at the cap edge |

**Total: about $128 for four, about $32 a pod** when you also build the timing gate and share its screws and tools. **Pods alone: about $134, about $33.50 a pod.** Add about $3–4 of filament per pod. Leftovers: about 0.6 m of strip, 1 sensor, 16 switches and about 26 magnets.

**What changed in this cost pass (same features, both strips kept):**
- **Strip, kept as BTF-LIGHTING.** A generic 144/m strip would save about $18–21 for all three reels, about $5 a pod. It uses the same type of LED, but colour matching between reels and dead-LED rates are less predictable, and the strip is what makes the pods look good.
- **Batteries, −$17:** a 4-pack at about $5.75 a cell instead of four singles at about $10. You solder the leads anyway, so any connector works.
- **Screws, −$7 if you build the timing gate:** the base now takes pan- or button-head M3 × 10, the kind in the timing gate's M3 kit, instead of countersunk.
- **Reflector, −$4:** anything white or shiny works.
- **Magnets, +$10 for all four pods:** about $2.50 a pod. The 26 left over are useful on the timing gate.

**Not worth changing:**
- **The XIAO:** a single C3 takes a month to arrive, so the fourth pod uses a XIAO ESP32-C6. It fits the same slot and wiring. The XIAO's built-in battery charger saves a charger board, a second USB port and 4 more solder joints per pod. Cheaper ESP32-C3 boards save about $2 a pod but need all of that.
- **The slide switch:** it costs $0.25 a pod. Without it, 86 idle LEDs drain about 50 mA, which empties a battery in about a day.

Tools and supplies (shared with the timing gate, so buy them once):
- soldering iron, solder and flux
- wire: the timing gate's 22 AWG hook-up wire, or the 3-wire leads that come on each strip reel
- double-sided foam tape and heat-shrink
- a USB-C cable

## Magnets

**Yes, the electronics are fine with magnets.** Nothing in the pod reacts to a steady magnetic field:
- **ESP32-C3, LEDs and LiPo:** a static field does nothing to them.
- **VL53L0X:** it measures with light, not magnetism.
- **Slide switch:** its contacts are mechanical.
- **Optional MPU-6050:** it's an accelerometer and gyro with no compass. Don't swap in a 9-axis board (MPU-9250 or similar), because the magnets would swamp its compass.
- **Wi-Fi antenna:** it sits up on the deck, more than 10 mm above the magnets, which is enough.

**Layout.** Six 10 × 3 mm discs sit in pockets in the base floor, clear of the battery, XIAO, switch and screws.
- The pockets open to the **inside**, with a 0.6 mm skin of floor under each magnet.
- The steel pulls each magnet down onto plastic, so the glue only stops rattles. It never holds the load.
- The magnets sit 2.1 mm above the ground: 1.5 mm of foot ring plus the 0.6 mm skin.

**Holding strength.** My estimate is about 1.5–2 kg of pull on thick steel. A magnet model gives about 0.3 kg per N35 disc at that gap. Real magnets are a little weaker, and N52 discs are about 40 % stronger.
- **The pod weighs about 0.23 kg,** so it holds on a vertical steel surface and even upside down under a steel beam.
- **Thin sheet steel holds less:** a fridge door, a locker or a whiteboard.
- **Round wire doesn't work:** chain-link fence wire is too thin.
- **Knocks:** a hard sideways slap can knock it off a vertical surface. With the proximity cap nobody needs to touch it.
- **For more grip,** use N52 discs. The pockets stay the same.

**Fitting them.** Before anything else goes into the base:
1. Stack all six magnets and mark the top of the stack with a marker.
2. Drop each one into a pocket **marked side up**, so every pod's bottom has the same pole. Two pods then push apart bottom to bottom instead of snapping together in a bag.
3. Put a drop of CA or hot glue on top of each.

Keep loose magnets away from small children: swallowing two or more can be fatal.

## Sharing parts with the timing gate

The timing gate (your other build) and the pods share very few *parts*, but they share most of the *tools and supplies*, and they work well together.

**Buy once, use for both:**
- **Tools:** a USB-C soldering iron (an FNIRSI HS-02A with C245 tips is a good choice), its USB-C charger, the stand, solder, strippers and multimeter.
- **Supplies:** heat-shrink, double-sided foam tape, 22 AWG hook-up wire, zip ties and Velcro straps.
- **M3 screw kit:** the gate uses 8–16 mm lengths, and the pods take 12 of its 10 mm screws. That's why the base is now counterbored for pan heads.
- **USB-C cable:** both the XIAO and the gate's ESP32 board flash over USB-C.
- **Power bank:** it charges pods in the field through a USB-A to USB-C cable.

**Leftovers that are useful:**
- **Gate → pods:**
  - **Steel bars and PVC:** pods stick straight onto the gate's steel bars. For a stand of their own, zip-tie a $2 steel mending plate to a leftover length of the gate's PVC pipe on a rebar stake. That gives a magnetic pod stand at chest height for hand drills.
  - **Spare ESP32 board** (the gate comes in a 2-pack and uses one): it can run the phone page for the pods, plugged into the power bank, so no pod has to be the hub.
- **Pods → gate:**
  - **About 26 spare magnets:** hold the gate's sun visor or electronics box on its steel bars without zip ties.
  - **About 0.6 m of spare strip:** an optional colour countdown light on the scoreboard. The gate's 74HCT245 has 8 channels and the panels use about 6, so a spare one can probably drive the strip at 5 V.

**Use one pod as the gate's start line.** Both boards speak ESP-NOW, the ESP32's direct radio link, so a pod can talk to the gate with no Wi-Fi network. Firmware for both sides is still to write, but the hardware needs nothing extra.
- **Wave to start.** Wave over the pod at the start line to start the countdown. That replaces the gate's optional $12 key-fob remote.
- **Countdown at your feet.** The pod shows SET in orange and GO in green, right under a runner in a 3-point stance. That fixes the gate's "can't see the board while looking down" problem without the $6 buzzer.
- **Touch-off start.** The runner holds a hand over the pod, and the clock starts when the hand leaves. That times from first movement, so reaction time is left out, like a touchpad start. The VL53L0X reads every 20–33 ms, so the start is good to about ±0.03 s.
- **Scoreboard.** The gate's LED board can show the pods' drill results (hits, average reaction time) in big digits.

**Not worth doing:**
- **Running the gate on a XIAO.** It has just enough pins, but the gate's firmware and board layout are built for the 30-pin ESP32. It would save about $1.
- **Using the pods' VL53L0X as the gate's sensor.** It only reaches about 1–2 m and loses range in sun. The gate needs the TF-Luna.

## Wiring

- **Battery leads:** cut the plug off **one wire at a time** and cover each bare end with tape until it's soldered, so they never touch.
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

### The C6 pod

One pod can use a XIAO ESP32-C6 instead of a C3. It is the same length and the same pinout.
- **Fit:** the slot is 18.3 mm wide, which takes the C6 (17.8 mm). A C3 (17.5 mm) has 0.8 mm of play there; a dab of hot glue holds it.
- **Wiring:** the same as above. `BAT+` and `BAT−` pads are on the underside, and `D1`–`D5` carry the same names.
- **Antenna:** built in. There is no stick-on antenna to fit.
- **Firmware:** the same sketch. Use the `D` pin names, not GPIO numbers (they differ on the C6). Pick the *XIAO_ESP32C6* board when you flash that pod (Arduino-ESP32 core 3.x). It talks to the C3 pods and the timing gate over ESP-NOW like any other ESP32.
- **Charging:** slower, about 100 mA, so a flat battery takes about 12 hours. Charge it overnight. Mark that pod's base so you can tell it apart.

## Assembly

1. Line the inside of the top light box (the outer wall, Ø101) with white tape.
2. Wrap the top strip around the tower (Ø88) inside the light box, LEDs facing out. Feed its 3 leads down through the floor hole at 128°.
3. Wrap the side strip around the shared wall (Ø105), LEDs facing out. Feed its leads through the wall slot at 128°. Leave about 10 cm of slack so the top can sit beside the base while you work.
4. Press the halo into its slot from the top until it sits on the two ledges.
5. **Base:**
   - Fit the 6 magnets, all the same way up (see [Magnets](#magnets)).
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
10. Drive the 3 M3×10 pan- or button-head screws up from underneath, snug but not tight: they cut their own thread. Roll the bumper onto the base and press the foot ring into its groove.

## Checks before printing 4 of everything

- **Diffuser test.** Print a 30 mm slice of the band and hold it 4 mm from a lit strip. If you see dots, use a whiter filament or thicker walls (2.4 mm).
- **Halo fit.** The crush ribs stand 0.35 mm proud. If it's too tight, sand them. If it's loose, put three drops of clear CA under the halo.
- **Sensor.** The VL53L0X measures distance, so it reacts the same to a dark shoe and a pale hand.
  - Trigger at about 50 mm. It reads less reliably right at contact, so it should fire as the hand comes in.
  - Leave the window open: a cover adds reflections.
  - Test one pod in direct sun before printing four.
- **Magnet pockets.** A 10 × 3 mm disc should drop into its Ø10.3 pocket and sit 0.5 mm below the rim. If it's tight, ream the pocket by hand with a 10.5 mm drill bit. Check this on the first base.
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
