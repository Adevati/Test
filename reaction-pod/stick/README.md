# Light Stick: slap it over

A 30 cm Tron light stick for kids aged about 6–14. There's no touch sensor. A slap knocks it over on the ground, or sets it swinging on the rig. A motion sensor in the base sees that, and the stick counts the hit. Adults can use it too. It just takes a lighter slap than they expect.

![Light Stick, standing and lit](images/stick_ground.png)

- **Size:** 30 cm tall. A Ø44 glowing tube on a hex base 60 mm across the flats, with a Ø50 glowing TPU crown.
- **Light:** 105 LEDs in 3 strips of 35 (144/m), spaced 120° apart on a ¾ in PVC spine. The strips run up into the crown, and their top ends light the V from underneath.
- **Weight:** about 385 g. The 18650 cell sits low in the spine, so the stick stands steady but falls when hit.
- **Trigger:** an MPU-6050 (GY-521) in the base reads tilt and spin. Nothing on the stick moves, and there's no window to keep clean.
- **On the ground:** it stands on its own foot ring and needs no stake. A slap knocks it over. It lies on a hex flat and the TPU crown, so the tube never touches the floor.
- **On the rig:** it hangs upside down from a paracord loop and a carabiner, base up. A slap sets it swinging. It tells which way up it is by itself.
- **Power:** a protected 18650 (2600 mAh) and a 10 × 15 mm rocker switch. It charges from the XIAO's USB-C port in the bottom plate.
- **Cost:** about $37 a stick in parts, or about $180 to buy everything for four (see [Parts to buy](#parts-to-buy-for-4)).

Open `index.html` through a local web server (`python3 -m http.server` in `reaction-pod`, then visit `localhost:8000/stick/`). It shows the real CAD on the ground or hung from a bar, with a slap animation, the countdown, an X-ray view and a laid-out kit view.

## What changed from the mock-up

- **Smaller:** 43 cm → 30 cm tall, and the tube is Ø60 → Ø44.
- **No proximity sensor:** you have to touch it, and it falls or swings every time. The VL53L0X and its window are gone.
- **More light:** 2 × 21 LEDs at 60/m becomes 3 × 35 at 144/m, so it lights all the way round.
- **Bigger battery:** the flat 1200 mAh LiPo becomes an 18650 cell inside the spine, with a 3 A rocker instead of the 0.5 A slide switch. The bigger cell lets the stick run brighter.
- **No stake:** the rebar stake is replaced by a hex base it stands on. It's meant to fall.
- **Hangs by the base, not the head:** the cord ties to a bar inside the bottom plate. The glowing crown hangs at the bottom.

## How it detects a hit

The stick works out which way up it is from gravity: upright means ground mode, upside down means rig mode. It checks again whenever it has been still for 2 s.

### On the ground

- **Hit:** it tilts past 30°. It can't come back from there, because it already tips past 11.6°.
- **Ready again:** someone stands it up, and it stays upright and still for 1 s. The drill only picks sticks that are standing.
- **Tipping:** about 0.07 N·s at two-thirds height knocks it over. That's a hand moving about 0.3 m/s, so a light tap for a 6-year-old. A moderate slap is 3–7 times that, so it always falls.
- **Wind:** a steady 30 km/h (19 mph) wind blows it over. If it falls while it isn't lit, it blinks amber so someone stands it up, and it doesn't count. On gusty days, use the rig.
- **Bumps:** a kid landing on a mat nearby makes it rock, but not past 11.6°, so that doesn't count.

### On the rig, and stopping false hits

![Light Stick hung from a 1.6 in bar on a paracord loop and carabiner](images/stick_rig.png)

A hanging stick swings at 0.93 Hz (a 1.1 s period).
- **A 0.1 N·s tap** at the tube starts it turning at about 60°/s.
- **A moderate slap** (0.3 N·s) starts it at about 180°/s and swings it about 30°.

The risk is the bar itself moving when kids use the obstacles. Each layer below removes a different kind of false hit:

1. **Hang it from the frame, not from an obstacle.** Use a top beam or a fixed bar that nothing swings or lands on. This does the most, and it costs nothing.
2. **The cord is a filter.** A cord can't push, so vertical bounces of the bar don't rock the stick at all. A 0.93 Hz pendulum also barely follows fast shaking. A frame that rattles at 3–10 Hz moves it 10–100 times less than it moves the bar. Keep about 10 cm of cord, and don't mount the stick rigidly.
3. **Use the gyro, not the accelerometer.** Jolts and bounces move the stick sideways without turning it. The accelerometer sees every jolt, but the gyro hardly does. A 0.1 m/s jolt of the bar turns the stick about 20°/s, and a light tap turns it about 60°/s.
4. **Look for a sudden change, not for motion.** A slap changes the swing rate by more than the threshold within about 40 ms. A moving bar pumps the swing up gradually, over several swings. The firmware compares the swing rate now with 40 ms ago, so a stick that's already swinging can still be hit.
5. **It must have been still before it lit up.** A stick only lights up after 0.5 s below a small motion floor. If the rig keeps shaking, it raises its threshold to a few times the background level instead.
6. **The other sticks veto the bar.** The sticks talk over ESP-NOW. If another stick on the same bar sees a similar jump within ±80 ms, it was the bar, not a hand. A real slap moves only one stick.
7. **Check that it actually swings.** A real slap leaves it swinging more than about 8° within 0.3 s, and a jolt doesn't. The reaction time is still taken from the first spike, so this check adds no delay to the time.
8. **The usual guards:** only the lit stick counts, there's a 1 s lockout after a hit, and there are age profiles. Start at about 45°/s for ages 6–8, 70°/s for 9–14 and 100°/s for adults.

**Tune it on your rig.** A tuning mode logs the peak jump for 10 real slaps and for a minute of kids using the rig without touching the sticks. Put the threshold halfway between the two. These numbers come from the CAD masses, not from a real rig.

## Sturdiness

- **Falls:** it lands at about 2.5 m/s on the TPU crown, with about 0.4 J, like dropping it from 11 cm. The crown band (Ø50) and the hex base (60 mm across the flats) hold the Ø44 tube 3–8 mm off a flat floor. Knock it over 20 times on your real floor before you trust it.
- **Stepped on:** the joint ring halfway up carries load straight to the PVC spine.
  - A 40 kg child standing on a lying stick puts about 25 MPa in the PVC (it yields at about 45). The 2.5 mm PETG tube wall sees about 32 MPa (PETG yields at about 50) and bends 2.7 mm, which is less than the 4 mm gap to the LEDs.
  - An adult may crack a tube. Tubes are cheap to reprint.
- **Hanging:** the plate's cord bar and its 3 screws take a hard yank (about 300 N). If kids might grab the stick and hang on it, add a lanyard breakaway clip to the rig loop so it pops off first.
- **Wet:** the IP30 strips and the open USB port make it for dry use only.

## Parts to buy (for 4)

Prices are approximate Amazon prices.

- **WS2812B 144/m, black PCB, IP30, 1 m reel × 3 (about $51).** The same BTF-LIGHTING strip as the pods. Each reel gives 4 strips of 35 with 4 LEDs left over, which is exactly 12 strips. Add a 4th reel ($17) if you want spares.
- **Seeed XIAO ESP32-C3 3-pack × 2 (about $35).** 4 boards, plus 2 spares.
- **18650 cell, 2600 mAh, with protection board and wire leads × 4 (about $28–40).** For example Tenergy 30011, or a 3-pack "18650 with PCB and JST". It must be **protected** and **have leads or tabs**: never solder to a bare cell. It must fit: Ø19 or less, and 72 mm or less including the board.
- **GY-521 (MPU-6050) 5-pack (about $10).** A 6-axis accelerometer and gyro.
- **Mini rocker switch, 10 × 15 mm (KCD11 type), pack (about $7).** It snaps into a 13.5 × 9 mm hole. Check your switch against that before you print.
- **¾ in Schedule 40 PVC, 5 ft (about $7).** 4 × 242 mm uses about 1 m.
- **M3 × 35 socket-head bolts and M3 nuts (about $6).** One of each per stick.
- **M3 × 10 pan-head screws.** 3 per stick, the same as the pods.
- **Resistors:** 330 Ω (3 per stick). Optional: 220 kΩ (2) and 100 kΩ (2).
- **550 paracord, 4 mm (about $8),** and **small aluminium carabiners, 10-pack (about $8).** Keychain carabiners are fine here.
- **Filament:**
  - black PETG: about 60 g a stick
  - natural PETG: about 140 g a stick
  - natural TPU 95A: about 20 g a stick
  - If you don't already have natural TPU, a 1 kg spool is about $22.
- **Supplies:** 26 AWG silicone wire, 22 AWG for the battery and switch, heat-shrink, double-sided foam tape, 5-minute epoxy and thin CA glue.

**Per stick:**
- strip about $12.40
- XIAO $5.85
- 18650 about $8
- GY-521 about $2
- PVC, hardware, cord and switch about $4
- filament about $4.50
- **Total about $37**

## Printed parts

![Every part laid out in build order: foot ring, plate with electronics, base, two tubes, joint ring, crown band, crown, spacer, PVC spine with strips, 18650](images/stick_kit.png)

Files are in `stl/print/`, already in print orientation. None of them need supports. Per stick:

- **Base:** `base.stl`, black PETG, 60 × 68 × 41. Print it top down. 4 walls and 25 % gyroid. The socket floor and the bay ceiling bridge.
- **Plate:** `plate.stl`, black PETG, 60 × 68 × 16. Print it flat side down at **100 % infill**, because the stick hangs from its cord bar.
- **Tube × 2:** `tube.stl`, natural PETG, Ø44 × 112.5. Print it upright at **100 % infill** (about 6 walls), so no infill pattern shows.
- **Joint ring:** `joint.stl`, black PETG, Ø46 × 12. Print it groove down at 100 %.
- **Crown:** `crown.stl`, Ø43.6 × 42.5. Print it cap face down at 100 %.
  - Start in **black PETG** and **swap to natural PETG at 1.0 mm**.
  - The black face then shows a natural V, and the strips light the V from underneath.
- **Spacer:** `spacer.stl`, any PETG, Ø20.6 × 144. Print it upright, with 3 walls and no infill.
- **Crown band:** `band.stl`, natural TPU 95A, Ø50 × 27. Print it wide end down, at 20 mm/s.
- **Foot ring:** `foot.stl`, TPU, Ø57.8 × 3. Print it flat.

For 4 sticks, print 4 of everything except the tube, which needs 8. That's about 215 g and roughly 9 hours of printing per stick, most of it the tubes. The 220 × 220 bed takes 8 tubes at once.

**Settings:**
- **PETG:** 0.2 mm layers at 240 / 80 °C.
- **TPU:** 2 walls, retraction short or off.
- **Before you print 8 tubes:** print a 20 mm slice of tube and hold it over a lit strip (see Checks).

## Key dimensions

![X-ray: PVC spine with the spacer and 18650 inside, the XIAO, motion sensor and rocker in the base](images/stick_xray.png)

- **Overall:** 300 mm tall. Hex 60 across the flats, 68 across the corners.
- **PVC spine:** ¾ in Sch 40 (Ø26.7 × 20.9), 242 long, from z 30 to 272. Its bottom sits on the socket floor.
- **Cross bolt:** M3 × 35 at z 37, through the base and the pipe. The battery rests on it.
- **Battery space:** z 39.5–111.5 inside the pipe (72 mm). The spacer runs from z 113 to 257.
- **Strips:**
  - z 47–290. The last 18 mm sit on the crown's spine.
  - They are centred at 90°, 210° and 330°, measured from the bolt axis (0°).
  - The 3.6 mm wire channels below them are at r 16.4.
- **Tubes:** Ø44 / Ø39, 112.5 long. The lower tube runs from z 44.5 (in the base groove) to 157 (in the joint groove). The upper tube runs from z 163 to 275.5 (under the crown band).
- **LED to diffuser:** a 4.1 mm gap, then a 2.5 mm wall.
- **Bay:** Ø53 × 23.5 under the base:
  - the XIAO stands at y −18, USB-C down
  - the rocker is at y +17.5, recessed 4 mm
  - the GY-521 sits on the cord-pocket roof at z 18
- **Foot ring:** Ø57 outside. It tips about its edge at r 28.5.

## Wiring

All of it goes in the bay under the base. Solder the strip leads first, while you can still reach them.

- **Battery leads:** cut the plug off **one wire at a time**, and tape each bare end until it's soldered.
- **Battery +** → rocker. The other rocker pin → XIAO `BAT+` (pad underneath) and the `5V` of all 3 strips.
- **Battery −** → XIAO `BAT−`, the `GND` of all 3 strips, and GY-521 `GND`.
- **Strip data:** XIAO `D2`, `D3` and `D10` → strips 1, 2 and 3 `DIN`, each through a 330 Ω resistor. The firmware drives them one after the other. If your LED library won't drive three, wire all three `DIN` to `D2` and they show the same thing.
- **GY-521:**
  - XIAO `3V3` → `VCC`
  - `D4` → `SDA`
  - `D5` → `SCL`
  - `D7` → `INT`, so it can wake on motion
- *Optional battery gauge:* two 220 kΩ resistors from the rocker's switched side to GND, with the middle to `D1`. This is the same as the pods.
- *Optional USB sense:* two 100 kΩ resistors from the XIAO `5V` pad to GND, with the middle to `D6`. The firmware then turns the LEDs off and sleeps while it charges.
- **Leave free:** `D0`, `D8` and `D9` affect start-up.
- **Wire sizes:**
  - 26 AWG silicone for the strip leads, because 3 wires have to fit each 3.6 mm channel.
  - 22 AWG for the battery and the rocker.

**Power.** The strips run straight off the cell (3.5–4.2 V), with no boost and no level shifter, the same as the pods.
- **Current cap:** about 1.2 A (`FastLED.setMaxPowerInVoltsAndMilliamps(4, 1200)`).
- **Low battery:** turn the LEDs off below 3.5 V.
- **Battery life:** about 2 hours lit flat out, or roughly 5–7 hours of drills where one stick in four is lit.

**Charging.** The rocker sits between the cell and everything else, so switch the stick **on** to charge it through the XIAO's USB-C port. It's in the bottom plate, so lay the stick down and plug in. A slim plug fits the recess best. A flat cell charges overnight.

## Assembly

Flash the firmware onto each XIAO before it goes in. You can still reach the USB port afterwards, but it's easier with the board on the bench.

1. **Cut the spine.** Cut the PVC to **242 mm** with square ends, and deburr it.
2. **Drill and mark it.**
   - Push the pipe into the base socket until it bottoms out.
   - Drill 3.4 mm (or ⁹⁄₆₄ in) straight through the base's bolt hole and both pipe walls. The base is the jig.
   - Pencil a line up the pipe from each of the 3 wire channels, then pull the pipe out.
3. **Fit the crown.** Epoxy the crown's plug into the **other** end of the pipe, so the spine's shoulder is tight against the pipe end. Let it cure.
4. **Fit the strips.**
   - Cut 3 strips of 35 LEDs on the copper pads.
   - Solder 15 cm of 26 AWG wire (`5V`, `GND`, `DIN`) to each strip's **input** end. The arrows point away from it.
   - Stick each strip centred on a pencil line, input end **17 mm** from the bolt end of the pipe. It runs up onto the crown spine and stops 3 mm under the cap.
   - Add a drop of CA at each end of each strip.
5. **Slide on the light parts.** Work from the bolt end and push each part up against the crown, in this order:
   - **crown band**, narrow spigot towards you
   - **tube**
   - **joint ring**, spigot first, with its 3 ribs **between** the strips
   - **tube**, into the joint's groove
6. **Load the battery.** Wrap the 18650 in one turn of foam tape. Slide the **spacer** into the pipe until it stops at the crown plug, then the **battery**, leads last. From now on, keep the crown on the bench so the battery can't slide out.
7. **Fit the base.**
   - Feed each strip's 3 wires down its channel and the battery leads through the centre hole.
   - Press the base on, so the pipe goes into the socket and the lower tube into the top groove.
   - Fit the M3 × 35 bolt, head on the counterbored side, with the nut in its hex trap. Make it snug, not tight. If the holes won't line up, the tube stack is too long, so sand a tube end.
8. **Fill the plate.**
   - Snap the rocker in from below.
   - Slide the XIAO into its cradle, USB-C down through the slot.
   - Stick the GY-521 on the round shelf with foam tape.
9. **Wire it (see Wiring) and test it.** Switch on and check all 3 strips. Tilt the stick and watch the IMU readings. Stick the XIAO's antenna flat on the bay wall, away from the battery leads.
10. **Close it up.**
    - Fit the plate with 3 × M3 × 10, snug: they cut their own thread.
    - Press the foot ring into its dovetail groove.
    - Tie a paracord loop round the cord bar (through the pocket) and tuck it in. On the rig, clip the carabiner to it and to a loop girth-hitched round the bar.

## Checks before printing 4 of everything

- **Diffuser test.** Print a 20 mm slice of tube and hold it 4 mm from a lit strip.
  - The three strips light their thirds evenly. Each one throws about ±50° of tube, with a slight dip between them.
  - If you see dots, try one of these: a whiter filament, slower printing for clearer layers, or a liner of drafting film (or baking paper) rolled inside the tube.
- **Tip test.** A standing stick should rock back from about 10° and fall from 12°. A flick at the crown should knock it over.
- **Parts as delivered.**
  - Measure the 18650: Ø19 or less, and 72 mm or less including the board.
  - Measure the rocker: its snap-in body must fit a 13.5 × 9 mm hole.
  - Check the USB-C plug on your cable. Its overmould must fit the 12.5 × 7.5 recess, or use a slim cable.
- **Stack fit.** With the bolt in, the crown should press the band down onto the tubes, with no rattle. If it's loose, put a paper shim under the band.
- **Swing test.** Hang one stick on the real rig. Then:
  - log 10 slaps
  - log a minute of kids using the obstacles nearby
  - set the threshold (see [How it detects a hit](#on-the-rig-and-stopping-false-hits))

## Changing the design

Everything is parametric in `stick/stick.scad` (OpenSCAD 2021.01 or newer). All parts are modelled in their assembled, standing position. `print_orient=true` gives the print pose. The rig kit is in bar coordinates.

```sh
python3 tools/build_stick.py   # print STLs to stick/stl/print, viewer meshes to stick/mesh
python3 tools/check_stick.py   # interference (standing and hung), mass, CG, tipping and swing numbers
```

The check passes when it reports "none unexpected". The M3 screws in the base bosses show as expected, because they cut their own thread.

- **Make it taller:** raise `PVC_Z[1]`, `STRIP_Z[1]`, `TUBE_L`, the joint and the crown together. Each 7 mm adds one LED per strip. Taller tips more easily, because the centre of gravity rises.
- **Make it steadier:** print the base at 100 % (+50 g low down). That lowers the centre of gravity about 13 mm and raises the wind limit to about 33 km/h.
