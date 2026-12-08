# Light Stick v3: plug together, no soldering

A Tron light stick for kids aged about 6–14, for the ninja rig, the ground and grass. It works like the v2 stick:
- **On the ground,** a slap knocks it over.
- **On the rig,** it hangs from a cord, and a slap sets it swinging.

A motion sensor in the base feels that, and the stick counts the hit.

What's new in v3 is **how it's built.** There's no soldering iron. Every part is a finished product that plugs in, screws down or clicks into place, and nothing gets cut, so the parts stay returnable until you know it works.

![Light Stick v3: standing with a cyan target, and hung from a bar with a purple one](images/stick3_ground_rig.jpg)

- **Size:** 21.75 cm tall. A Ø84 glowing tube sits on a hex base 88 mm across the flats.
- **Light:** 144 LEDs. One uncut 1 m strip (144/m) winds 5.7 times round a printed core, clipped into a spiral channel.
- **The glow:** the clear tube sits 9.8 mm out from the LEDs, with a parchment-paper liner, so it glows as a band of light, not a row of dots ([why](#the-glow)).
- **Brain:** an [Adafruit Sparkle Motion](https://www.adafruit.com/product/6100), an ESP32 board made for LED strips. The strip's wires go into its screw terminals, and its built-in level shifter gives the strip a proper 5 V signal.
- **Sensor:** an [Adafruit MPU-6050](https://www.adafruit.com/product/3886) that plugs into the board with a STEMMA QT cable.
- **Power:** an Anker 321 power bank (5000 mAh), standing inside the core. A USB cable with an on/off switch runs from it to the board. That's about **13 hours** switched on and idle, or about **3.5 hours** of drills.
- **Weight:** about 540 g. It tips past 16°, so a light slap knocks it over, but a steady wind needs 38 km/h (24 mph) to do it.
- **On grass:** it stands on the v2 grass pad. 3 magnets in its base hold it down in wind up to about 52 km/h.
- **On the rig:** it hangs upside down from a cord loop and a carabiner, under any bar, monkey bars included.
- **Phone:** the same phone page and drills as v2. The sticks make their own Wi-Fi, so no app and no internet are needed.

**What to buy:** [SHOPPING.md](SHOPPING.md), or the tick-off page [shopping.html](shopping.html).

**3D viewer:** open `index.html` through a local web server. Run `python3 -m http.server` in `reaction-pod`, then visit `localhost:8000/stick3/`. It shows:
- the real CAD, on the ground, on grass or hung from a bar
- the light patterns from the firmware: idle, countdown, target, hit
- an X-ray view and a laid-out kit view

## Contents

1. [The build at a glance](#1-the-build-at-a-glance)
2. [Bench test, the day the parts arrive](#2-bench-test-the-day-the-parts-arrive)
3. [Printing on the Adventurer 5M](#3-printing-on-the-adventurer-5m)
4. [Where everything sits](#4-where-everything-sits)
5. [Wiring: no soldering](#5-wiring-no-soldering)
6. [Assembly](#6-assembly)
7. [First power-up and setup](#7-first-power-up-and-setup)
8. [Using it](#8-using-it)
9. [Ground, grass and the rig](#9-ground-grass-and-the-rig)
10. [The glow](#the-glow)
11. [Troubleshooting](#11-troubleshooting)
12. [Things I couldn't check from here](#12-things-i-couldnt-check-from-here)
13. [Reference](#13-reference)
14. [Changing the design](#14-changing-the-design)

---

## 1. The build at a glance

1. **Order the parts** ([SHOPPING.md](SHOPPING.md)). Adafruit only takes back **unopened** items, so plan to open one board and one sensor first and keep the second set sealed.
2. **While you wait:**
   - Install the Arduino IDE ([2](#2-bench-test-the-day-the-parts-arrive)) and the slicer.
   - Print the **3 test pieces** ([3](#3-printing-on-the-adventurer-5m)). They take about an hour each.
3. **Bench test** one set on the table, about 20 minutes ([2](#2-bench-test-the-day-the-parts-arrive)). Everything just plugs together.
4. **Glow and fit tests:** clip the strip into the clip test, put the glow test over it and switch on. If you like the glow and the crown clicks onto the lock test, print the real parts.
5. **Print** the 6 parts for each stick ([3](#3-printing-on-the-adventurer-5m)). The body and the diffuser are the long prints, so run them overnight.
6. **Assemble** ([6](#6-assembly)). Expect about an hour for the first stick.
7. **Set up** with your phone ([7](#7-first-power-up-and-setup)).

**Tools:** a small flat screwdriver for the screw terminals, a Phillips screwdriver for 3 × M3 screws, scissors and side cutters for zip ties. That's all.

---

## 2. Bench test, the day the parts arrive

Open **one** Sparkle Motion and **one** sensor. Test them with one strip and one power bank before you print anything big. If anything fails, the sealed set and the Amazon parts can still go back.

### Set up the Arduino IDE (once)

1. Install the [Arduino IDE 2](https://www.arduino.cc/en/software).
2. **Boards Manager:** install **"esp32 by Espressif Systems"**, version **3.x**.
   - If it isn't listed, open File → Preferences. Under "Additional boards manager URLs", add `https://espressif.github.io/arduino-esp32/package_esp32_index.json`, then look again.
3. **Library Manager:** install **"Adafruit NeoPixel"**.
4. **Board:** Tools → Board → esp32 → **Adafruit Sparkle Motion**. If your list doesn't have it, **ESP32 Dev Module** works too.

### Before you plug anything in

- **Set the board's power switch to 5V.** The Sparkle Motion has a small slide switch that picks what voltage its USB-C port asks a charger for: 5, 12 or 20 V. The strip only takes 5 V. Set it to **5V** before the board goes near any charger, and leave it there.
- **Power it from the power bank's USB-A port only,** through the switch cable and the USB-A to USB-C cable. A USB-A port can only ever give 5 V.
- Your computer's USB port is fine for uploading.

### Wire the bench set

![Wiring: strip, sensor and power](images/section.png)

1. **Strip:**
   1. Unroll it on the table, LEDs up. Leave the backing on.
   2. Find its **input** end: the small arrows on the strip point away from it. Its plug there is a 3-pin JST SM, with a spare red and a spare white wire beside it.
   3. Click a **JST SM pigtail** into that plug.
   4. Put the pigtail's 3 bare ends into the board's screw terminals, then tighten each screw until the wire won't pull out:
      - **red → `+`** (5V)
      - **green → `21`**
      - **white → `GND`**
   5. **Tape over the bare ends of the strip's spare red and white wires,** each one on its own, so they can't touch anything.
2. **Sensor:** plug the STEMMA QT cable into the sensor and into the board's STEMMA QT socket. It only goes in one way.
3. **Power:**
   1. Plug the **switch cable** (a USB-A extension with an on/off button) into the power bank's **USB-A** port.
   2. Plug the **USB-A to USB-C cable** into the switch cable's socket, and its USB-C end into the board.
   3. Leave it switched **off** for now.

### Run the bench test

1. Plug the board into your computer with a USB-C cable instead of the bank (unplug the bank side first). Pick the port that appears.
2. Open [`firmware/BenchTest/BenchTest.ino`](firmware/BenchTest/BenchTest.ino) and click **Upload**.
   - **If no port appears or the upload fails:** hold the board's **Boot** button while you plug it in, let go, and upload again.
3. Open Tools → **Serial Monitor** at **115200** baud. Press the board's **Reset** button to restart the test.
4. It checks, printing **PASS** or **FAIL** for each step:
   1. **Sensor:** it finds the MPU-6050 on the STEMMA QT port.
   2. **LEDs:** every LED lights red, then green, then blue, then white. Then one dot runs from the input end to the far end. **Look for a dead LED or a wrong colour,** and check the dot reaches the very last LED.
   3. **Live:** the strip shows a cyan bar. Tip the sensor board and the bar turns amber and shrinks. Tap the table next to the sensor and the strip flashes green. Press **Boot** and it flashes white.
5. **Now on the power bank:** unplug the computer, plug the board back into the switch cable chain and press the switch **on**. The test starts again from the bank. Then check:
   - **The bank starts by itself** when you press the switch on, without pressing the bank's own button. Try it 3 times: off, wait 30 s, on.
   - **It stays on.** Leave it running for 5 minutes. Some power banks turn themselves off when a device draws little current. This stick draws about 0.2 A even when idle, which should keep the bank awake, but check.
   - If either fails, see [Troubleshooting](#11-troubleshooting).
6. **Passed?** Open the second set and test it the same way.

### Load the real firmware

1. Open [`firmware/LightStick3/LightStick3.ino`](firmware/LightStick3/LightStick3.ino). The other files in that folder open with it.
2. Same board and port. Click **Upload**.
3. Do both boards. Every stick runs the **same** firmware: each takes its ID from its own chip.

**Settings you might change** are in [`config.h`](firmware/LightStick3/config.h):
- `WIFI_SSID` and `WIFI_PASS`: the sticks' Wi-Fi name and password, "LightSticks" and "ninja1234". The password needs 8 characters or more.
- `LED_MAX_MA`: the strip's current cap, 1.5 A. The bank gives 2.4 A.
- `DEFAULT_AGE`, `DEFAULT_HITS` and `DEFAULT_COLOR`: what the phone page starts with.

The detection and the light patterns have their own tests that run on a computer ([`firmware/test/README.md`](firmware/test/README.md)).

---

## 3. Printing on the Adventurer 5M

The ready-to-print files are in [`stl/print/`](stl/print), already turned to their print orientation. All of them fit the 220 × 220 bed. The stock 0.4 mm nozzle prints everything, with **no supports**.

### First, the 3 test pieces

Print these before the long parts. Each takes about an hour.

- **`clip_test.stl`**, black PETG: a 30 mm slice of the core with its spiral channel.
  - Press a few cm of the strip into the channel, LEDs out, backing left on. Push the strip's lower edge into the groove under the channel first, then press the upper edge in under the ledge. It should click in and stay without glue.
  - **Too tight to click in?** Print the body with horizontal expansion at -0.05 mm. **Loose?** Tell me and I'll narrow the channel.
- **`glow_test.stl`**, clear PETG: a 30 mm slice of the diffuser that drops over the clip test.
  - Run the bench test with the strip clipped in and the glow test over it. In a dim room you should see a glowing band, not a row of separate dots.
  - Then roll a strip of parchment paper inside it and look again. That's what the real stick will look like.
- **`lock_test.stl`**, black PETG: the top of the core with the twist lock.
  - Put the real crown on it later, or just check that the slots are clean and open.

### Print settings

- **PETG:** 240 °C nozzle, 70 °C bed, 0.2 mm layers, a glue stick on the plate.
- **Black parts:** 3 walls, 20 % gyroid, unless listed otherwise.
- **Clear parts:** print them at **100 % infill** or as solid walls, so no infill pattern shows through. Printed clear PETG comes out **frosted**, not glass-clear, which is what you want here. For even more frosting, print the diffuser a little cooler (230 °C) with the part fan up. Cooler, faster printing makes it more milky ([makers' notes](https://makerworld.com/en/models/1965637-photography-led-light-diffuser)).
- **TPU 95A:** 20–25 mm/s, retraction short or off.

### The parts (for one stick; print two of each)

- **Body** (`body.stl`), black PETG, upright. 88 × 100 × 195 mm, about 97 g. The base shell and the core in one piece, with the spiral channel, the anti-turn ribs and the twist-lock slots. The longest print.
- **Dish** (`dish.stl`), black PETG, floor down, **100 % infill.** 88 × 100 × 29 mm, about 58 g. The stick hangs from its cord bar, so it should be solid.
- **Diffuser** (`diffuser.stl`), clear PETG, upright, **5 walls** so it's solid (2 mm). Ø84 × 157 mm, about 103 g.
- **Crown** (`crown.stl`), clear PETG, cap down, 100 %. Ø88 × 13 mm, about 46 g.
- **Keeper** (`keeper.stl`), black PETG, ring down. About 8 g. It holds the power bank down when the stick falls or hangs.
- **Foot ring** (`foot.stl`), TPU 95A, flat. About 2 g. The same as v2.
- **Grass pad** (`pad.stl`), black PETG: the v2 pad, unchanged. If you already printed v2 pads, they fit.

**Filament for two sticks:** about 330 g of black PETG (plus 120 g for two grass pads), about 300 g of clear PETG, and a few grams of TPU. Add about 60 g for the test pieces.

---

## 4. Where everything sits

Nothing inside floats. Each part has its own seat and is held in place, because the stick gets knocked over and hung upside down.

![The dish from above, with each part over its seat](images/seats.png)

- **Sparkle Motion board:** 4 corner posts hold it 26 mm up from the dish floor. An L-shaped wall at each corner locates it. A sloped lip at each corner snaps over the board's edge when you push it down.
- **Motion sensor:** a 1 mm pocket on its own shelf, chip up. A zip tie runs through a tunnel under the shelf and over the sensor.
- **On/off switch:** the switch box on the USB extension sits on a shelf right behind a window in the body, so you press it through the window. A zip tie runs under the shelf and over the box.
- **USB joint** (where the switch cable meets the USB-A to USB-C cable): it lies in a cradle, held by a zip tie through the cradle.
- **Power bank:** stands in the core, on a 3 mm ledge, ports up. Two ribs stop it turning, and the keeper above it stops it lifting.
- **LED strip:** clipped into the spiral channel on the outside of the core. Its input wires go in through a slot at the bottom of the spiral, and its far end tucks into a slot at the top.
- **Crown:** a twist lock with 3 pins. Push it down and turn it clockwise until it clicks.
- **Magnets:** pressed into 3 pockets in the dish floor, with 0.4 mm of plastic under each.
- **The dish:** 3 × M3 screws up into the body.

The cutaway at the top of section 2 shows the same seats from the side: the left half cuts through two of the board's posts, and the right half through the switch and the sensor.

---

## 5. Wiring: no soldering

It's the bench-test wiring, inside the stick:

- **Strip → board:** the JST SM pigtail clicks into the strip's input plug. Its wires go into the screw terminals: **red → `+`, green → `21`, white → `GND`**. The strip's spare red and white wires stay taped off.
- **Sensor → board:** the STEMMA QT cable.
- **Power:** power bank USB-A → switch cable → USB joint → USB-A to USB-C cable → board.
  - **The board's power switch stays on 5V.**
  - **Only the bank's USB-A port.** Never plug a USB-C charger straight into the board while the strip is connected, unless you've checked the switch says 5V.

The strip draws at most 1.5 A (set in firmware), and the bank's USB-A port gives 2.4 A.

---

## 6. Assembly

![The X-ray view: the power bank in the core, the board, sensor and switch in the base](images/stick3_xray.jpg)

1. **Magnets.** Press the 3 magnets into the dish floor pockets from above, all the **same way up**. Check each one with another magnet before you press it in, so all 3 pull the grass pad's washer, not push it. A drop of super glue holds them for good.
2. **Strip onto the core.**
   1. Feed the strip's input plug and its spare wires in through the **slot at the bottom of the spiral**, from outside to inside the core. Pull them down through the core and out of the bottom of the body.
   2. Clip the strip into the channel, turn by turn, LEDs facing out, **backing left on**. It's the same click as the clip test: the lower edge into the groove first, then the upper edge under the ledge.
   3. Keep it snug as you go. At the top, tuck the strip's far end and its plug into the **top slot**.
3. **Fill the dish.**
   1. **Board:** turn it so its **USB-C socket faces the cradle** (the side between the two screw holes). Press it down onto the 4 corner posts until all 4 lips click over its edges.
   2. **Sensor:** chip up, into its pocket. Thread a small zip tie through the tunnel under the shelf, over the sensor, and pull it snug. Don't crush it.
   3. **Switch cable:** lay the switch box on its shelf with its **button facing out** through where the window will be. Zip-tie it.
   4. **USB joint:** push the USB-A to USB-C cable's A plug into the switch cable's socket. Lay the joint in the cradle and zip-tie it. Plug the USB-C end into the board.
   5. **Sensor cable:** plug the STEMMA QT cable into the sensor and the board.
   6. Tuck the cables neatly round the posts. Leave the switch cable's **USB-A plug end** free: it goes up into the core.
4. **Connect the strip.** Click the pigtail onto the strip's input plug, and put its wires into the terminals (red `+`, green `21`, white `GND`). Tug each wire. Tape the spare wires.
5. **Close the base.**
   1. Feed the switch cable's USB-A plug up through the core.
   2. Lower the body onto the dish, with the **window over the switch**. The dish's lip locates it.
   3. Fix it with **3 × M3 × 10** pan-head screws from underneath.
   4. Press the TPU foot ring into its groove under the dish.
6. **Test before you close the top.** Plug the switch cable into the bank on the table, press the switch, and check the spiral lights. Switch off.
7. **Load the power bank.**
   1. Plug the switch cable into the bank's USB-A port.
   2. Lower the bank into the core, **ports up**, between the ribs, with the cable down its flat side. It sits on the ledge.
   3. Drop the keeper in on top, its legs down beside the bank.
8. **Diffuser.**
   1. Cut a sheet of parchment (baking) paper **150 × 260 mm**.
   2. Roll it and slide it inside the diffuser. It springs open against the wall.
   3. Slide the diffuser down over the core into its seat in the shoulder.
9. **Crown.** Line up its 3 pins with the slot openings, push down, and **turn clockwise** about 25° until it clicks.

**Charging:**
1. Switch the stick off.
2. Turn the crown anticlockwise and lift it off, then lift out the keeper.
3. Plug a phone charger into the bank's charging port. Its own lights show the charge.
4. Put the keeper and crown back when it's full.

The bank's own lights show how full it is. The phone page doesn't show a battery level for v3.

---

## 7. First power-up and setup

1. **Switch on one stick,** standing or lying still. It measures its gyro in the first half second.
   - The top turn of the spiral breathes a dim cyan.
   - For about 2 s it looks for another stick. Finding none, it becomes the **hub** and starts the Wi-Fi.
   - Then switch on the other stick, which joins the hub. Any stick can be the hub: whichever is switched on first.
2. **On your phone:**
   1. Go to Settings → Wi-Fi and join **LightSticks** (password **ninja1234**).
   2. The iPhone will say "No Internet Connection". That's expected, so stay joined.
   3. In Safari, open **192.168.4.1**.
   4. Tap Share → **Add to Home Screen**, for one-tap access next time.
3. **Check the sticks.** Each one has a card on the page. Tap **Find** to flash that stick white, so you know which is "Stick 1". Put a sticker on each.
4. **Calibrate the level (once):** stand both sticks on a hard, level floor. When they're still, open **Setup** and tap **Calibrate level**. Each stick blinks **green** when done, or **red** if it was moving: try again.
5. **Tune the rig** the first time you hang the sticks there ([9](#on-the-rig)).

---

## 8. Using it

### A drill

1. On the phone page, pick the **age** (6–8, 9–14 or adults), the number of **hits** (5, 10 or 20) and the **target colour**. Tap **Start**.
2. **The countdown:** 3, 2, 1 in orange. The whole spiral, then the lower two thirds, then the lower third.
3. **A random stick lights** in the target colour.
   - The spiral drains from the top as the time runs out. The top turn stays lit to the end.
   - The time allowed is 4 s for ages 6–8, 3 s for 9–14 and 2 s for adults.
   - **Hit it:** the whole spiral flashes green, and the time shows on the phone.
   - **Too slow:** it blinks red, and that's a miss.
4. After a random pause, the next stick lights. On the ground, someone stands the hit stick back up: only standing sticks get picked.
5. **At the end,** the sticks pulse green. The page shows the last, average and best times, the misses and every hit.

### The colours

Pick on the phone page: **cyan, blue, purple, pink, white** or **mix**. Mix picks a new colour each time and never the same one twice in a row. None of them looks like hit green, miss red or countdown orange.

### What the lights mean

- **Top turn breathing slowly in dim cyan:** on and ready.
- **Top turn steady and dim:** a drill is running, and it's waiting its turn.
- **The spiral lit, draining from the top:** hit me!
- **Green flash:** hit. **Red blinks:** miss.
- **Orange:** the countdown.
- **White flashes:** someone tapped Find.
- **Amber blinking:** it's lying down, so stand it up. After 30 s lying still it drops to one amber blip every 4 s.
- **Slow amber blinking while standing:** it's leaning more than 4°. Press the pad flat or move it.
- **Magenta blinking:** the motion sensor isn't answering. Check the STEMMA QT cable at both ends.

**Switch it off after use.** Even dark, the 144 LEDs and the board draw about 0.2 A.

---

## 9. Ground, grass and the rig

### On the ground

It stands on its TPU foot ring, with no stake.
- **A hit:** it tilts past 30°. It can't come back from there, because it already tips past 16°. The time is taken from when it **starts** to tip.
- **A light slap is enough:** about 0.09 N·s at two-thirds height. That's a hand moving about 0.3 m/s.
- **Wind:** a steady 38 km/h (24 mph) blows it over on bare ground. If it falls when it isn't lit, it blinks amber and doesn't count.

### On grass

It stands on the v2 grass pad, pinned with 3 landscape staples. A steel washer sealed in the pad pulls on the 3 magnets in the dish.
- It holds against about **52 km/h** (32 mph) of wind, or 49 km/h facing downhill on a 3° slope. N52 magnets raise that to about 57 km/h.
- A slap still knocks it straight off the pad.
- Pad, washer and staples: see the [v2 guide](../stick/README.md#10-grass-and-the-rig).

### On the rig

**It hangs upside down, base up and crown down, from a cord.** Don't strap it to the bar, and don't stand it on top of one: it has to be free to swing, because a slap is detected as a sudden jump in how fast it swings.

1. **Cord:** tie a loop of paracord through the **cord bar** in the bottom of the dish (the pocket in the middle of the base).
2. **Carabiner:** clip it to the loop.
3. **Strap:** wrap a strap round the bar and clip the carabiner to it.
4. **Keep the hang short:** 10–15 cm of cord. The crown then hangs about 35 cm under the bar.

**Monkey bars work.** Hang it from a rung or from the side rail. Pick a spot kids reach past, not a rung they grab, so their hands don't shake its strap. The firmware ignores most bar movement anyway:
- **The cord filters the shaking.** A cord can't push, so a bar that bounces up and down doesn't rock the stick. It swings at about 1 Hz, so a frame rattling at 3–10 Hz moves it 10–100 times less than it moves the bar.
- **It looks for a sudden change,** not just motion. A smooth swing cancels out, so a stick that's already swinging can still be hit.
- **The other stick vetoes the bar.** If both sticks see a jump at the same moment, it was the bar, not a hand. So **hang both sticks on the same bar.**
- **Tune it on your rig** with the phone page: Setup → **Record quiet** (60 s of kids using the rig), then **Record slaps**. It suggests a threshold halfway between.

The stick knows which way up it is from gravity. Upright means ground mode, upside down means rig mode. Everything inside is held in place for hanging: the board snaps on, the bank is held down by the keeper, and the crown locks.

The detection is the v2 stick's, unchanged and tested. For the details, see the [v2 guide, section 2](../stick/README.md#2-how-it-detects-a-hit).

---

## The glow

You'll see a glow, not lights behind a clear cover. Three things make that happen:

1. **Distance does most of the work.** The diffuser is **9.8 mm** in front of the LEDs.
   - Each LED's light spreads out over that gap and overlaps its neighbours before it reaches the plastic.
   - Makers find that about 9 mm of air hides the dots, and that the gap matters more than the material ([hackaday](https://hackaday.io/project/20121/log/59085), [Adafruit's diffusion guide](https://learn.adafruit.com/make-it-glow-neopixel-and-led-diffusion-tips-tricks)).
2. **Printed clear PETG is frosted, not glass.**
   - The layer lines and the boundaries between the lines scatter light. A printed tube is milky, more like frosted glass than clear acrylic.
   - Some brands print foggier than others ([one maker's test](https://forum.bambulab.com/t/led-diffuser-using-transparent-pc/185469/3)).
   - The strip behind it shows as a soft bright band, not a sharp object.
3. **A parchment-paper liner** inside the tube evens it out further.
   - Adafruit's lightsaber kit uses the same trick ([Prop-Maker lightsaber](https://learn.adafruit.com/lightsaber-featherwing)).
   - Cosplay builders use frosted film or polyester batting the same way ([Instructables](https://www.instructables.com/Pimp-Up-Your-Lightsaber-Blade-Daylight-or-Transpar/)).

**Check it with the glow test before the long print** (section 3). If you can still pick out single LEDs:
- add a second layer of parchment paper
- or print the diffuser cooler with more fan, so it comes out milkier

The spiral itself is meant to show: it reads as glowing bands wrapping the tube, like the [3D viewer](index.html) shows.

---

## 11. Troubleshooting

- **Nothing lights:**
  - Is the switch on, and is the bank charged? Press the bank's button to see its lights.
  - Check each USB plug is pushed all the way in, and the board's power switch is on **5V**.
  - Check the 3 terminal screws are tight on the wire, not on the insulation.
- **The bank doesn't start when you press the switch,** but does after you press its own button:
  - Leave the switch on and use the bank's button to start it instead (crown off), or try another USB-A extension switch.
  - Tell me the exact behaviour: there's a firmware fix if it only happens after a long time off.
- **The stick turns itself off after a while:** that's the bank's low-current auto-off. The stick draws about 0.2 A even idle, which should keep most banks awake. Tell me and I'll add a keep-awake pulse to the firmware.
- **Random colours, flicker, or only the first LED works:**
  - The data wire must go to terminal `21`, and `GND` must be connected. Check red, green and white are in the right terminals.
  - Make sure the pigtail is on the strip's **input** end (the arrows point away from it).
- **Magenta blinking:** the sensor isn't answering. Reseat the STEMMA QT cable at both ends.
- **Upload fails or no port appears:** hold **Boot** while you plug in the USB-C cable, then upload again. Try another cable: some only charge.
- **You can see the dots:** add a second layer of parchment paper, or see [The glow](#the-glow).
- **The crown is hard to turn or won't click:** sand the small bumps in the slots lightly, a stroke at a time. **Too loose:** add a turn of tape round the bottom of the crown's inner ring.
- **The strip pops out of the channel somewhere:** push the lower edge back into its groove first, then the upper edge. If one spot keeps popping out, a small dab of hot glue there holds it and peels off later.
- **It counts hits that aren't hits on the rig:** hang it from a more solid bar, shorten the cord, and run the rig tuning on the phone page.

---

## 12. Things I couldn't check from here

Adafruit's site is blocked from where I work, so a few details come from search results and photos. Check these when the parts arrive. Each one has a simple fix.

- **Which edge the board's USB-C socket is on.** The CAD assumes a short (33 mm) edge, pointing at the cradle. If it's on a long edge, use a USB-A to USB-C cable with a **right-angle** C end.
- **The switch box size.** The shelf takes a box up to 16 × 38 × 15 mm. Most inline USB switches are about 12 × 36 × 14.
- **The bank's ports.** The Anker 321 should have its ports on one end. There's about 44 mm above the bank for the plug and the cable to turn down.
- **The strip's width.** BTF's 144/m IP30 strip is 12 mm wide, and the channel is made for that. Check with the clip test.

---

## 13. Reference

**Size and weight:**
- Height 217.5 mm. Base 88 mm across the flats, 100 mm across the corners.
- Diffuser Ø84 × 157 mm, 2 mm wall. Crown Ø88.
- About 540 g, with the centre of gravity 102 mm up.

**The spiral:**
- 144 LEDs in 5.7 turns, about 26 LEDs a turn. The top turn is the "crown ring" in the firmware.
- The LEDs sit at radius 28.6 mm, and the diffuser's inside is at 40 mm.

**Stability (from the CAD masses):**
- Tips past 15.6°. A slap of 0.094 N·s at 200 mm knocks it over.
- Wind to blow it over: 38 km/h bare, 52 km/h on the grass pad.
- On the rig: swings at 1.02 Hz. A 0.1 N·s slap 300 mm under the pivot starts it at about 61°/s. A 0.1 m/s jolt of the bar gives about 24°/s.

**Power:**
- The strip is capped at 1.5 A in firmware, so a lit target runs at about a third of full brightness. That's still bright.
- Idle: about 13 hours on a full bank. Drills (a stick lit half the time): about 3.5 hours.

---

## 14. Changing the design

- **CAD:** [`stick3.scad`](stick3.scad) (OpenSCAD 2021.01 or newer). It uses the grass pad and rig kit from `../stick/stick.scad` and the V from `../cad/pod.scad`.
- **Rebuild the STLs and the viewer's meshes:** `python3 tools/build_stick3.py` (from `reaction-pod`).
- **Check the fits:** `python3 tools/check_stick3.py`. It checks that no parts clash, that the twist lock turns free and then clicks, the print sizes, and the mass, tipping angle, wind and rig swing.
- **Redraw the cutaways:** `python3 tools/section_stick3.py`.
- **Firmware tests:** see [`firmware/test/README.md`](firmware/test/README.md).

![The kit, laid out](images/stick3_kit.jpg)
