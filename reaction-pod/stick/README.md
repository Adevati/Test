# Light Stick: slap it over

A 30 cm Tron light stick for kids aged about 6–14. There's no touch sensor:
- **On the ground,** a slap knocks it over.
- **On the rig,** a slap sets it swinging.

A motion sensor in the base sees that, and the stick counts the hit. Adults can use it too. It just takes a lighter slap than they expect.

> **There's a newer version:** [Light Stick v3](../stick3/README.md) plugs together with no soldering, using a ready-made LED board, a plug-in sensor and a USB power bank. It keeps this stick's detection, phone page, grass pad and rig kit.

![Light Stick, standing and lit](images/stick_ground.png)

- **Size:** 30 cm tall. A Ø44 glowing tube stands on a hex base 60 mm across the flats, with a Ø50 glowing TPU crown.
- **Light:** 105 LEDs in 3 strips of 35 (144/m), spaced 120° apart round a ¾ in PVC spine. The strips run up into the crown, and their top ends light the V from underneath.
- **Weight:** about 390 g. The 18650 cell sits low in the spine, so the stick stands steady but falls when hit.
- **Trigger:** an MPU-6050 (GY-521) in the base reads tilt and spin. Nothing on the stick moves, and there's no window to keep clean.
- **On the ground:** it stands on its own foot ring and needs no stake.
- **On grass:** it stands on a printed pad, pinned flat with 3 landscape staples. A steel washer sealed in the pad pulls on 3 magnets in the base. That holds it against the wind, but a slap still knocks it off.
- **On the rig:** a cord loop comes out of the base. Clip your carabiner to it and to a strap round the bar. The stick hangs upside down, crown at the bottom, and knows which way up it is.
- **Phone:** the sticks make their own Wi-Fi. A page on your phone starts drills and shows the reaction times. No app and no internet are needed.
- **Power:** a protected 18650 (2600 mAh) and a rocker switch. It charges from USB-C in the bottom plate.

**What to buy:** see [SHOPPING.md](SHOPPING.md). It has Amazon links for everything for two sticks, the filament, the soldering tools and the timing gate.

**3D viewer:** open `index.html` through a local web server. Run `python3 -m http.server` in `reaction-pod`, then visit `localhost:8000/stick/`. It shows:
- the real CAD, on the ground or hung from a bar
- a slap animation and the countdown
- an X-ray view and a laid-out kit view

## Contents

1. [The build at a glance](#1-the-build-at-a-glance)
2. [How it detects a hit](#2-how-it-detects-a-hit)
3. [Check the parts when they arrive](#3-check-the-parts-when-they-arrive)
4. [Printing on the Adventurer 5M](#4-printing-on-the-adventurer-5m)
5. [Wiring](#5-wiring)
6. [Flashing the firmware](#6-flashing-the-firmware)
7. [Assembly](#7-assembly)
8. [First power-up and setup](#8-first-power-up-and-setup)
9. [Using it](#9-using-it)
10. [Grass and the rig](#10-grass-and-the-rig)
11. [Troubleshooting](#11-troubleshooting)
12. [Reference: dimensions and sturdiness](#12-reference-dimensions-and-sturdiness)
13. [Changing the design](#13-changing-the-design)

---

## 1. The build at a glance

1. **Order the parts.** See [SHOPPING.md](SHOPPING.md). Check each delivery date in the cart.
2. **While you wait:**
   - Install the free slicer and the Arduino IDE ([4](#4-printing-on-the-adventurer-5m), [6](#6-flashing-the-firmware)).
   - Cut the PVC spines ([7](#7-assembly), step 1).
3. **Check the parts as they arrive** ([3](#3-check-the-parts-when-they-arrive)): the battery fit and the washer thickness take 2 minutes.
4. **Print.** For two sticks it's about 20–24 hours of printer time, over several prints. The tubes take most of it, and they can run overnight.
5. **Flash** both XIAO boards ([6](#6-flashing-the-firmware)). It takes about 10 minutes once the IDE is set up.
6. **Solder and assemble** ([5](#5-wiring), [7](#7-assembly)). Expect an evening for the first stick and less for the second.
7. **Set up** with your phone ([8](#8-first-power-up-and-setup)). Calibrate the level once, and tune the rig the first time you hang the sticks there.

**Tools:**
- **You have:** a saw for the PVC, a drill with a 9/64 in (3.5 mm) bit, wire strippers, the precision screwdriver set, and scissors for the LED strip.
- **To buy:** a soldering iron, solder and a multimeter (in the [shopping list](SHOPPING.md#3-soldering-tools)).

Every screw is a Phillips pan head, so the precision screwdriver set drives them all.

---

## 2. How it detects a hit

The stick works out which way up it is from gravity: upright means ground mode, and upside down means rig mode.

### On the ground

- **Hit:** it tilts past 30°. It can't come back from there, because it already tips past 11.7°.
- **The time** is taken from the moment it **starts** to tip (spinning faster than 25°/s), not from when it passes 30°. A slow fall doesn't add to the reaction time.
- **Ready again:** someone stands it up, and it stays upright, level and still for 1 s. The drill only picks sticks that are standing.
- **Easy to knock over:** about 0.07 N·s at two-thirds height. That's a hand moving about 0.3 m/s, so a light tap for a 6-year-old. A moderate slap is 3–7 times that, so it always falls.
- **Wind:** a steady 31 km/h (19 mph) blows it over on bare ground. If it falls while it isn't lit, it blinks amber so someone stands it up, and it doesn't count. On gusty days, use the grass pad or the rig.
- **Bumps:** a kid landing on a mat nearby makes it rock, but not past 11.7°, so that doesn't count.

### On the rig, and stopping false hits

![Light Stick hung from a 1.6 in bar on a cord loop, carabiner and strap](images/stick_rig.png)

A hanging stick swings at about 0.93 Hz (a 1.1 s period):
- **A light tap** (0.1 N·s) on the tube starts it turning at about 60°/s.
- **A moderate slap** (0.3 N·s) starts it at about 180°/s and swings it about 30°.

The risk is the bar itself moving when kids use the obstacles. Each layer below removes a different kind of false hit:

1. **Hang it from the frame, not from an obstacle.** Use a top beam or a fixed bar that nothing swings or lands on. This does the most, and it costs nothing.
2. **The cord filters the shaking.** A cord can't push, so vertical bounces of the bar don't rock the stick at all. A 0.93 Hz pendulum also barely follows fast shaking. A frame that rattles at 3–10 Hz moves it 10–100 times less than it moves the bar. Keep the hang short (10–15 cm), and don't mount the stick rigidly.
3. **Use the gyro, not the accelerometer.** Jolts and bounces move the stick sideways without turning it. A 0.1 m/s jolt of the bar turns the stick only about 20°/s.
4. **Look for a sudden change, not for motion.** The firmware compares the swing rate now with 20 ms and 40 ms ago.
   - A smooth swing cancels out, however big it is, so a stick that's already swinging can still be hit.
   - A slap is a sudden step.
   - A moving bar pumps the swing up gradually, over several swings.
5. **It only lights when it's settled.** It lights after 0.5 s with less than 15°/s of motion. If the rig keeps shaking for 2.5 s, it lights anyway, but raises its threshold to 3 × the background. The background is the typical loudest jump per second over the last 8 seconds.
6. **The other sticks veto the bar.** The sticks talk over ESP-NOW. If another stick sees a jump at least half as big within ±80 ms, it was the bar, not a hand. A real slap moves only one stick. **Hang both sticks on the same bar,** so they can check each other.
7. **Check that it keeps turning.** For 30–80 ms after the jump, the swing must stay well away from where it was heading. A knock on the tube, or a jolt, rings and dies away. A slap leaves it swinging.
   - The stick decides about 130 ms after the slap.
   - The reaction time is still taken from the first spike, so this check adds nothing to the time.
8. **The usual guards:** only the lit stick counts, and there's a 1 s lockout after a hit. The age setting sets the threshold:
   - ages 6–8: 45°/s
   - ages 9–14: 70°/s
   - adults: 100°/s
9. **Tune it on your rig** with the phone page ([8](#8-first-power-up-and-setup)). It records a minute of kids using the rig and then a few real slaps, and suggests a threshold halfway between. The numbers above come from the CAD masses, not from a real rig.

---

## 3. Check the parts when they arrive

Each check takes a minute. They catch the only parts that might not fit.

- **The 18650 cell:**
  - It must have a **protection board** (a small circuit board under shrink-wrap at one end) and **wire leads**.
  - Slide it into an offcut of the ¾ in PVC. It should go in by hand without forcing.
  - Measure it with a ruler, board included: **72 mm or less.**
  - If it's tight, take off any paper ring or foam on the cell. If it's still too long or fat, return it and use the backup in the shopping list.
- **The washers:**
  - **Magnet test.** A magnet must snap on hard. If it barely holds, the washer is stainless, so swap it at a hardware store.
  - **Penny test,** to choose the pad. Lay the washer flat on a table, with a US penny beside it (a penny is 1.5 mm thick). Run a fingertip from one to the other.
    - **Washer thinner than the penny:** print `pad_thin.stl` (for 1.0–1.5 mm washers).
    - **The same, or thicker** (up to a little more than a nickel, which is 1.95 mm): print `pad.stl` (for 1.5–2.3 mm washers).
    - **Much thicker than a nickel:** it won't fit, so use a thinner washer.
  - Both pads pause at the same height, so the printing steps are the same.
- **The LED strip:** it should be 144 LEDs per metre (the LEDs almost touch), and have arrows printed on it showing the data direction.
- **The rocker switch:** test-fit it in the printed plate. It should snap into the 13.5 × 9 mm hole. If it's tight, file the hole a little.
- **The USB-C cable:** plug a XIAO into your computer. If no new port appears in the Arduino IDE, the cable is charge-only, so try another one.

---

## 4. Printing on the Adventurer 5M

The stock 0.4 mm nozzle prints everything here. None of the parts need supports.

**Don't use PLA for any of these parts.** It softens at about 55 °C (130 °F), so a stick left in a hot car or in summer sun would sag. Use PETG and TPU.

### Set up the printer (once)

1. **Slicer:** install **Orca-Flashforge**. It's FlashForge's free slicer, and it has the Adventurer 5M profiles and a simple pause tool. Pick the printer "Flashforge Adventurer 5M, 0.4 nozzle".
2. **Build plate:**
   - Wash it with dish soap and warm water, rinse and dry it. Don't touch the surface afterwards.
   - Before each PETG or TPU print, rub on a thin, even layer of **glue stick**. PETG can bond so hard to bare PEI that it tears the coating off. The glue stops that, and also helps it stick.
3. **Changing from PLA:** on the printer's screen, unload the PLA. Then load the PETG at 240 °C, and let it run until no PLA colour comes out.
   - If the line comes out thin, curly or spitting, the old nozzle is partly blocked. Swap in the spare (FlashForge's quick-swap nozzle comes out by hand when cool).
4. **Keep it out of drafts.** The 5M is open, and PETG warps if a fan or an open window blows on it.

### Settings

- **PETG** (black, clear and white): start from the slicer's **Generic PETG** profile.
  - nozzle 240 °C
  - bed 70 °C (80 °C if corners lift)
  - 0.2 mm layers
  - part fan 30–50 %
- **TPU 95A:** start from **Generic TPU**.
  - nozzle 220–230 °C, bed 50 °C
  - **20–25 mm/s**
  - retraction off, or 0.5 mm at most
  - Put the spool where it turns freely. If the extruder clicks or skips, slow down further.
- **Some parts need their own infill or walls.** In Orca, right-click the part in the object list and choose **Add settings**. The list below says which parts.

### What to print (for 2 sticks)

The files are in `stl/print/`, already in print orientation. Print in this order:

1. **Test ring first:** `tube_test.stl`, clear PETG, about 20 minutes.
   - It's a 20 mm slice of tube. Hold it over a lit LED strip to check the glow (see [Checks](#diffuser-check) below).
2. **Black PETG plate:** 2 of each of these, on one bed. You need the base first, because it's the drilling jig.
   - `base.stl`: 4 walls, 25 % gyroid infill. It prints top down. The socket floor and the bay ceiling bridge, with no supports.
   - `plate.stl`: **100 % infill**, because the stick hangs from its cord bar. Flat side down.
   - `joint.stl`: 100 % infill, groove down.
   - `spacer.stl`: 3 walls, **0 % infill**. Any PETG colour works.
3. **Tubes:** `tube.stl` × **4**, clear PETG.
   - Set **6 walls** (wall loops) so the 2.5 mm wall prints solid and no infill pattern shows through.
   - All four fit on the bed. That's a long print, so run it overnight, or do 2 at a time.
4. **Crowns:** `crown.stl` × 2, 100 % infill, cap face down. Start in **black**, and swap to **clear at 1.0 mm**.
   - The V is cut through the black face, so the clear plastic behind it shows through, and the strips light it from underneath.
   - In Orca: slice, then in the preview drag the layer slider to the **first layer above 1.0 mm** (labelled 1.2 mm at 0.2 mm layers). Right-click the **+** and choose **Add pause**.
   - **At the pause:**
     1. Unload the black with the screen's filament controls, and load the clear.
     2. Let it run until it comes out clear.
     3. Pull the string off the nozzle with tweezers, not fingers: it's hot.
     4. Resume.
5. **TPU plate:** `band.stl` × 2 (wide end down) and `foot.stl` × 2 (flat).
6. **Grass pads:** `pad.stl` or `pad_thin.stl` (from the [penny test](#3-check-the-parts-when-they-arrive)), one at a time. Black PETG, 3 walls, 20 % infill, flat side down.
   - **The washer is sealed inside.** Add a **pause before the first layer that covers the washer pocket.** That layer starts at **4.4 mm**, so in Orca it's labelled **4.6 mm** at 0.2 mm layers.
   - In the preview, check that the layer below still shows the round pocket open, and that the paused layer is the first one closing over it.
   - **At the pause:** drop the washer into the pocket, flat, and press Resume. The printer prints the next layers over it.
   - **Don't pause any lower:** the nozzle would run into the washer.

**Totals for two:** about 240 g of black PETG (including the pads), 280 g of clear PETG and 40 g of TPU. The shopping list has 1 kg of each, so there's plenty for reprints.

### Diffuser check

Hold the test ring 4 mm from a lit strip (stick a short offcut of strip to the table, or wait until a stick is wired).
- **Good:** the light spreads into a soft band about ±50° wide, with no sharp dots.
- **If you see dots,** try one of these:
  - print slower, for clearer layers
  - try a different clear PETG
  - roll a liner of drafting film or baking paper inside the tube

---

## 5. Wiring

All of it goes in the bay under the base. Solder the strip leads first, while you can still reach them.

```
18650 +  → rocker → XIAO BAT+ (pad under the board)
                  → 5V of strips 1, 2 and 3
                  → 220k → D1 → 220k → GND
18650 −  → XIAO BAT−, GND of strips 1–3,
           GY-521 GND
D2  → 330 Ω → strip 1 DIN
D3  → 330 Ω → strip 2 DIN
D10 → 330 Ω → strip 3 DIN
3V3 → GY-521 VCC
D4  → GY-521 SDA
D5  → GY-521 SCL
```

- **Battery leads:** cut the plug off **one wire at a time**, and tape each bare end until it's soldered. Never let the two bare ends touch.
- **Battery +** goes to one rocker pin. The **other rocker pin** goes to:
  - the XIAO's `BAT+` pad (on the underside of the board)
  - the `5V` of all 3 strips
  - the top of the battery divider
- **Battery −** goes to:
  - the XIAO's `BAT−` pad
  - the `GND` of all 3 strips
  - GY-521 `GND`
  - the bottom of the divider
- **Strip data:** XIAO `D2`, `D3` and `D10` go to the `DIN` of strips 1, 2 and 3, each through its own 330 Ω resistor. Put the resistor at the XIAO end and cover it with heat-shrink. It doesn't matter which strip is which.
- **GY-521:** XIAO `3V3` → `VCC`, `D4` → `SDA`, `D5` → `SCL`. The `INT` pin isn't used.
- **Battery divider (needed):** two 220 kΩ resistors in series, from the rocker's switched pin to GND, with the middle to `D1`. The firmware uses it for:
  - the battery % on the phone
  - turning the LEDs off when the cell is low
- **Leave free:** `D0`, `D6`, `D7`, `D8` and `D9`. Some of them affect start-up.
- **Wire sizes:**
  - 26 AWG silicone for the strip leads, because 3 wires have to fit each 3.6 mm channel
  - 22 AWG silicone for the battery, the rocker and the 5V/GND joins
- **The BAT pads** under the XIAO are small. Tin each pad and wire first, then join them with a quick touch of the iron.

**Power:**
- The strips run straight off the cell (3.5–4.2 V), with no boost and no level shifter.
- The firmware caps the LEDs at about 1.2 A (`LED_MAX_MA` in `config.h`) and dims slightly if a look would draw more.
- **Battery life:** about 2 hours lit flat out, roughly 4 hours of non-stop drills with two sticks, or about 12 hours sitting on and ready. A normal session mixes these, so expect about 5–6 hours.
  - **Where it goes:** the radio and chip take about 90 mA and the dark LEDs about 63 mA, all the time. A lit target takes up to 1.2 A. Waiting and idle, only the crown glows (about 15 mA).
  - **Cold:** a cold cell gives less, and dips sooner under load. Keep the sticks indoors until the session. **Never charge a cell below freezing:** let a cold stick warm up for an hour first.
  - **More run time:** a 3000–3500 mAh protected cell with leads gives up to 35 % more. It has to pass the same fit check: 72 mm or less, board included.

---

## 6. Flashing the firmware

The firmware is in [`firmware/LightStick/`](firmware/LightStick). Every stick runs the **same** firmware. There are no per-stick settings: each stick takes its ID from its chip.

**Set up the Arduino IDE (once):**
1. Install the [Arduino IDE 2](https://www.arduino.cc/en/software).
2. **Boards Manager:** install **"esp32 by Espressif Systems"**, version **3.x**.
3. **Library Manager:** install **"Adafruit NeoPixel"**.

**Flash each XIAO** (before it goes in the stick is easiest):
1. Open `firmware/LightStick/LightStick.ino`. The other files in that folder open with it.
2. Choose **Tools → Board → esp32 → XIAO_ESP32C3**, and the port that appears when you plug the board in.
3. Click **Upload**. "Hard resetting via RTS pin" at the end means it worked.
4. **If no port appears, or the upload fails:**
   1. Hold the XIAO's tiny **B** (boot) button while you plug the cable in, then let go.
   2. Upload again.
   3. Press **R** (reset) when it's done.

**Flashing a finished stick:** switch it **on**, lay it down and plug into the USB-C in the bottom plate.

**Settings you might change** are in [`config.h`](firmware/LightStick/config.h):
- `WIFI_SSID` and `WIFI_PASS`: the sticks' Wi-Fi name and password ("LightSticks" and "ninja1234"). The password needs 8 characters or more.
- `LED_MAX_MA`: the current cap.
- `DEFAULT_AGE` and `DEFAULT_HITS`: what the phone page starts with.
- The pins, if you wire it differently.

The detection and drill logic has its own tests that run on a computer. See [`firmware/test/README.md`](firmware/test/README.md).

---

## 7. Assembly

![Every part laid out in build order: foot ring, plate with electronics, base, two tubes, joint ring, crown band, crown, spacer, PVC spine with strips, 18650](images/stick_kit.png)

1. **Cut the spine.**
   - Cut the ¾ in PVC to **242 mm**, with square ends. Mark it all round with tape, and saw slowly along the tape edge.
   - Deburr the ends with sandpaper or a knife.
2. **Drill and mark it.**
   - Push the pipe into the base socket until it bottoms out.
   - Drill **9/64 in (3.5 mm)** straight through the base's bolt hole and both pipe walls. The base is the jig.
   - Pencil a line up the pipe from each of the 3 wire channels, then pull the pipe out.
3. **Fit the crown.** Epoxy the crown's plug into the **other** end of the pipe, with the spine's shoulder tight against the pipe end. Let it cure for 15 minutes.
4. **Fit the strips.**
   - Cut 3 strips of 35 LEDs, across the middle of the copper pads.
   - Solder 15 cm of 26 AWG wire (`5V`, `GND`, `DIN`) to each strip's **input** end. The arrows point away from it.
   - Peel and stick each strip centred on a pencil line, with the input end **17 mm** from the bolt end of the pipe. It runs up onto the crown spine and stops 3 mm under the cap.
   - Add a drop of CA at each end of each strip.
5. **Slide on the light parts.** Work from the bolt end, and push each part up against the crown, in this order:
   1. **crown band**, narrow spigot towards you
   2. **tube**
   3. **joint ring**, spigot first, with its 3 ribs **between** the strips
   4. **tube**, into the joint's groove
6. **Load the battery.**
   - Slide the **spacer** into the pipe until it stops at the crown plug, then the **battery**, leads last.
   - If the cell rattles, wrap it in one turn of electrical tape.
   - From now on, keep the crown end down on the bench so the battery can't slide out.
7. **Fit the base.**
   - Feed each strip's 3 wires down its channel, and the battery leads through the centre hole.
   - Press the base on, so the pipe goes into the socket and the lower tube into the top groove.
   - Fit the **M3 × 35** screw through the counterbored side, with the nut in its hex trap on the other side. Make it snug, not tight.
   - If the holes won't line up, the tube stack is too long, so sand a tube end.
8. **Fill the plate.**
   - Press the 3 magnets into their pockets. Either way up works, because they pull on plain steel.
   - Don't glue them yet: do the [magnet test](#magnet-test-no-scale-needed) first.
   - Snap the rocker in from below.
   - **Click the antenna** that came with the XIAO onto its tiny gold connector. Without it, the sticks only reach each other at a metre or two.
   - Slide the XIAO into its cradle, with USB-C down through the slot.
   - Stick the GY-521 flat on the round shelf with foam tape, **chips facing up**, away from the plate's flat underside.
   - The firmware expects it that way round: upside down, the stick thinks it's hanging.
9. **Wire it** ([5](#5-wiring)), **then check before power:**
   - With the multimeter on continuity, there should be **no beep** between the switched rocker pin and battery −.
   - Stand it up and switch on. Its crown breathes slowly in cyan.
   - Tip it over: it should blink amber.
   - If it blinks magenta, the motion sensor isn't answering: check `SDA`, `SCL`, `VCC` and `GND`.
   - Stick the XIAO's flat antenna to the bay wall, away from the battery leads.
10. **Close it up.**
    - Fit the plate with 3 × **M3 × 10** pan-head screws, snug. They cut their own thread.
    - Press the foot ring into its dovetail groove.
11. **The hanging loop.**
    - Cut 40 cm of paracord or other strong cord.
    - Thread it through the plate's pocket, round the cord bar.
    - Tie the ends together with a double overhand knot, then melt the cut ends.
    - Tuck the loop into the pocket when the stick is on the ground.

---

## 8. First power-up and setup

1. **Switch on one stick,** standing or lying still. It measures its gyro in the first half second.
   - It glows dim cyan, and for about 2 s it looks for another stick.
   - Finding none, it becomes the **hub** and starts the Wi-Fi.
   - Then switch on the other stick, which joins the hub.
   - Any stick can be the hub: the first one switched on is.
2. **On your phone:**
   1. Go to Settings → Wi-Fi and join **LightSticks** (password **ninja1234**).
   2. The iPhone will say "No Internet Connection". That's expected, so stay joined.
   3. In Safari, open **192.168.4.1**.
   4. Tap Share → **Add to Home Screen**, for one-tap access next time.
3. **Check the sticks.**
   - Each stick has a card showing its state and its battery.
   - Tap **Find** to flash that stick white, so you know which is "Stick 1" and which is "Stick 2". Put a sticker on each.
4. **Calibrate the level (once):**
   1. Stand both sticks on a hard, level floor. Check the floor with a spirit level or a phone level app.
   2. When they're still, open **Setup** and tap **Calibrate level**.
   3. Each stick blinks **green** when it's done, or **red** if it was moving: try again.
   - This stores each stick's own "straight up". From then on it checks it stands within 4° of level before it lights.
5. **Tune the rig** the first time you hang the sticks there ([10](#on-the-rig)).

---

## 9. Using it

### A drill

1. On the phone page, pick the **age** (6–8, 9–14 or adults) and the number of **hits** (5, 10 or 20). Tap **Start**.
2. **Orange pulses** for 3 s: get ready.
3. A random stick lights **bright cyan**.
   - The tube drains from the top as the time runs out. The time allowed is 4 s for ages 6–8, 3 s for 9–14 and 2 s for adults.
   - **Hit it:** it flashes green, and the time shows on the phone.
   - **Too slow:** it blinks red, and that counts as a miss.
4. After a random pause, the next stick lights.
   - It never picks the same stick twice in a row while the other one is ready.
   - On the ground, someone has to stand the hit stick back up, because only standing sticks get picked. If none is ready, the page says "Waiting: stand a stick up".
5. **At the end,** the sticks pulse green. The page shows the last, average and best times, the misses, and every hit.

Tap **Stop** at any time. You can start a new drill straight away.

### What the lights mean

- **Crown breathing slowly in cyan:** on and ready.
- **Bright cyan, draining from the top:** hit me!
- **Dim cyan crown only:** a drill is running, and it's waiting its turn.
- **Green flash:** hit. **Red blink:** miss.
- **Orange pulses:** the countdown.
- **White flashes:** someone tapped Find.
- **Fast amber blinking:** it's knocked over or lying down, so stand it up. If it fell while it wasn't lit, it doesn't count.
- **Slow amber blinking:** it's standing but leaning more than 4°. Press the pad flat, or move it.
- **One amber blip every 4 s:** it's been lying still for 30 s with no drill running, for example while it charges.
- **Magenta blinking:** the motion sensor isn't answering. Check its 4 wires.
- **One red LED flash every 4 s:** the battery is low. The stick drops out of drills, so charge it.

### Battery and charging

- **Switch it off after use.** Even dark, the 105 LEDs draw about 60 mA, which flattens the cell in a day or two.
- **To charge:**
  1. Lay the stick down and switch it **on**.
  2. Plug any USB-C charger into the bottom plate.
  3. It charges at about 0.37 A, and the stick uses some of that while it's on. A flat cell takes about **10–12 hours**, so charge it overnight.
- The phone page shows each stick's battery %.
- **Low battery:**
  - Below 3.5 V, the LEDs go dark and the stick drops out of drills.
  - Below 3.3 V, it goes to sleep. Switch it off, charge it, and switch it on again.
- **The hub:** if you switch the hub off, the other stick takes over within about 8 s. Rejoin the LightSticks Wi-Fi if your phone has wandered back to your home network.

---

## 10. Grass and the rig

### Firm ground

Floors, decks, patios, packed dirt and firm EVA puzzle mats all work. The foot ring is all it needs.

### On grass

![Light Stick on its grass pad, pinned with three landscape staples](images/stick_grass.png)

Straight on grass it isn't reliable:
- the 57 mm foot sinks unevenly into soft turf and leans
- a 3° lean takes a quarter off its 11.7° tipping margin
- outdoor gusts often beat the 31 km/h that blows it over

**The pad fixes all three:**
- **Flat and pinned.** It's a 156 mm black PETG hex, 5 mm thick. Three 6 in landscape staples go through slots at its corners and sit flush in grooves, so nothing sticks up to trip on.
- **It clicks into place.** The foot ring drops over a 0.8 mm centring disc, and the sealed washer pulls on the 3 magnets in the plate.
- **Wind:** it now takes about 44 km/h (27 mph) to blow it off, or about 41 on a 3° slope.
- **Still easy to hit:** knocking it off takes about 0.09 N·s instead of 0.07, which is still a light tap. The magnets let go within a few millimetres of lift, and then it falls exactly as it does on the ground.

**Setting out:**
1. Pick the flattest spot you can, and stamp the grass down.
2. Lay the pad on it, and push a staple through each corner slot until its top sits in the groove. On hard ground, tap them in with a rubber mallet or a shoe.
3. Stand the stick on the centring disc. It clicks down onto the magnets.
4. To pack up, lever the staples out with a screwdriver under the top.

**Other surfaces:**
- **Soft mats and sand:** lay the pad down loose, with no staples. It spreads the load, so the stick stands level.
- **A windy patio or deck:** lay the pad down loose. The stick lets go of the magnets before the wider pad can lift.

**Outdoors:**
- **Dry only.** The strips are IP30 and the USB port is open. Dew counts as wet.
- **Light:** bright sun washes out the glow, so shade, overcast days and dusk work best.

### Magnet test (no scale needed)

Do this before you glue the magnets in.
1. Stand the stick on its pad. You should feel it click down.
2. **Push test.** Push the crown sideways slowly with one finger. It should resist for a moment, then let go and fall. If it slides off with no click, check that the washer passed the magnet test.
3. **Slap test.** Have your **youngest** slap it the way they would in a drill, 5 times. It should fall every time.
   - If it doesn't, take the plate off and leave out the **lone magnet** (the one opposite the other two). With 2 magnets it still takes about 37 km/h of wind.
4. **Glue them.** When you're happy, put a drop of thin CA on each magnet, and screw the plate back on.

### On the rig

1. **Where:** use a fixed bar or the frame's top beam, not a bar that swings or that kids land on. Hang **both sticks on the same bar**, at least 60 cm apart, so they can veto the bar moving.
2. **How:**
   - Wrap your strap tight round the bar, so it can't slide.
   - Clip your carabiner into the strap and into the stick's cord loop.
   - Aim for the bottom plate to hang **10–15 cm below the bar**. Shorter is steadier. A much longer hang still works, but swings more slowly.
3. **Tune it** with the phone page (Setup → Rig tuning) on the first day:
   1. Tap **Record quiet (60 s)**. Let kids use the rig for a minute **without touching the sticks**.
   2. Tap **Record slaps**. Give each stick 5 real slaps, the way your youngest would.
   3. Tap **Use … deg/s**. It sets the threshold halfway between the shaking and the weakest slap, for both sticks.
   - **"The slaps were no bigger than the shaking":** hang the sticks from a steadier part of the rig.
   - **Use the age setting again** goes back to the age thresholds.
4. **If kids might grab and hang on a stick,** add a breakaway lanyard clip to the loop, so it pops off first.

---

## 11. Troubleshooting

- **Nothing lights:**
  - Check the rocker and the battery leads.
  - Plug in USB: if it lights then, the cell is flat or its protection board has tripped. Charging resets it.
- **One strip is dark:** check its `DIN` wire and its 330 Ω resistor, and that you soldered to the **input** end.
- **Magenta blinking:** the GY-521 isn't answering. Check `SDA` to `D4`, `SCL` to `D5`, `VCC` to `3V3`, and `GND`.
- **It says "Hanging" while it's standing, or calibration blinks red every time:** the GY-521 is upside down. Stick it chips-up on the shelf.
- **It won't light on the ground ("Leaning"):** it's more than 4° off level. Press the pad flat, or recalibrate on a level floor.
- **On grass it falls in a light breeze:** the washer isn't magnetic, or it's in the wrong pad (`pad_thin` for washers thinner than a penny). Redo the [penny test](#3-check-the-parts-when-they-arrive).
- **On the rig, it counts hits nobody made:**
  - Hang it from a steadier bar, and keep the hang short.
  - Redo the rig tuning, with both sticks on the same bar.
- **On the rig, light slaps don't count:** run the rig tuning, with the youngest doing the slaps.
- **The phone page won't load:**
  - Make sure the phone is on LightSticks, and use `192.168.4.1`, not a search.
  - Switch the sticks off and on, the hub first.
- **A stick shows "Off or out of range":**
  - Check that its antenna is clicked onto the XIAO.
  - Switch it off and on. The sticks reach about 30 m outdoors.
- **The upload fails:** use the **B** button ([6](#6-flashing-the-firmware)), and a data cable.

---

## 12. Reference: dimensions and sturdiness

![X-ray: PVC spine with the spacer and 18650 inside, the XIAO, motion sensor and rocker in the base](images/stick_xray.png)

### Key dimensions

- **Overall:** 300 mm tall. The hex is 60 across the flats and 68 across the corners.
- **PVC spine:** ¾ in Sch 40 (Ø26.7 × 20.9), 242 long, from z 30 to 272. Its bottom sits on the socket floor.
- **Cross screw:** M3 × 35 at z 37, through the base and the pipe. The battery rests on it.
- **Battery space:** z 39.5–111.5 inside the pipe (72 mm). The spacer runs from z 113 to 257.
- **Strips:**
  - They run from z 47 to 290. The last 18 mm sit on the crown's spine.
  - They are centred at 90°, 210° and 330°, measured from the screw axis (0°).
  - The 3.6 mm wire channels below them are at r 16.4.
- **Tubes:** Ø44 / Ø39, 112.5 long.
  - The lower tube runs from z 44.5 (in the base groove) to 157 (in the joint groove).
  - The upper tube runs from z 163 to 275.5 (under the crown band).
- **LED to diffuser:** a 4.1 mm gap, then a 2.5 mm wall.
- **Bay:** Ø53 × 23.5 under the base:
  - the XIAO stands at y −18, USB-C down
  - the rocker is at y +17.5, recessed 4 mm
  - the GY-521 sits on the cord-pocket roof at z 18
- **Foot ring:** Ø57 outside. It tips about its edge at r 28.5.
- **Magnets:** 3 × Ø10 × 3 at r 18. They sit at 35°, 180° and 325° from the screw axis, clear of the XIAO, the rocker and the screws. Their faces are 2.4 mm above the floor.
- **Grass pad:** a hex, 156 across the flats and 5 mm thick.
  - The centring disc is Ø47 and 0.8 mm high, which clears the plate's screw heads.
  - The washer pocket is Ø51.6. Its top is 0.6 mm under the pad's surface, so the gap from the magnets to the washer is 3 mm.
  - The pocket is 2.4 mm deep in `pad.stl` and 1.6 mm deep in `pad_thin.stl`.
  - The staple slots are at r 70, with holes 25.4 mm apart.
- **Rig:** a 1.6 in (41 mm) bar. The plate hangs about 135 mm below it, and the stick swings at 0.93 Hz.

### Sturdiness

- **Falls:** it lands at about 2.5 m/s on the TPU crown, with about 0.4 J, like dropping it from 11 cm. The crown band (Ø50) and the hex base hold the Ø44 tube 3–8 mm off a flat floor.
- **Stepped on:** the joint ring halfway up carries the load straight to the PVC spine.
  - A 40 kg child standing on a lying stick puts about 25 MPa in the PVC, which yields at about 45.
  - The 2.5 mm PETG tube wall sees about 32 MPa (PETG yields at about 50). It bends 2.7 mm, which is less than the 4 mm gap to the LEDs.
  - An adult may crack a tube. Tubes are cheap to reprint.
- **Hanging:** the plate's cord bar and its 3 screws take a hard yank (about 300 N).
- **Magnets:** they're glued into the plate, under the screwed-on base, where no one can reach them. Keep the loose ones away from small children: **swallowing two or more can be fatal.**

---

## 13. Changing the design

Everything is parametric in `stick/stick.scad` (OpenSCAD 2021.01 or newer). All parts are modelled in their assembled, standing position. `print_orient=true` gives the print pose. The rig kit is in bar coordinates.

```sh
python3 tools/build_stick.py   # print STLs to stick/stl/print, viewer meshes to stick/mesh
python3 tools/check_stick.py   # interference (standing and hung), mass, CG, tipping and swing numbers
```

The check passes when it reports "none unexpected". The M3 screws in the base bosses show as expected, because they cut their own thread.

- **Make it taller:** raise `PVC_Z[1]`, `STRIP_Z[1]`, `TUBE_L`, the joint and the crown together. Each 7 mm adds one LED per strip, and `LEDS_PER_STRIP` in `config.h` must match. Taller tips more easily, because the centre of gravity rises.
- **Make it steadier:** print the base at 100 % (+50 g low down). That lowers the centre of gravity about 13 mm, and raises the wind limit to about 33 km/h.
- **A different washer:** set `WASH` (outside diameter, hole, thickness) and the pocket depths in `POCKET`, then rebuild. The pocket's top stays 0.6 mm under the surface, so the pause stays at 4.4 mm.
- **The wind numbers** assume about 1.5 N of pull per magnet across the 3 mm gap (`MAG_F` in `tools/check_stick.py`). That's an estimate. The [magnet test](#magnet-test-no-scale-needed) checks what matters: it holds in a breeze, and your youngest can still knock it off.
