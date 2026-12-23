# Light Stick v3: plug together, no soldering

A Tron light stick for kids aged about 6–14, for the ninja rig, the ground and grass. It's built like a light sabre: a black hex hilt, a glowing blade and a glowing cap on top. It works like the v2 stick:
- **On the ground,** a slap knocks it over.
- **On the rig,** it hangs from a cord, and a slap sets it swinging.

A motion sensor in the base feels that, and the stick counts the hit.

What's new in v3 is **how it's built.** There's no soldering iron. Every part is a finished product that plugs in, screws down or clicks into place, and nothing gets cut, so the parts stay returnable until you know it works.

![Light Stick v3: standing with a cyan target and a pink cap, and hung from a bar with a blue one](images/stick3_ground_rig.jpg)

- **Size:** 40 cm (15.9 in) tall.
  - **Blade:** Ø64 mm (2.5 in) and 21.6 cm (8.5 in) long, natural PETG.
  - **Cap:** Ø80 mm and 35 mm tall, natural PETG, with a V engraved on top. It glows in a colour of its own (pink unless you change it).
  - **Divider:** a thin black disc between the blade and the cap keeps the two colours apart. Swap in the **open ring** instead and they blend where they meet. Either one drops in under the cap.
  - **Hilt:** a black hex, 80 mm across the flats and 15.2 cm tall with its lid and base. The pocket-sized power bank stands up inside it.
- **Light:** 144 LEDs. One uncut 1 m strip (144/m) winds 11.5 times round a slim printed core, in a spiral channel.
  - The bottom 129 light the blade, and the top 13 light the cap.
  - The 2 in between, level with the divider, stay dark.
- **The glow:** the blade and cap are natural (undyed) PETG, which prints milky. The blade sits 14 mm out from the LEDs, so you see an even glow with faint bands, not a row of dots ([why](#the-glow)). No liner and no sanding.
- **Brain:** an [Adafruit Mini Sparkle Motion with terminal block](https://www.adafruit.com/product/6314) (6314), a small ESP32 board made for LED strips. The strip's wires go into its screw terminals, and its built-in level shifter gives the strip a proper 5 V signal.
- **Sensor:** an [Adafruit LSM6DSOX](https://www.adafruit.com/product/4438) that plugs into the board with a STEMMA QT cable. The firmware also works with the LSM6DS3TR-C (4503) or the MPU-6050 (3886), whichever is in stock.
- **Power:** an INIU Pocket Rocket P50 power bank (10,000 mAh, 83 × 52 × 26 mm), standing in the hilt. A USB cable with an on/off switch runs from it to the board. That's about **28 hours** switched on and idle, or about **7 hours** of drills.
- **Charging:** a USB-C socket on the back of the hilt, wired to the bank. Plug in a USB-C charger: your laptop's works. You never open the stick to charge it.
- **Weight:** about 690 g. It tips past 10°, so a light slap knocks it over. A steady wind of 26 km/h (16 mph) does too.
- **On grass:** it stands on the v2 grass pad. 3 magnets in its base hold it down in wind up to about 33 km/h (21 mph).
- **On the rig:** it hangs upside down from a cord loop and a carabiner, under any bar, monkey bars included.
- **Phone:** the same phone page as v2, with four drills: random, in turn, beat the clock and versus. The sticks make their own Wi-Fi, so no app and no internet are needed.

**What to buy:** [SHOPPING.md](SHOPPING.md), or the tick-off page [shopping.html](shopping.html). About $185–205 for two sticks, plus filament, or about $225–240 with the optional charging sockets and grass hold-down.

**3D viewer:** open `index.html` through a local web server. Run `python3 -m http.server` in `reaction-pod`, then visit `localhost:8000/stick3/`. It shows:
- the real CAD, on the ground, on grass or hung from a bar
- the light patterns from the firmware: idle, countdown, target, hit
- the cap's colour, and the divider or the open ring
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
   - Print the **4 test pieces** ([3](#3-printing-on-the-adventurer-5m)). They're small and quick.
3. **Bench test** one set on the table, about 20 minutes ([2](#2-bench-test-the-day-the-parts-arrive)). Everything just plugs together.
4. **Glow and fit tests:** stick a piece of the strip into the channel test, stand the glow test over it and switch on. If you like the glow, the blade ring slides into the socket test and the cap test screws in, print the real parts.
5. **Print** the 9 parts for each stick, plus the open ring if you want it ([3](#3-printing-on-the-adventurer-5m)). The hilt and the blade are the long prints, so run them overnight.
6. **Assemble** ([6](#6-assembly)). Expect about an hour for the first stick.
7. **Set up** with your phone ([7](#7-first-power-up-and-setup)).

**Tools:** a small flat screwdriver for the screw terminals, a Phillips screwdriver for 6 × M3 screws, side cutters for zip ties, and a wrench or pliers for the charging socket's nut. Plus a 2-part epoxy, sandpaper and rubbing alcohol to glue the blade in. That's all.

---

## 2. Bench test, the day the parts arrive

Open **one** Mini Sparkle Motion and **one** sensor. Test them with one strip and one power bank before you print anything big. If anything fails, the sealed set and the Amazon parts can still go back.

**First, check both power banks:** the label should say **P50** and **10,000 mAh**, and each should be about 83 × 52 × 26 mm (3.3 × 2.0 × 1.0 in), with a USB-A port. The hilt is made for that size.

### Set up the Arduino IDE (once)

1. Install the [Arduino IDE 2](https://www.arduino.cc/en/software).
2. **Boards Manager:** install **"esp32 by Espressif Systems"**, version **3.x**.
   - If it isn't listed, open File → Preferences. Under "Additional boards manager URLs", add `https://espressif.github.io/arduino-esp32/package_esp32_index.json`, then look again.
3. **Library Manager:** install **"Adafruit NeoPixel"**.
4. **Board:** Tools → Board → esp32 → **Adafruit Sparkle Motion Mini**. If your list doesn't have it, **ESP32 Dev Module** works too.

### Before you plug anything in

- **Power it from the power bank's USB-A port,** through the switch cable and the USB-A to USB-C cable. The board and the strip both run on 5 V, and that's all a USB-A port gives.
- Your computer's USB port is fine for uploading.

### Wire the bench set

1. **Strip:**
   1. Unroll it on the table, LEDs up. Leave the backing on.
   2. Find its **input** end: the small arrows on the strip point away from it. Its plug there is a 3-pin JST SM. Some strips also have a spare red and a spare white wire beside it; many don't.
   3. Click a **JST SM pigtail** into that plug.
   4. Put the pigtail's 3 bare ends into the board's screw terminals, then tighten each screw until the wire won't pull out. The terminals' labels are printed under the green block, where you can't see them. Hold the board parts up, USB-C socket on the left, and go from the top screw down:
      - **top: white → `G`** (ground)
      - **2nd: green → `33`**
      - **3rd: empty** (pin `32`)
      - **bottom: red → `5V`**, the one nearest the two small white sockets
   5. **If your strip has spare red and white wires, tape over their bare ends,** each one on its own, so they can't touch anything. Do the same at the far end. No spare wires: skip this.
2. **Sensor:** plug the STEMMA QT cable into the sensor and into the board's STEMMA QT socket. It only goes in one way.
3. **Power:**
   1. Plug the **switch cable** (a USB-A extension with an on/off button) into the power bank's **USB-A** port.
   2. Plug the **USB-A to USB-C cable** into the switch cable's socket, and its USB-C end into the board.
   3. Leave it switched **off** for now.
4. **Charging socket:** plug its USB-C plug into one of the bank's USB-C ports, and your charger into the socket. The bank's lights should show it charging. Unplug it again.

### Run the bench test

1. Plug the board into your computer with a USB-C cable instead of the bank (unplug the bank side first). Pick the port that appears.
2. Open [`firmware/BenchTest/BenchTest.ino`](firmware/BenchTest/BenchTest.ino) and click **Upload**.
   - **If no port appears or the upload fails:** hold the board's **Boot** button while you plug it in, let go, and upload again.
3. Open Tools → **Serial Monitor** at **115200** baud. Press the board's **Reset** button (or unplug it and plug it back in) to restart the test.
4. It checks, printing **PASS** or **FAIL** for each step:
   1. **Sensor:** it finds the motion sensor on the STEMMA QT port and prints which one it is: LSM6DSOX, LSM6DS3TR-C or MPU-6050.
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
- `LED_MAX_MA`: the strip's current cap, 1.5 A. The bank gives 3 A.
- `DEFAULT_AGE`, `DEFAULT_HITS` and `DEFAULT_COLOR`: what the phone page starts with.
- `CAP_COLOR`: the cap's colour. 0 cyan, 1 blue, 2 purple, **3 pink** (the default), 4 white, or 5 for the same colour as the blade.
  - To give each stick its own cap colour, change it before you upload to each board.

The detection and the light patterns have their own tests that run on a computer ([`firmware/test/README.md`](firmware/test/README.md)).

---

## 3. Printing on the Adventurer 5M

The ready-to-print files are in [`stl/print/`](stl/print), already turned to their print orientation. All of them fit the 220 × 220 × 220 build volume: the tallest, the core and the blade, are 219 and 216 mm. The stock 0.4 mm nozzle prints everything.

**Turn supports off** (OrcaSlicer: the Support tab, untick Enable support), and leave them off for every part. Nothing needs them: every surface that faces down slopes at 45° or less, or bridges a gap between two walls. Supports in the slots and the channel are what spoiled the first test pieces.

### First, the 4 test pieces

Print these before the long parts. All four are laid out on one plate in [`test_plate.3mf`](stl/print/test_plate.3mf): print it in natural PETG, with **supports off**, and **5 walls and an aligned seam on `glow_test`** so it matches the blade. About 3 hours.

- **`channel_test.stl`**, natural PETG: a 30 mm ring of the core with its spiral channel.
  - Both edges of the channel should be clean: a 45° slope along the top, and a thin lip along the bottom with a slot behind it.
  - Peel the backing off about 10 cm of the strip. Tuck its lower edge into the slot behind the lip first, then press it flat onto the channel's floor, LEDs out. Its own tape holds it.
  - **Watch the strip as it bends round the core.** The core is slim (27 mm across under the strip), so the strip bends tightly. It should lie smoothly, with no LED lifting at one end. Run the bench test with it in place: every LED should still light.
- **`glow_test.stl`**, natural PETG: a 40 mm ring of the blade. It stands over the channel test on 3 small tabs, at the real blade's distance from the LEDs.
  - Run the bench test with the strip in the channel and the glow test over it. In a dim room, then in daylight, you should see an even glow with faint bands, and no dots.
  - Want it more even? Print a second glow test in **white** PETG and compare. Use whichever you like for the blade.
- **`socket_test.stl`**, any PETG: a round slice of the lid with its collar, and the bottom 20 mm of the blade.
  - The blade ring's foot should slide all the way down into the gap between the collar and the ring inside it, by hand, with a little play. The play is room for the glue. Don't glue the test.
  - **Won't go in?** Look for a lip of squashed plastic round the bottom edge of the blade ring (elephant's foot). Scrape it off with a knife, or set Elephant foot compensation to 0.15 mm in Orca for the blade.
  - **Rattles a lot** (more than about 1 mm side to side)? Epoxy still fills it, but tell me and I'll close the gap up.
- **`cap_test.stl`**, natural PETG: the top 12 mm of the crown and the middle of the cap, side by side.
  - Screw the cap piece into the crown piece, clockwise, about 2 turns, until its face meets the crown's. It should run smoothly by hand.
  - The big notches in the crown piece are where the strip's far end and its plug tuck in. They're meant to be there.
  - **Stiff?** Screw it in and out a few times to wear the thread in. If it's still stiff, tell me and I'll open the thread up.

### Print settings

- **PETG:** 240 °C nozzle, 70 °C bed, 0.2 mm layers, a glue stick on the plate. **Supports off.**
  - Rub the glue on, then wipe it with a damp paper towel into a thin, even haze, with no streaks or lumps. Wash the plate with dish soap every few prints.
- **Black parts:** 3 walls, 20 % gyroid, unless listed otherwise.
- **Natural parts:**
  - **The blade and the cap: 5 walls, so their 2.2 mm walls are solid** and no infill pattern shows through. Give the cap **100 % infill** as well, so its top is solid too.
  - **Seam:** set it to **Aligned** (or "Back"), so it's one thin line, not spots all over the blade. When you glue the blade in, turn it so its seam is at the back.
  - Printing a little cooler (230 °C) with the part fan up makes it milkier, which spreads the light more ([makers' notes](https://makerworld.com/en/models/1965637-photography-led-light-diffuser)).
- **Tall parts:** the core and the blade are tall and narrow. Add a **5 mm brim**, and print them at normal speed or a bit slower.
- **TPU 95A:** 20–25 mm/s, retraction short or off.

### The parts (for one stick; print two of each)

- **Hilt** (`hilt.stl`), black PETG, upright, 3 walls, 20 %. 91 × 80 × 130 mm, about 105 g, roughly 5–6 hours.
  - A hex shell, open at both ends, with every seat inside: the bank's pillars and end walls, the board's 4 corner seats, the switch shelf, the USB joint's cradle, the charging socket's hole and the screw bosses.
- **Dish** (`dish.stl`), black PETG, floor down, **100 % infill.** 91 × 80 × 17 mm, about 31 g. The bottom, with the sensor deck, 3 magnet pockets and the cord bar. The stick hangs from that bar, so it should be solid.
- **Lid** (`lid.stl`), black PETG, upright, 40 %. About 37 g. It closes the top of the hilt and clamps the core. On top, the blade's foot is glued into the gap between a collar and a ring inside it.
- **Core** (`core.stl`), natural PETG, standing on its cone, 3 walls, 20 %. 40 × 38 × 219 mm, about 48 g. The slim column the strip winds round, with a hole down the middle for the strip's wires. It's natural PETG so it doesn't show as a dark rod inside the blade.
- **Crown** (`crown.stl`), natural PETG, as the file stands (top down), 3 walls, 20 %. About 10 g. It snaps into the top of the core and carries the strip's last turn, inside the cap. The top of its hole is threaded for the cap.
- **Blade** (`blade.stl`), natural PETG, upright as the file stands (its foot on the bed), 5 walls. Ø64 × 216 mm, about 117 g. A plain tube. Its foot is bevelled so it slides into the lid.
- **Cap** (`cap.stl`), natural PETG, as the file stands (top down), 5 walls, 100 %. Ø80 × 35 mm, about 37 g. The V is engraved in its top, and a threaded plug under the top screws into the crown.
- **Divider** (`divider.stl`), **black** PETG, flat, 100 %. Ø80 × 3 mm, about 14 g. It sits on top of the blade, under the cap, and keeps the cap's colour off the blade.
- **Open ring** (`ring.stl`), natural PETG, flat, 100 %. Optional: print it if you want to try the colours blending. About 8 g.
- **Foot ring** (`foot.stl`), TPU 95A, flat. About 2 g. The same as v2.
- **Grass pad** (`pad.stl`), black PETG: the v2 pad, unchanged. If you already printed v2 pads, they fit.

**Filament for two sticks:** about 400 g of black PETG (plus 120 g for two grass pads), about 480 g of natural PETG with the test pieces and both open rings, and a few grams of TPU. A 1 kg spool of each is plenty.

---

## 4. Where everything sits

Nothing inside floats. Each part has its own seat and is held in place, because the stick gets knocked over and hung upside down.

![Cutaways through the stick, front to back and side to side](images/section.png)

![Slices across the hilt, seen from above](images/seats.png)

The slices are seen from above, with the back of the stick (the switch and the charging socket) at the bottom of each picture.

- **Power bank:** stands up in the middle of the hilt, **ports down**, on four pillars, one under each corner. An end wall at each end and two returns stop it moving sideways. The core's cone and the lid sit right on its top, so it can't lift.
- **Mini Sparkle Motion board:** stands against the inside of the front wall, beside the bank, parts facing in. A seat at each corner locates it, and a sloped lip on each seat snaps over the board's edge when you push it in. Each seat reaches only 3 mm along the edges, so the middle of every edge stays clear for the board's sockets and terminal block.
- **Motion sensor:** a 1 mm pocket on the sensor deck in the middle of the dish, chip up. A zip tie runs through a tunnel under the deck and over the sensor.
- **On/off switch:** the switch box on the USB extension sits on a shelf at the bottom of the back wall, right behind a window, so you press it through the window. A zip tie runs through the shelf and over the box.
- **USB joint** (where the switch cable meets the USB-A to USB-C cable): it stands in a cradle against the front wall, held by 2 zip ties.
- **Charging socket:** bolted through a hole in the back wall, above the switch window. Its nut is inside.
- **The plugs:** the switch cable and the socket's cable plug up into the bank's ports from below, between the pillars. The pillars carry the bank, not the plugs.
- **LED strip:** stuck into the spiral channel round the core by its own tape, then on round the crown. One edge tucks into a slot behind a lip: the lower edge on the core, the upper edge on the crown. Its input wires go in through a slot at the bottom of the spiral, down the middle of the core, and out through a groove under the core's cone to the board. Its far end tucks into a slot near the top of the crown.
- **Core:** its cone stands on the bank's top end. The lid clamps the cone down, and a flat on the cone stops it turning.
- **Crown:** 3 springy fingers snap into a groove inside the core's top. A rib in the core fits the wide gap between two fingers, so the crown's spiral lines up with the core's.
- **Blade:** its foot is glued into the 12 mm deep gap between the lid's collar and a ring inside it, with 0.3 mm each side for the epoxy. The glue takes the knocks with no play to wear. The blade and the lid come off together, on the lid's 2 screws, if you ever need to get at the strip.
- **Divider or open ring:** it rests on the blade's top edge, in a groove on its underside, and its raised middle centres the cap. That keeps the blade's top centred too.
- **Cap:** a plug under its top screws into the thread at the top of the crown's hole, until the cap's top meets the crown's. Its wall stops just above the divider's rim, so the divider and the blade sit under it with a little play.
- **Magnets:** pressed into 3 pockets in the dish floor, with 0.4 mm of plastic under each.
- **Screws:** the lid has 2 × M3 from above, in two of the hex's corners, and the dish 4 × M3 from below, into bosses in the hilt.

---

## 5. Wiring: no soldering

It's the bench-test wiring, inside the stick:

- **Strip → board:** the JST SM pigtail clicks into the strip's input plug. Its wires go into the screw terminals: **red → `5V`, green → `33`, white → `G`**. With the board parts up and its USB-C on the left, the terminals run G, 33, 32, 5V from the top; 32 stays empty. The strip's spare wires, if it has any, stay taped off.
- **Sensor → board:** the 300 mm STEMMA QT cable. Fold its spare length beside the bank's plugs and hold it with a zip tie.
- **Power:** power bank USB-A → switch cable → USB joint → USB-A to USB-C cable → board.
- **Charging:** socket on the back of the hilt → its 30 cm cable → one of the bank's USB-C ports. Coil the spare cable in the back half of the hilt.
  - The socket only charges the bank. It isn't connected to the board.

The strip draws at most 1.5 A (set in firmware), and the bank's USB-A port gives 3 A.

---

## 6. Assembly

![The X-ray view: the power bank in the hilt, the board and switch beside it, the strip round the core](images/stick3_xray.jpg)

1. **Magnets.** Press the 3 magnets into the dish floor pockets from above, all the **same way up**. Check each one with another magnet before you press it in, so all 3 pull the grass pad's washer, not push it. A drop of super glue holds them for good.
2. **Wind the strip onto the core.**
   1. Feed the strip's input plug (and any spare wires) in through the **slot at the bottom of the spiral**, from outside to inside the core. Pull them down the middle and out of the bottom of the cone.
   2. Stick the strip into the channel, turn by turn, LEDs facing out, peeling the backing as you go. It's the same as the channel test: the lower edge into the slot behind the lip first, then press it flat.
   3. Keep it snug as you go, up to the top of the core. **Leave the last 15 cm or so loose:** it goes round the crown later, once the lid is on.
3. **Fit out the hilt.** Stand it on the table, top up. It's open at both ends, so you can reach every seat.
   1. **Board:** screw the pigtail's 3 wires into the board's terminals first (red `5V`, green `33`, white `G`), and tug each one. Then push the board into its 4 corner seats on the **front wall** (the one opposite the window), **parts facing in**, until all 4 lips click over its edges.
   2. **Charging socket:** take its nut off, push the socket through the hole in the back wall from outside, and tighten the nut on the inside.
   3. **Switch cable:** lay the switch box on its shelf with its **button facing out** through the window. Zip-tie it.
   4. **USB joint:** push the short USB-A to USB-C cable's A plug into the switch cable's socket. Stand the joint in the cradle, A plug up, and fix it with 2 zip ties. Plug the cable's USB-C end into the board.
4. **Load the power.**
   1. Drop the bank in from the top, **ports down**, between the end walls, until it sits on the four pillars.
   2. From below, plug the **switch cable's USB-A plug** into the bank's USB-A port, and the **socket's USB-C plug** into one of its USB-C ports. Coil the socket cable's spare length in the back half, away from the switch.
5. **Core and lid.**
   1. Drop the strip's input plug down the **front** side of the bank, towards the board, and lay its wires in the **groove under the core's cone**.
   2. Stand the core on the top of the bank, with the flat on its cone towards the back.
   3. Lower the lid straight down over the core, threading the loose end of the strip up through its hole first. The hole just clears the LEDs, so go slowly and keep it centred.
   4. Seat the lid on the hilt's top lip and fix it with **2 × M3 × 10** pan-head screws, in the two corners.
   5. **Crown:** line up the wide gap between its fingers with the rib inside the core's top, and push it straight down until it snaps in.
   6. Stick the rest of the strip round the crown the same way. On the crown the slot is behind the channel's **upper** edge, so tuck the upper edge in first. Tuck its far end, its plug and any taped spare wires into the **slot near the crown's top**, and push the plug down the hole, below the thread, so it's out of the cap's way.
6. **Connect the strip.** Reach in from the bottom of the hilt, find the strip's input plug and click the pigtail into it.
7. **Close the bottom.**
   1. **Sensor:** chip up, into its pocket on the dish's deck. Thread a small zip tie through the tunnel under the deck, over the sensor, and pull it snug. Don't crush it.
   2. Plug the STEMMA QT cable into the sensor and into the board. Fold its spare length beside the bank's plugs and zip-tie it, so it can't rattle. Tuck the other cables in neatly too.
   3. **Test before you close it:** press the switch and check the spiral lights. Switch off.
   4. Lower the hilt onto the dish. The dish's lip locates it. Fix it with **4 × M3 × 10** pan-head screws from underneath.
   5. Press the TPU foot ring into its groove under the dish.
8. **Blade: glue it in** with 2-part epoxy.
   1. Try it dry first: it should slide all the way down into the gap round the lid's collar, by hand. Scrape off any squashed lip at its bottom edge.
   2. Scuff the bottom 12 mm of the blade, inside and out, with sandpaper (120–220 grit). Wipe it, and the gap in the lid, with rubbing alcohol and let it dry.
   3. Mix the epoxy and spread a thin coat round the outside and the inside of the blade's bottom 10 mm. Don't fill the gap's floor: a pool there stops the blade going all the way down.
   4. Push the blade straight down until it stops, **seam at the back**, turning it a little back and forth to spread the glue. Wipe off what squeezes out with a paper towel and alcohol.
   5. Carry on with steps 9 and 10 straight away: the divider and the cap hold the blade's top centred while the glue sets. Leave the stick standing until the epoxy is fully cured (the pack says how long, often 24 hours) before anyone hits it.
9. **Divider.** Drop it over the crown, so it rests on the blade's top edge. Or drop in the open ring instead.
10. **Cap.** Screw it into the top of the crown, **clockwise**, about 2 turns, until it stops. Hand tight.

**Swapping the divider for the open ring:** unscrew the cap, lift the divider out, drop in the ring, and screw the cap back on. A minute, no tools.

**Getting at the strip later:** unscrew the cap and lift out the divider. Take out the lid's 2 screws (tilt the screwdriver out a little to clear the blade), then lift the lid and the blade off together, straight up over the core and the crown.

**Charging:**
1. Switch the stick off.
2. Plug a USB-C charger into the socket on the back of the hilt. Your laptop's charger works: the bank only takes what it needs.
3. Leave it about 3–4 hours, or overnight.

The bank's own charge lights are hidden inside the hilt, and the phone page doesn't show a battery level for v3. A full charge lasts several sessions, but charge it after every two or three to be safe.

---

## 7. First power-up and setup

1. **Switch on one stick,** standing or lying still. It measures its gyro in the first half second.
   - The cap breathes dimly in its colour.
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

### The drills

On the phone page, pick the **drill**, the **age** (6–8, 9–14 or adults) and the **target colour**, then tap **Start**. Every drill starts with a **3, 2, 1 countdown in white**: the whole blade, then its lower two thirds, then its lower third. The cap pulses with each count.

- **Random:** one stick lit at a time, any stick. The same one can come up to 3 times in a row, so nobody can guess the next. Pick 5, 10 or 20 hits.
- **In turn:** one at a time, taking turns: stick 1, 2, 1, 2… It waits for the next one to be ready, and skips it only if it still isn't after 3 s (knocked over, say). Pick 5, 10 or 20 hits.
- **Beat the clock:** pick a time: 10, 20, 30, 60 or 90 s. On "go" every stick lights, and they all drain together over that time. Hit them all before they run out.
  - Each hit one turns green and stays green.
  - The page shows the time left, then your time: when the last one was hit. If one runs out, the clock wins.
- **Versus:** a race, side by side. Pick a time, as for beat the clock.
  - Sticks 1 and 2 on the page are **team blue** and **team orange**. Choosing Versus, or tapping **Swap teams**, shows each its team colour for 2 s.
  - On "go" both light in their team colour and drain together.
  - The faster hit glows **green**. The other glows its **team colour** when it's hit. The times are each stick's own, so a slow radio can't change the winner.
  - The page says who won, with both times, and keeps the score until **Reset score**.

In random and in turn:
- The target drains from the top as its time runs out. The cap stays lit in its own colour to the end.
- The time allowed is 4 s for ages 6–8, 3 s for 9–14 and 2 s for adults.
- **Hit it:** the whole spiral flashes green, and the time shows on the phone. **Too slow:** it blinks red, and that's a miss.
- After a random pause, the next stick lights. On the ground, someone stands the hit stick back up: only standing sticks get picked.
- **At the end,** the sticks pulse green. The page shows the last, average and best times, the misses and every hit.

**A hit stays green for 15 s,** or until that stick lights again, a new Start, or **Reset lights** on the phone page.

**One on its own works too.** Random, in turn and beat the clock all run with a single ring or stick. Versus needs two.

### No phone needed

Out of the box, kids can play without the phone:
1. Switch the rings on and set them out. While a ring waits, a light runs round it (a stick's cap breathes quickly): **slap me to start**.
2. **Slap any ring.** The white countdown starts, and the run uses the last settings from the phone page. Until you change them, that's random, 10 hits, ages 9–14, cyan.
3. When the run ends, the hits glow green. **15 s later the next run starts by itself,** with the countdown. Slap a ring to go sooner (from 2 s after the end).
4. A run that nobody hits means nobody's playing. The repeats stop, and the rings wait for a slap again. Or just switch them off.

Notes:
- If versus was last chosen and only one ring is on, a slap plays random instead.
- Only a ring lying flat and still, or hanging settled, takes a slap. A ring picked up or carried doesn't start a run.
- The phone page's **Start a run** setting changes this:
  - **Phone only:** only Start on the page starts a run.
  - **Slap a ring:** a slap starts a run, with no repeats.
  - **Slap + repeat:** the default, as above.
- **Reset lights** on the page also stops the repeats.

### The colours

Pick on the phone page: **cyan, blue, purple, pink, orange** or **mix**. Mix picks a new colour each time and never the same one twice in a row. None of them looks like hit green, miss red or the white countdown. Versus always uses team blue and team orange.

### What the lights mean

- **The cap breathing quickly and brighter (a ring: a light running round it):** slap me to start a run.
- **The cap breathing slowly and dimly:** on and ready, with the phone page set to Phone only.
- **The cap steady and dim:** a drill is running, and it's waiting its turn.
- **The blade lit, draining from the top, and the cap bright:** hit me!
- **Green, flashing then held for 15 s:** hit. **Fast red blinks:** miss.
- **Its team colour, held:** versus, hit but beaten.
- **White pulses, shrinking:** the countdown. **White flashes:** someone tapped Find.
- **Red blinking:** it's lying down, so stand it up. After 30 s lying still it drops to one red blip every 4 s.
- **Slow red blinking while standing:** it's leaning more than 4°. Press the pad flat or move it.
- **Magenta blinking:** the motion sensor isn't answering. Check the STEMMA QT cable at both ends.

**Switch it off after use.** Even dark, the 144 LEDs and the board draw about 0.2 A.

---

## 9. Ground, grass and the rig

### On the ground

It stands on its TPU foot ring, with no stake.
- **A hit:** it tilts past 30°. It can't come back from there, because it already tips past 10°. The time is taken from when it **starts** to tip.
- **A light slap is enough:** about 0.10 N·s on the blade. That's a gentle tap with an open hand.
- **Where it lands:** on a corner of the hilt and the rim of the cap, lying almost flat.
- **Wind:** a steady 26 km/h (16 mph) blows it over on bare ground. If it falls when it isn't lit, it blinks red and doesn't count. On a windy day, use the grass pad.

### On grass

It stands on the v2 grass pad, pinned with 3 landscape staples. A steel washer sealed in the pad pulls on the 3 magnets in the dish.
- It holds against about **33 km/h** (21 mph) of wind, or 30 km/h facing downhill on a 3° slope. N52 magnets raise that to about 36 km/h.
- A slap still knocks it straight off the pad.
- Pad, washer and staples: see the [v2 guide](../stick/README.md#10-grass-and-the-rig).

### On the rig

**It hangs upside down, base up and cap down, from a cord.** Don't strap it to the bar, and don't stand it on top of one: it has to be free to swing, because a slap is detected as a sudden jump in how fast it swings.

1. **Cord:** tie a loop of paracord through the **cord bar** in the bottom of the dish (the pocket in the middle of the base).
2. **Carabiner:** clip it to the loop.
3. **Strap:** wrap a strap round the bar and clip the carabiner to it.
4. **Keep the hang short:** about 13 cm from the bar to the base. The cap then hangs about 54 cm under the bar.

**Monkey bars work.** Hang it from a rung or from the side rail. Pick a spot kids reach past, not a rung they grab, so their hands don't shake its strap. The firmware ignores most bar movement anyway:
- **The cord filters the shaking.** A cord can't push, so a bar that bounces up and down doesn't rock the stick. It swings at about 0.87 Hz, so a frame rattling at 3–10 Hz moves it 10–100 times less than it moves the bar.
- **It looks for a sudden change,** not just motion. A smooth swing cancels out, so a stick that's already swinging can still be hit.
- **The other stick vetoes the bar.** If both sticks see a jump at the same moment, it was the bar, not a hand. So **hang both sticks on the same bar.**
- **Tune it on your rig** with the phone page: Setup → **Record quiet** (60 s of kids using the rig), then **Record slaps**. It suggests a threshold halfway between.
- **It takes a firmer slap than the slim stick did,** because it's heavier: about 0.16 N·s for ages 6–8 and 0.25 N·s for 9–14. A moderate slap (about 0.3 N·s) clears both. If small kids' slaps don't count, the tuning above sets it for them: it lowers the threshold to suit your rig.

The stick knows which way up it is from gravity. Upright means ground mode, upside down means rig mode. Everything inside is held in place for hanging: the board snaps in, the bank is held between the pillars and the lid, the lid and dish are screwed on, the crown snaps in, the blade is glued in and the cap screws in.

The detection is the v2 stick's, unchanged and tested. For the details, see the [v2 guide, section 2](../stick/README.md#2-how-it-detects-a-hit).

---

## The glow

You'll see a glow, not lights behind a clear cover. Two things make that happen, with no liner and no sanding:

1. **Natural PETG, not clear.**
   - Natural PETG is the undyed plastic. Printed, it comes out cloudy: the layer lines and the boundaries between the lines scatter the light, so it works as a diffuser as it is ([Hackaday](https://hackaday.com/2019/02/09/3d-printed-diffusers-make-more-natural-light)).
   - Clear PETG is more see-through, so the strip would show through it. That's why v3 doesn't use it.
   - White PETG spreads the light even more, but lets less of it out. It's the fallback if the glow test shows too much.
2. **Distance.** The blade is **14 mm** in front of the LEDs.
   - Each LED's light spreads out over that gap and overlaps its neighbours before it reaches the plastic.
   - Makers find that about 9 mm hides the dots completely, and that the gap matters more than the material ([hackaday.io](https://hackaday.io/project/20121/log/59085), [Adafruit's diffusion guide](https://learn.adafruit.com/make-it-glow-neopixel-and-led-diffusion-tips-tricks)).
   - At 14 mm the dots don't show. Expect an even glow with faint bands that follow the spiral: a light model of the blade puts them about 10 % brighter than the gaps between them.

**The core is natural PETG too,** so there's no dark rod in the middle. The [3D viewer](index.html) shows the glow from the same model.

### The cap

The top 13 LEDs face outwards from the crown, 22 mm from the inside of the cap. The same light model (each LED spreading its light like a small flat panel, plus light bounced round inside the cap) says:

- **The side glows evenly all the way round,** at about a third of the blade's brightness. Next to the blade it reads as a softer second colour.
- **The middle of the top stays nearly dark,** because the LEDs face sideways, not up. The rim of the top glows, and the V reads as a dark mark on it, not as a glowing V.
- **With the divider,** the blade's glow fades out over its last 1–2 cm, because the 2 LEDs level with the divider stay dark. The line between the colours is clean.
- **With the open ring,** the cap's colour spills 1–2 cm down into the blade, and the blade's top turn tints the bottom of the cap. That's the blend.

**Why the cap is 35 mm tall, not 1 in:** the strip can't bend sideways, so it can only climb into the cap at the spiral's own slope. In a 1 in cap only 10 LEDs would fit, covering three quarters of the way round, and one side would be 8 times dimmer than the other. In 35 mm, 13 LEDs go almost all the way round, and no side is more than 1.4 times dimmer than another.

**Check it with the glow test before the long print** (section 3). If the bands show more than you like, print a glow test in white PETG, or in the same natural PETG a little cooler with more fan, and compare.

---

## 11. Troubleshooting

- **Nothing lights:**
  - Is the switch on, and is the bank charged? Plug a charger into the socket for a while and try again.
  - Check each USB plug is pushed all the way in.
  - Check the 3 terminal screws are tight on the wire, not on the insulation.
- **The bank doesn't start when you press the switch:**
  - Plug a charger into the socket for a moment: many power banks wake up when charging starts.
  - Try another USB-A extension switch.
  - Tell me exactly what it does: there's a firmware fix if it only happens after a long time off. If the bank never starts without its own button, it needs a different power bank. The bench test finds this out before anything is built.
- **The stick turns itself off after a while:** that's the bank's low-current auto-off. The stick draws about 0.2 A even idle, which should keep most banks awake. Tell me and I'll add a keep-awake pulse to the firmware.
- **Random colours, flicker, or only the first LED works:**
  - The data wire must go to terminal `33`, and `G` must be connected. Check red, green and white are in the right terminals.
  - Make sure the pigtail is on the strip's **input** end (the arrows point away from it).
- **Magenta blinking:** the sensor isn't answering. Take off the dish and reseat the STEMMA QT cable at both ends.
- **Upload fails or no port appears:** hold **Boot** while you plug in the USB cable, then upload again. Try another cable: some only charge.
- **You can see the dots:** see [The glow](#the-glow).
- **The blade won't go into the lid's collar:** scrape any lip of squashed plastic off its bottom edge (elephant's foot).
- **The cap is stiff to screw in:** screw it in and out a few times. Check the strip's plug is pushed down the crown's hole, below the thread.
- **The crown won't snap in:** check the wide gap between its fingers is over the rib in the core. **It comes out on its own:** tell me, and I'll make the barbs bigger.
- **The strip lifts off the channel somewhere:** press it back and hold it for a few seconds. If one spot won't stay, a small dab of hot glue there holds it and peels off later.
- **It counts hits that aren't hits on the rig:** hang it from a more solid bar, shorten the cord, and run the rig tuning on the phone page.

---

## 12. Things I couldn't check from here

Adafruit's site is blocked from where I work, so a few details come from search results and photos. Check these when the parts arrive. Each one has a fix.

- **The bank's ports, and that it starts by itself.** The CAD assumes the INIU P50 has all its ports on one 53 × 26 mm end. Its four pillars sit under the corners, so the plugs can be anywhere along that end, but I couldn't measure one. It's built in for good, so it must **start by itself** and **stay on**. The bench test checks both.
- **The Mini Sparkle Motion's layout.** I couldn't open Adafruit's drawings, so I don't know exactly where its USB-C socket, terminal block and STEMMA QT socket sit. The corner seats keep the middle of every edge clear, and the right-angle USB-C cable fits whichever edge the socket is on. **When it arrives, send me a photo of both sides of the board before you print the hilt,** and I'll check the seats against it.
- **The sensor.** The firmware sets up the LSM6DSOX, LSM6DS3TR-C and MPU-6050 from their datasheets, but I couldn't run it on a real one. The bench test prints which sensor it found and shows the tilt and taps live.
- **How the strip takes the bend.** The core is 27 mm across under the strip, a tight bend for a 144/m strip. The channel test checks it. If LEDs lift or fail there, tell me and I'll make the core fatter, which brings the LEDs a little closer to the blade.
- **The glow at 14 mm.** Natural PETG varies by brand. The glow test checks it, and white PETG is the fallback.
- **How bright the cap looks next to the blade.** It comes from a light model, not a print. If the cap looks too dim beside the blade, tell me: the firmware can turn the blade down to match.
- **The crown's snap.** Its 3 fingers have 0.7 mm barbs. If it's too stiff or too loose, tell me and I'll change them.
- **The charging socket's depth.** The CAD allows about 26 mm behind the wall for the socket's body before its cable turns.
- **The switch box size.** The shelf takes a box of about 36 × 12 × 14 mm, which is typical for inline USB switches.
- **The strip's input lead.** It runs from the bottom of the spiral, down the core and the side of the bank, to the board: about 8 cm. The strip's own lead and the JST SM pigtail reach easily.
- **The strip's width.** BTF's 144/m IP30 strip is 12 mm wide, and the channel is made for that. Check with the channel test.
- **The clearances.** The blade's glue gap is 0.3 mm each side and the cap's thread has 0.3 mm of play, which suit PETG on the 5M. The socket test and the cap test check them.
- **Falls on hard ground.** When it tips over, it lands on a corner of the hilt and the rim of the cap. PETG is tough, but on concrete, check the cap after the first few sessions.

---

## 13. Reference

**Size and weight:**
- Height 404 mm (15.9 in).
- Hilt: 80 mm across the flats, 91 mm across the corners, 152 mm tall with the dish and lid.
- Blade: Ø64 mm (2.5 in) outside, 2.2 mm wall, 216 mm (8.5 in) long, from the lid to the divider.
- Divider or open ring: Ø80 mm, 3 mm thick.
- Cap: Ø80 mm, 35 mm tall, 2.2 mm walls, with the V 0.8 mm deep in its top.
- About 690 g, with the centre of gravity 159 mm up. The power bank is about 160 g of that.

**The spiral:**
- 144 LEDs in 11.5 turns, about 12.8 LEDs a turn, 19.7 mm from one turn to the next.
- LEDs 0–128 light the blade. 129 and 130 sit level with the divider and stay dark. 131–143 light the cap (the cap zone in the firmware).
- The LEDs' tops sit at a radius of 15.6 mm. The blade's inside is at 29.8 mm, a 14.2 mm gap, and the cap's inside is at 37.8 mm.

**Stability (from the CAD masses):**
- Tips past 10.2°. A slap of 0.10 N·s at 300 mm knocks it over.
- Wind to blow it over: 26 km/h bare, 33 km/h on the grass pad.
- On the rig: swings at 0.87 Hz. A 0.1 N·s slap 300 mm under the pivot starts it at about 28°/s. A 0.1 m/s jolt of the bar gives about 18°/s.

**Power:**
- The strip is capped at 1.5 A in firmware, so a lit target runs at about a third of full brightness. That's still bright.
- Idle: about 28 hours on a full 10,000 mAh bank. Drills (a stick lit half the time): about 7 hours.

---

## 14. Changing the design

- **CAD:** [`stick3.scad`](stick3.scad) (OpenSCAD 2021.01 or newer). It uses the grass pad and rig kit from `../stick/stick.scad` and the V from `../cad/pod.scad`.
- **Rebuild the STLs and the viewer's meshes:** `python3 tools/build_stick3.py` (from `reaction-pod`).
- **Check the fits:** `python3 tools/check_stick3.py`. It checks that no parts clash, with the divider and with the open ring, that the blade's foot fits the lid's socket with a glue gap each side, that the cap screws in and out and holds, that the divider drops over the crown, the print sizes, and the mass, tipping angle, wind and rig swing.
- **Check that nothing needs supports:** `python3 tools/check_layers.py stick3/stl/print/*.stl`. It slices each print into 0.2 mm layers and lists anything a layer would have to print in mid-air. It also lists the two long bridges, which PETG prints with no support: 30 mm over the switch window and 21 mm over the strip slot in the crown. The grass pad's washer pocket is roofed on top of the washer, after the pause.
- **Redraw the cutaways:** `python3 tools/section_stick3.py`.
- **Firmware tests:** see [`firmware/test/README.md`](firmware/test/README.md).
- **Updating the firmware later:** take off the dish (4 screws), snip the cradle's zip ties and pull the USB joint apart. Plug the short cable's USB-A end into your computer (with an adapter if it only has USB-C) and upload. Use new zip ties when you put it back.

![The kit, laid out](images/stick3_kit.jpg)
