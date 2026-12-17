# Gate Timer software

One program runs on every gate: a TF-Luna LiDAR on an ESP32 dev board, powered by a small USB power bank.

- **Finish gate:** the first gate you switch on becomes the finish gate.
  - It makes a Wi-Fi network called **GateTimer** for the tablet.
  - It runs the clock and keeps the results.
- **Start gate:** the next gate switched on becomes the start gate.
- **Split gates:** any more gates become Split 1, 2 and 3.

Each gate remembers its job, so this setup happens once.

The tablet shows a scoreboard-style page:

- big red digits that run during the run
- the result, which flashes at the finish
- a gold **NEW PERSONAL BEST!** banner when a runner beats their best
- a list of runs and best times for each runner, kept on the finish gate even after it's switched off:
  the last 1,000 runs and up to 32 runners
- a **Download results** button that saves everything to the tablet as a spreadsheet file

| Folder | What's in it |
|---|---|
| `bin/` | Ready-to-flash files: no Arduino install needed |
| `Gate/` | The Arduino sketch (open `Gate/Gate.ino`) |
| `web/` | The tablet page (`index.html`) and the script that packs it into `Gate/page.h` |
| `gate_tests/` | Tests that run on a PC |
| `TimingGate/` | The old one-post scoreboard firmware, kept for reference |

## 1. Wiring: 4 wires, no soldering

The TF-Luna's cable ends in 6 sockets. Push 4 of them onto the ESP32's pins:

| TF-Luna pin | Signal | ESP32 pin |
|---|---|---|
| 1 | +5 V | **VIN** (some boards say **5V**) |
| 2 | RXD | **GPIO17** (often labelled TX2 or D17) |
| 3 | TXD | **GPIO16** (often labelled RX2 or D16) |
| 4 | GND | **GND** |
| 5 | CONFIG | nothing. **Never connect it to GND**: that switches the sensor to I²C. |
| 6 | (not used) | nothing |

- **Check pins 1 and 4 twice before you power it up.** Wire colours differ between sellers, so go by the pin numbers in the listing or on the sensor.
- Swapping pins 2 and 3 does no harm: the gate just reports no sensor data. Swap them back and it works.
- The two loose sockets (pins 5 and 6) are insulated, so leave them hanging.

## 2. Loading the software

Do this once for each ESP32. You can do it before the sensors arrive.

### Easiest: from a web browser, nothing to install

1. On a computer, open **Chrome or Edge** and go to <https://espressif.github.io/esptool-js/>.
2. Plug the ESP32 into the computer with one of the USB-A to USB-C cables.
3. Click **Connect** and pick the port that appears (it may be called CP210x, CH340 or USB Serial).
4. Set **Flash Address** to `0x0` and choose the file `bin/gate-timer.bin`. Click **Program** and wait about 30 seconds.
5. Unplug the board. Repeat for the other boards.

If no port appears, the computer needs the board's USB driver:

- Boards with a CP2102 chip: Silicon Labs "CP210x VCP" driver.
- Boards with a CH340 chip: WCH "CH340" driver.

Windows usually installs these by itself.

**Updating later:** flash `bin/gate-timer-update.bin` at `0x10000` instead.

- It keeps each gate's job, beam range and runner names. Results are never erased by either file.
- **You don't need to open the box.** The board's USB cable already comes out of the back: unplug it from the power bank and plug that end into the computer.
- Update every gate, so they all run the same version.
- The first time the finish gate starts on a version that stores results differently, it converts the saved results. Nothing is lost.

### Or: Arduino IDE

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. In **Settings → Additional boards manager URLs**, add:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. In **Boards Manager**, install **esp32 by Espressif Systems**.
4. Open `Gate/Gate.ino`, choose the board **ESP32 Dev Module** and the board's port, then click **Upload**.

Nothing in the sketch needs editing. It compiles with no warnings on ESP32 Arduino core **2.0.17, 3.3.13 and 4.0.0**.

## 3. First switch-on

1. **Finish gate first.** Plug its power bank in.
   - For 3–4 seconds the blue LED flickers fast while it looks for another finish gate.
   - Then it restarts and **blips twice every 2 seconds**. That's the finish gate, and its Wi-Fi is on.
2. **Then the start gate.** It flickers for 3–4 seconds, finds the finish gate and **blips once every 2 seconds**. That's the start gate.
3. **Then label the boxes "FINISH" (2 blips) and "START" (1 blip).** They remember their jobs, so from now on you can switch them on in any order.

Label them only once both are on. A board that runs on its own after flashing makes itself the finish gate, so both may start out as finish gates. When two finish gates hear each other, the one with the higher id switches itself to start, whichever was plugged in first.

To give a gate a different job later, use the tablet (Setup → Job). Or hold the ESP32's **BOOT** button for 5 seconds to make it forget its job.

### Switching on and off

- **On:** plug the short USB cable into the power bank. If the blue LED stays dark, press the bank's button once.
- **Off:** unplug the cable from the power bank. The bank switches itself off when nothing is plugged in.
- **Pulling the plug is safe at any time.**
  - Results are saved the moment each run finishes.
  - Settings are saved as soon as you change them.
  - Only a run that's still going is lost.
- Once the gates know their jobs, switch them on in any order.
- A charged bank runs a gate for about a day, so unplug the gates between sessions.

### The blue LED

| LED | Meaning |
|---|---|
| On solid | Something is in the beam. Wave a hand to test. |
| 2 blips every 2 s | Finish gate, Wi-Fi on |
| 1 blip every 2 s | Start or split gate, hears the finish gate |
| Slow blink (1 per second) | Can't hear the finish gate: switch it on or move closer |
| Fast flicker | Looking for a finish gate (first few seconds) |
| 3 quick flashes, repeating | **No data from the TF-Luna**: check the 4 wires (section 1) |

## 4. The tablet

1. **Join the Wi-Fi:** connect to **GateTimer**, password **gatetimer**.
   - If the tablet warns that there's no internet, choose **Stay connected** or **Keep**.
   - The finish gate answers the tablet's internet check, so most tablets won't ask.
2. **Open the page:** in the browser, go to **http://192.168.4.1**.
3. **Make it an app:** add the page to the home screen.
   - iPad: Share → Add to Home Screen.
   - Android: menu → Add to Home screen.
   - It then opens full-screen with one tap.
4. **Keep the screen on:**
   - Set the tablet's screen to never sleep, or to the longest time.
   - Turn the brightness up.
   - Turn on **Sun mode** (Setup) in bright sun.

**Using it:**

- **Runner:** tap it to pick who runs next (or add a name).
- **Starting:** just run. The clock starts when the start beam breaks.
- **Finishing:** the result pops up when the finish beam breaks.
- **Cancelling:** tap the running clock twice.
- **Results:** shows each runner's best times and the newest 100 runs. Best times are kept separately for each course name (Setup → Course).
- **Download results** (at the top of Results): saves every run and best time to the tablet's **Downloads** folder as a spreadsheet file, such as `gate-results-2026-12-17.csv`.
  - It needs no internet: the file comes from the finish gate.
  - Open it in Google Sheets or Excel. Each row is one run: date, time of day, runner, course, time in seconds, splits, and "New best" or "First time". The best times follow underneath.
  - Use the browser (Chrome) or the home-screen shortcut. The small window some tablets open when you join a Wi-Fi network can't save files.
  - To get the file off the tablet, wait until it's back on your home Wi-Fi, then email it or save it to Google Drive.
- **Setup:**
  - shows each gate live
  - sets how far across the lane each beam reaches
  - switches to **one gate** mode, where one gate starts and finishes, as in a shuttle or out-and-back run

### Setting the beam range

Each gate only reacts to things closer than its range (default 6 ft 7 in, about 2 m).

1. Open Setup.
2. Have someone stand at the far side of the lane, in the beam.
3. Tap **Far side = where it sees now**. That sets the range to their distance plus 6 in.

While a tablet has Setup open, beam breaks don't start runs, so walking into place doesn't leave a stray time. A run that's already going still finishes.

Keep it under about 8 ft: in full sun, the TF-Luna reliably sees dark clothing out to about 2.5 m. Mount the gates so the beam is 18–24 in off the ground.

## 5. Bench test (kitchen table, 10 minutes)

Do this before you put the parts in the boxes ([`docs/gate_box.md`](../docs/gate_box.md)), and keep the parts' packaging until it passes.

1. Flash both boards and wire both TF-Lunas (sections 1–2).
   - Aim both sensors at open space more than 7 ft away (the default range is 6 ft 7 in). Anything closer, such as a wall, keeps the beam blocked, so a wave does nothing.
2. Power the finish gate and then the start gate from the power banks. The LEDs should show 2 blips and 1 blip.
3. Join GateTimer on the tablet and open http://192.168.4.1.
   - It should say **READY**.
   - The Start and Finish lights at the top should be green.
4. Open **Setup** and wave a hand about a foot in front of each sensor. That gate's box should go white and say **BEAM BLOCKED**.
5. **Time a run:** close Setup and wave at the start gate. The clock runs. Wave at the finish gate after a few seconds: the time pops up.
6. **Range:** leave both gates on for 30 minutes. Both should stay green. This also shows whether a power bank switches itself off at low current.

**For more detail:** connect a gate to a computer and open the Arduino IDE's Serial Monitor at **115200 baud**. It prints what the gate sees twice a second, such as `beam: clear sees 0 cm range 200 cm lidar ok`.

## 6. How the timing works, and how accurate it is

- **The beam:** each TF-Luna measures distance 250 times a second.
  - A "break" is 2 readings in a row closer than the range.
  - It's back-dated to the first of those readings, so filtering adds no delay.
  - The reading is taken by its own task, so the web page can't delay it.
- **The start signal:** the start gate radios its break to the finish gate.
  - The message carries how long ago the break happened.
  - It's repeated every 25 ms until the finish gate confirms it. A lost radio packet doesn't change the time, and a repeated one is only counted once.
- **The result:** the finish gate subtracts the start time from its own break time.
- **Expected error:** a few milliseconds.
  - Most of it comes from which part of the runner crosses each beam first: a knee or a hand.
  - That's well inside the 0.1 s goal.

**Where the results are kept:** in the finish gate's flash memory (LittleFS, 1.4 MB, of which 1,000 runs use about 52 KB).

- `/runs.log`: every run, oldest first. Each finished run is added to the end, so a save stays small (one flash block) and the gate never pauses long right after a finish. At start-up the log is trimmed to the newest 1,000 runs.
- `/bests.bin`: the best-times table, rewritten when a best time changes.
- The first version kept 100 runs in `/records.bin`. It's converted at start-up and then removed.

**Rules, all set in `Gate/config.h`:**

- A finish less than 1 s after the start is ignored.
- A start while a run is going is ignored. One runner at a time.
- A run left going for 2 minutes is cancelled. You can change this in Setup.

**For a future LED board:** the finish gate broadcasts the clock state, the time and personal-best flags twice a second (`MSG_BEACON` in `Gate/protocol.h`). A big LED board can be added later just by listening to that.

## 7. For developers

```sh
firmware/gate_tests/run_tests.sh        # timing rules, records, sensor parsing (g++)
python3 firmware/web/make_page.py       # after editing web/index.html: rebuilds Gate/page.h
python3 firmware/gate_tests/mock_hub.py # the page against a pretend finish gate, on :8000
```

`gate_tests/host/` runs the real `Gate/hub.cpp` on a PC, with the radio and LiDAR faked, so the page can be tested against the actual firmware:

```sh
cd firmware/gate_tests/host
g++ -std=gnu++17 -Istubs -I../../Gate -o host_hub host_hub.cpp ../../Gate/hub.cpp ../../Gate/core.cpp
./host_hub 8766 /tmp     # then open http://127.0.0.1:8766; /sim?x=start, /sim?x=finish
python3 test_storage.py ./host_hub   # saving, converting and downloading results
python3 test_setup.py ./host_hub     # beams don't start runs while Setup is open
```

`docs/tablet_demo/` is a hands-on demo of the tablet page that runs in any browser, with a pretend finish gate written in JavaScript (`mockgate.js`). After editing `web/index.html`, run `python3 docs/tablet_demo/make_demo.py` to rebuild its `tablet.html`.

To rebuild `bin/gate-timer.bin` after changing the sketch:

1. Compile with arduino-cli, using `--output-dir` (board `esp32:esp32:esp32`).
2. Merge the bootloader (`0x1000`), partitions (`0x8000`), `boot_app0` (`0xe000`) and the app (`0x10000`) with `esptool merge-bin --flash-mode dio`.
   - Don't pad the merged file to the full flash size. Padding would wipe the saved records whenever someone reflashes.
