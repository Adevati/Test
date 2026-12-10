# Light Stick v3: plug together, no soldering

A Tron light stick for kids aged about 6–14, for the ninja rig, the ground and grass. It's built like a light sabre: a black hex hilt and a glowing blade. It works like the v2 stick:
- **On the ground,** a slap knocks it over.
- **On the rig,** it hangs from a cord, and a slap sets it swinging.

A motion sensor in the base feels that, and the stick counts the hit.

What's new in v3 is **how it's built.** There's no soldering iron. Every part is a finished product that plugs in, screws down or clicks into place, and nothing gets cut, so the parts stay returnable until you know it works.

![Light Stick v3: standing with a cyan target, and hung from a bar with a purple one](images/stick3_ground_rig.jpg)

- **Size:** 37.8 cm (14.9 in) tall.
  - **Blade:** Ø51 mm (2 in) and 21.3 cm (8.4 in) long, natural PETG, printed in one piece with its cap.
  - **Hilt:** a black hex, 80 mm across the flats and 16.5 cm tall with its lid and base.
- **Light:** 144 LEDs. One uncut 1 m strip (144/m) winds 11.6 times round a slim printed core inside the blade, clipped into a spiral channel.
- **The glow:** the blade is natural (undyed) PETG, which prints milky, and it sits 7.7 mm out from the LEDs. You see a soft band of light, not a row of dots ([why](#the-glow)). No liner and no sanding.
- **Brain:** an [Adafruit Sparkle Motion](https://www.adafruit.com/product/6100), an ESP32 board made for LED strips. The strip's wires go into its screw terminals, and its built-in level shifter gives the strip a proper 5 V signal.
- **Sensor:** an [Adafruit MPU-6050](https://www.adafruit.com/product/3886) that plugs into the board with a STEMMA QT cable.
- **Power:** an Anker 321 power bank (5000 mAh), standing in the hilt. A USB cable with an on/off switch runs from it to the board. That's about **14 hours** switched on and idle, or about **3.4 hours** of drills.
- **Charging:** a USB-C socket on the back of the hilt, wired to the bank. Plug in a phone charger. You never open the stick to charge it.
- **Weight:** about 590 g. It tips past 11.5°, so a light slap knocks it over. A steady wind of 28 km/h (18 mph) does too.
- **On grass:** it stands on the v2 grass pad. 3 magnets in its base hold it down in wind up to about 38 km/h (23 mph).
- **On the rig:** it hangs upside down from a cord loop and a carabiner, under any bar, monkey bars included.
- **Phone:** the same phone page and drills as v2. The sticks make their own Wi-Fi, so no app and no internet are needed.

**What to buy:** [SHOPPING.md](SHOPPING.md), or the tick-off page [shopping.html](shopping.html). About $180–205 for two sticks, plus filament, or about $215–235 with the optional charging sockets and grass hold-down.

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
   - Print the **3 test pieces** ([3](#3-printing-on-the-adventurer-5m)). They're small and quick.
3. **Bench test** one set on the table, about 20 minutes ([2](#2-bench-test-the-day-the-parts-arrive)). Everything just plugs together.
4. **Glow and fit tests:** clip a piece of the strip into the clip test, stand the glow test over it and switch on. If you like the glow and the lock test twists on and clicks, print the real parts.
5. **Print** the 6 parts for each stick ([3](#3-printing-on-the-adventurer-5m)). The hilt and the blade are the long prints, so run them overnight.
6. **Assemble** ([6](#6-assembly)). Expect about an hour for the first stick.
7. **Set up** with your phone ([7](#7-first-power-up-and-setup)).

**Tools:** a small flat screwdriver for the screw terminals, a Phillips screwdriver for 6 × M3 screws, side cutters for zip ties, and a wrench or pliers for the charging socket's nut. That's all.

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

1. **Strip:**
   1. Unroll it on the table, LEDs up. Leave the backing on.
   2. Find its **input** end: the small arrows on the strip point away from it. Its plug there is a 3-pin JST SM, with a spare red and a spare white wire beside it.
   3. Click a **JST SM pigtail** into that plug.
   4. Put the pigtail's 3 bare ends into the board's screw terminals, then tighten each screw until the wire won't pull out:
      - **red → `+`** (5V)
      - **green → `21`**
      - **white → `GND`**
   5. **Tape over the bare ends of the strip's spare red and white wires,** each one on its own, so they can't touch anything. The far end of the strip has spare wires too: tape those the same way.
2. **Sensor:** plug the STEMMA QT cable into the sensor and into the board's STEMMA QT socket. It only goes in one way.
3. **Power:**
   1. Plug the **switch cable** (a USB-A extension with an on/off button) into the power bank's **USB-A** port.
   2. Plug the **USB-A to USB-C cable** into the switch cable's socket, and its USB-C end into the board.
   3. Leave it switched **off** for now.
4. **Charging socket:** plug its USB-C plug into the bank's USB-C port, and a phone charger into the socket. The bank's lights should show it charging. Unplug it again.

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
   - **The bank starts by itself** when you press the switch on, without pressing anything on the bank. Try it 3 times: off, wait 30 s, on. This matters more in v3: once it's built in, you can't reach the bank.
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

The ready-to-print files are in [`stl/print/`](stl/print), already turned to their print orientation. All of them fit the 220 × 220 × 220 build volume: the tallest, the core and the blade, are 215 and 213 mm. The stock 0.4 mm nozzle prints everything, with **no supports**.

### First, the 3 test pieces

Print these before the long parts.

- **`clip_test.stl`**, natural PETG: a 30 mm ring of the core with its spiral channel.
  - Press about 10 cm of the strip into the channel, LEDs out, backing left on. Push the strip's lower edge into the groove under the channel first, then press the upper edge in under the ledge. It should click in and stay without glue.
  - **Watch the strip as it bends round the core.** The core is slim (27 mm across under the strip), so the strip bends tightly. It should lie smoothly, with no LED lifting at one end. Run the bench test with it clipped in: every LED should still light.
  - **Too tight to click in?** Print the core with horizontal expansion at -0.05 mm. **Loose?** Tell me and I'll narrow the channel.
- **`glow_test.stl`**, natural PETG: a 40 mm ring of the blade. It stands over the clip test on 3 small tabs, at the real blade's distance from the LEDs.
  - Run the bench test with the strip clipped in and the glow test over it. In a dim room, then in daylight, you should see a glowing band with soft brighter spots, not sharp dots.
  - Want it more even? Print a second glow test in **white** PETG and compare. Use whichever you like for the blade.
- **`lock_test.stl`**, any PETG: the lid's twist-lock collar and the bottom 20 mm of the blade, side by side.
  - Line up the blade ring's slots with the 3 pins, push it down and turn it clockwise (seen from above) about 25°. It should turn freely, then click into place.
  - **Too stiff to click?** Sand the small bumps in the slots lightly, a stroke at a time. **Rattles?** Tell me and I'll tighten it.

### Print settings

- **PETG:** 240 °C nozzle, 70 °C bed, 0.2 mm layers, a glue stick on the plate.
- **Black parts:** 3 walls, 20 % gyroid, unless listed otherwise.
- **Natural parts:**
  - **The blade: 5 walls, so its 2.2 mm wall is solid** and no infill pattern shows through.
  - **Seam:** set it to **Aligned** (or "Back"), so it's one thin line, not spots all over the blade. The blade twists on in one of 3 positions: pick the one that puts the seam at the back.
  - Printing a little cooler (230 °C) with the part fan up makes it milkier, which spreads the light more ([makers' notes](https://makerworld.com/en/models/1965637-photography-led-light-diffuser)).
- **Tall parts:** the core and the blade are tall and narrow. Add a **5 mm brim**, and print them at normal speed or a bit slower.
- **TPU 95A:** 20–25 mm/s, retraction short or off.

### The parts (for one stick; print two of each)

- **Hilt** (`hilt.stl`), black PETG, upright, 3 walls, 20 %. 91 × 80 × 143 mm, about 114 g, roughly 6 hours.
  - A hex shell, open at both ends, with every seat inside: the bank's pillars and end walls, the board's 4 corner seats, the switch shelf, the USB joint's cradle, the charging socket's hole and the screw bosses.
- **Dish** (`dish.stl`), black PETG, floor down, **100 % infill.** 91 × 80 × 17 mm, about 32 g. The bottom, with the sensor deck, 3 magnet pockets and the cord bar. The stick hangs from that bar, so it should be solid.
- **Lid** (`lid.stl`), black PETG, upright, 40 %. About 33 g. It closes the top of the hilt, clamps the core and carries the twist-lock collar for the blade.
- **Core** (`core.stl`), natural PETG, standing on its cone, 3 walls, 20 %. 40 × 38 × 215 mm, about 48 g. The slim column the strip clips round, with a hole down the middle for the strip's wires. It's natural PETG so it doesn't show as a dark rod inside the blade.
- **Blade** (`blade.stl`), natural PETG, **cap down**, 5 walls. Ø51 × 213 mm, about 98 g. The tube and its cap in one piece, with a V engraved in the cap.
- **Foot ring** (`foot.stl`), TPU 95A, flat. About 2 g. The same as v2.
- **Grass pad** (`pad.stl`), black PETG: the v2 pad, unchanged. If you already printed v2 pads, they fit.

**Filament for two sticks:** about 360 g of black PETG (plus 120 g for two grass pads), about 330 g of natural PETG with the test pieces, and a few grams of TPU.

---

## 4. Where everything sits

Nothing inside floats. Each part has its own seat and is held in place, because the stick gets knocked over and hung upside down.

![Cutaways through the stick, front to back and side to side](images/section.png)

![Slices across the hilt, seen from above](images/seats.png)

The slices are seen from above, with the back of the stick (the switch and the charging socket) at the bottom of each picture.

- **Power bank:** stands up in the middle of the hilt, **ports down**, on two pillars. An end wall at each end and two returns stop it moving sideways. The core's cone and the lid sit right on its top, so it can't lift.
- **Sparkle Motion board:** stands against the inside of the front wall, beside the bank, parts facing in. A seat at each corner locates it, and a sloped lip on each seat snaps over the board's edge when you push it in.
- **Motion sensor:** a 1 mm pocket on the sensor deck in the middle of the dish, chip up. A zip tie runs through a tunnel under the deck and over the sensor.
- **On/off switch:** the switch box on the USB extension sits on a shelf at the bottom of the back wall, right behind a window, so you press it through the window. A zip tie runs through the shelf and over the box.
- **USB joint** (where the switch cable meets the USB-A to USB-C cable): it stands in a cradle against the front wall, held by 2 zip ties.
- **Charging socket:** bolted through a hole in the back wall, above the switch window. Its nut is inside.
- **The plugs:** the switch cable and the socket's cable plug up into the bank's ports from below. The pillars carry the bank, not the plugs.
- **LED strip:** clipped into the spiral channel round the core. Its input wires go in through a slot at the bottom of the spiral, down the middle of the core, and out through a groove under the core's cone to the board. Its far end tucks into a slot at the top.
- **Core:** its cone stands on the bank's top end. The lid clamps the cone down, and a flat on the cone stops it turning. A ring inside the blade's cap holds the core's top in the middle.
- **Blade:** a twist lock with 3 pins on the lid's collar. Push it down and turn it clockwise until it clicks.
- **Magnets:** pressed into 3 pockets in the dish floor, with 0.4 mm of plastic under each.
- **Screws:** the lid has 2 × M3 from above, and the dish 4 × M3 from below, into bosses in the hilt.

---

## 5. Wiring: no soldering

It's the bench-test wiring, inside the stick:

- **Strip → board:** the JST SM pigtail clicks into the strip's input plug. Its wires go into the screw terminals: **red → `+`, green → `21`, white → `GND`**. The strip's spare wires stay taped off.
- **Sensor → board:** the STEMMA QT cable.
- **Power:** power bank USB-A → switch cable → USB joint → USB-A to USB-C cable → board.
  - **The board's power switch stays on 5V.**
- **Charging:** socket on the back of the hilt → its 30 cm cable → the bank's USB-C port. Coil the spare cable in the back half of the hilt.
  - The socket only charges the bank. It isn't connected to the board.

The strip draws at most 1.5 A (set in firmware), and the bank's USB-A port gives 2.4 A.

---

## 6. Assembly

![The X-ray view: the power bank in the hilt, the board and switch beside it, the strip round the core](images/stick3_xray.jpg)

1. **Magnets.** Press the 3 magnets into the dish floor pockets from above, all the **same way up**. Check each one with another magnet before you press it in, so all 3 pull the grass pad's washer, not push it. A drop of super glue holds them for good.
2. **Wind the strip onto the core.**
   1. Feed the strip's input plug and its spare wires in through the **slot at the bottom of the spiral**, from outside to inside the core. Pull them down the middle and out of the bottom of the cone.
   2. Clip the strip into the channel, turn by turn, LEDs facing out, **backing left on**. It's the same click as the clip test: the lower edge into the groove first, then the upper edge under the ledge.
   3. Keep it snug as you go. At the top, tuck the strip's far end, its plug and its taped spare wires into the **top slot**.
3. **Fit out the hilt.** Stand it on the table, top up. It's open at both ends, so you can reach every seat.
   1. **Board:** screw the pigtail's 3 wires into the board's terminals first (red `+`, green `21`, white `GND`), and tug each one. Then push the board into its 4 corner seats on the **front wall** (the one opposite the window), **parts facing in**, until all 4 lips click over its edges.
   2. **Charging socket:** take its nut off, push the socket through the hole in the back wall from outside, and tighten the nut on the inside.
   3. **Switch cable:** lay the switch box on its shelf with its **button facing out** through the window. Zip-tie it.
   4. **USB joint:** push the short USB-A to USB-C cable's A plug into the switch cable's socket. Stand the joint in the cradle, A plug up, and fix it with 2 zip ties. Plug the cable's USB-C end into the board.
4. **Load the power.**
   1. Drop the bank in from the top, **ports down**, between the end walls, until it sits on the two pillars.
   2. From below, plug the **switch cable's USB-A plug** into the bank's USB-A port, and the **socket's USB-C plug** into its USB-C port. Coil the socket cable's spare length in the back half, away from the switch.
5. **Core and lid.**
   1. Drop the strip's input plug down the **front** side of the bank, towards the board, and lay its wires in the **groove under the core's cone**.
   2. Stand the core on the top of the bank, with the flat on its cone towards the back.
   3. Lower the lid straight down over the core. The hole in the lid just clears the LEDs, so go slowly and keep it centred.
   4. Seat the lid on the hilt's top lip and fix it with **2 × M3 × 10** pan-head screws.
6. **Connect the strip.** Reach in from the bottom of the hilt, find the strip's input plug and click the pigtail into it.
7. **Close the bottom.**
   1. **Sensor:** chip up, into its pocket on the dish's deck. Thread a small zip tie through the tunnel under the deck, over the sensor, and pull it snug. Don't crush it.
   2. Plug the STEMMA QT cable into the sensor and into the board. Tuck the cables in neatly round the bank's plugs.
   3. **Test before you close it:** press the switch and check the spiral lights. Switch off.
   4. Lower the hilt onto the dish. The dish's lip locates it. Fix it with **4 × M3 × 10** pan-head screws from underneath.
   5. Press the TPU foot ring into its groove under the dish.
8. **Blade.** Line up its 3 slots with the pins on the lid's collar, push down, and **turn clockwise** about 25° until it clicks.

**Charging:**
1. Switch the stick off.
2. Plug a USB-C phone charger into the socket on the back of the hilt.
3. Leave it a few hours. Overnight is simplest.

The bank's own charge lights are hidden inside the hilt, and the phone page doesn't show a battery level for v3. Charge it after every session or two.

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
- **A hit:** it tilts past 30°. It can't come back from there, because it already tips past 11.5°. The time is taken from when it **starts** to tip.
- **A light slap is enough:** about 0.08 N·s on the blade. That's a gentle tap with an open hand.
- **Where it lands:** on a corner of the hilt and the edge of the blade's cap, lying almost flat.
- **Wind:** a steady 28 km/h (18 mph) blows it over on bare ground. If it falls when it isn't lit, it blinks amber and doesn't count. On a windy day, use the grass pad.

### On grass

It stands on the v2 grass pad, pinned with 3 landscape staples. A steel washer sealed in the pad pulls on the 3 magnets in the dish.
- It holds against about **38 km/h** (23 mph) of wind, or 35 km/h facing downhill on a 3° slope. N52 magnets raise that to about 41 km/h.
- A slap still knocks it straight off the pad.
- Pad, washer and staples: see the [v2 guide](../stick/README.md#10-grass-and-the-rig).

### On the rig

**It hangs upside down, base up and blade down, from a cord.** Don't strap it to the bar, and don't stand it on top of one: it has to be free to swing, because a slap is detected as a sudden jump in how fast it swings.

1. **Cord:** tie a loop of paracord through the **cord bar** in the bottom of the dish (the pocket in the middle of the base).
2. **Carabiner:** clip it to the loop.
3. **Strap:** wrap a strap round the bar and clip the carabiner to it.
4. **Keep the hang short:** about 13 cm from the bar to the base. The blade's tip then hangs about 51 cm under the bar.

**Monkey bars work.** Hang it from a rung or from the side rail. Pick a spot kids reach past, not a rung they grab, so their hands don't shake its strap. The firmware ignores most bar movement anyway:
- **The cord filters the shaking.** A cord can't push, so a bar that bounces up and down doesn't rock the stick. It swings at about 0.9 Hz, so a frame rattling at 3–10 Hz moves it 10–100 times less than it moves the bar.
- **It looks for a sudden change,** not just motion. A smooth swing cancels out, so a stick that's already swinging can still be hit.
- **The other stick vetoes the bar.** If both sticks see a jump at the same moment, it was the bar, not a hand. So **hang both sticks on the same bar.**
- **Tune it on your rig** with the phone page: Setup → **Record quiet** (60 s of kids using the rig), then **Record slaps**. It suggests a threshold halfway between.

The stick knows which way up it is from gravity. Upright means ground mode, upside down means rig mode. Everything inside is held in place for hanging: the board snaps in, the bank is held between the pillars and the lid, the lid and dish are screwed on, and the blade locks.

The detection is the v2 stick's, unchanged and tested. For the details, see the [v2 guide, section 2](../stick/README.md#2-how-it-detects-a-hit).

---

## The glow

You'll see a glow, not lights behind a clear cover. Two things make that happen, with no liner and no sanding:

1. **Natural PETG, not clear.**
   - Natural PETG is the undyed plastic. Printed, it comes out cloudy: the layer lines and the boundaries between the lines scatter the light, so it works as a diffuser as it is ([Hackaday](https://hackaday.com/2019/02/09/3d-printed-diffusers-make-more-natural-light)).
   - Clear PETG is more see-through, so the strip would show through it. That's why v3 doesn't use it.
   - White PETG spreads the light even more, but lets less of it out. It's the fallback if the glow test shows too much.
2. **Distance.** The blade is **7.7 mm** in front of the LEDs.
   - Each LED's light spreads out over that gap and overlaps its neighbours before it reaches the plastic.
   - Makers find that about 9 mm hides the dots completely, and that the gap matters more than the material ([hackaday.io](https://hackaday.io/project/20121/log/59085), [Adafruit's diffusion guide](https://learn.adafruit.com/make-it-glow-neopixel-and-led-diffusion-tips-tricks)).
   - At 7.7 mm, expect a soft band of light that follows the spiral, with faint brighter spots where the LEDs are. Makers find some brightness always shows through a printed diffuser ([one maker's tests](https://christophertmparrott.github.io/blog/2018/06/08/experimenting-with-3d-printed-light-diffusers/)).

**The spiral is meant to show:** it reads as glowing bands wrapping the blade, the way the [3D viewer](index.html) shows it. The core is natural PETG too, so there's no dark rod in the middle.

**Check it with the glow test before the long print** (section 3). If the spots show more than you like, print a glow test in white PETG, or in the same natural PETG a little cooler with more fan, and compare.

---

## 11. Troubleshooting

- **Nothing lights:**
  - Is the switch on, and is the bank charged? Plug a charger into the socket for a while and try again.
  - Check each USB plug is pushed all the way in, and the board's power switch is on **5V**.
  - Check the 3 terminal screws are tight on the wire, not on the insulation.
- **The bank doesn't start when you press the switch:**
  - Plug a charger into the socket for a moment: many power banks wake up when charging starts.
  - Try another USB-A extension switch.
  - Tell me exactly what it does: there's a firmware fix if it only happens after a long time off. If the bank never starts without its own button, it needs a different power bank. The bench test finds this out before anything is built.
- **The stick turns itself off after a while:** that's the bank's low-current auto-off. The stick draws about 0.2 A even idle, which should keep most banks awake. Tell me and I'll add a keep-awake pulse to the firmware.
- **Random colours, flicker, or only the first LED works:**
  - The data wire must go to terminal `21`, and `GND` must be connected. Check red, green and white are in the right terminals.
  - Make sure the pigtail is on the strip's **input** end (the arrows point away from it).
- **Magenta blinking:** the sensor isn't answering. Take off the dish and reseat the STEMMA QT cable at both ends.
- **Upload fails or no port appears:** hold **Boot** while you plug in the USB cable, then upload again. Try another cable: some only charge.
- **You can see the dots:** see [The glow](#the-glow).
- **The blade is hard to turn or won't click:** sand the small bumps in the slots lightly, a stroke at a time. **Too loose:** add a turn of tape round the collar under the pins.
- **The strip pops out of the channel somewhere:** push the lower edge back into its groove first, then the upper edge. If one spot keeps popping out, a small dab of hot glue there holds it and peels off later.
- **It counts hits that aren't hits on the rig:** hang it from a more solid bar, shorten the cord, and run the rig tuning on the phone page.

---

## 12. Things I couldn't check from here

Adafruit's site is blocked from where I work, so a few details come from search results and photos. Check these when the parts arrive. Each one has a fix.

- **The bank's ports, and that it starts by itself.** The CAD assumes the Anker 321 has its USB-A and USB-C ports side by side on one end, both within the middle 39 mm. It's built in for good, so it must **start by itself** and **stay on**. The bench test checks both.
- **Which edge the board's USB-C socket is on.** Buy the USB-A to USB-C cable with a **right-angle** C end, and it fits whichever edge it is.
- **How the strip takes the bend.** The core is 27 mm across under the strip, a tight bend for a 144/m strip. The clip test checks it. If LEDs lift or fail there, tell me and I'll make the core fatter, which brings the LEDs a little closer to the blade.
- **The glow at 7.7 mm.** Natural PETG varies by brand. The glow test checks it, and white PETG is the fallback.
- **The charging socket's depth.** The CAD allows about 26 mm behind the wall for the socket's body before its cable turns.
- **The switch box size.** The shelf takes a box of about 36 × 12 × 14 mm, which is typical for inline USB switches.
- **The strip's width.** BTF's 144/m IP30 strip is 12 mm wide, and the channel is made for that. Check with the clip test.
- **Falls on hard ground.** When it tips over, it lands on a corner of the hilt and the edge of the blade's cap. PETG is tough, but on concrete, check the cap after the first few sessions.

---

## 13. Reference

**Size and weight:**
- Height 378 mm (14.9 in).
- Hilt: 80 mm across the flats, 91 mm across the corners, 165 mm tall with the dish and lid.
- Blade: Ø51 mm (2 in) outside, 2.2 mm wall, 213 mm (8.4 in) long, from the lid to the top of the cap.
- About 590 g, with the centre of gravity 140 mm up.

**The spiral:**
- 144 LEDs in 11.6 turns, about 12.6 LEDs a turn, 15.3 mm apart. The top turn (13 LEDs) is the "crown ring" in the firmware.
- The LEDs' tops sit at a radius of 15.6 mm, and the blade's inside is at 23.3 mm: a 7.7 mm gap.

**Stability (from the CAD masses):**
- Tips past 11.5°. A slap of 0.082 N·s at 300 mm knocks it over.
- Wind to blow it over: 28 km/h bare, 38 km/h on the grass pad.
- On the rig: swings at 0.91 Hz. A 0.1 N·s slap 300 mm under the pivot starts it at about 39°/s. A 0.1 m/s jolt of the bar gives about 19°/s.

**Power:**
- The strip is capped at 1.5 A in firmware, so a lit target runs at about a third of full brightness. That's still bright.
- Idle: about 14 hours on a full bank. Drills (a stick lit half the time): about 3.4 hours.

---

## 14. Changing the design

- **CAD:** [`stick3.scad`](stick3.scad) (OpenSCAD 2021.01 or newer). It uses the grass pad and rig kit from `../stick/stick.scad` and the V from `../cad/pod.scad`.
- **Rebuild the STLs and the viewer's meshes:** `python3 tools/build_stick3.py` (from `reaction-pod`).
- **Check the fits:** `python3 tools/check_stick3.py`. It checks that no parts clash, that the twist lock turns free and then clicks, the print sizes, and the mass, tipping angle, wind and rig swing.
- **Redraw the cutaways:** `python3 tools/section_stick3.py`.
- **Firmware tests:** see [`firmware/test/README.md`](firmware/test/README.md).
- **Updating the firmware later:** take off the dish (4 screws), snip the cradle's zip ties and pull the USB joint apart. Plug the short cable's USB-A end into your computer (with an adapter if it only has USB-C) and upload. Use new zip ties when you put it back.

![The kit, laid out](images/stick3_kit.jpg)
