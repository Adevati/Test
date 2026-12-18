# Timing Gate: Quick Start

**Two gates. One tablet. Run, and your time pops up.**

Set aside about an hour the first time. After that, setup at the track takes 5 minutes.

---

## What you need

**For each gate (you have 2):**

| Part | How many |
|---|---|
| Printed box and lid (one lid says START, one says FINISH) | 1 each |
| Printed bank holder | 1 |
| ESP32 board | 1 |
| TF-Luna sensor and its cable | 1 |
| Anker power bank | 1 |
| Short USB cable (big USB-A end, small USB-C end) | 1 |
| ¼"-20 nut | 1 |
| M3 × 10 screws (for the lid) | 4 |
| Small screws, M2, about ¼ in long (old-laptop screws are fine) | 6 |
| Zip ties | 2 |
| Tripod | 1 |

**Also:**

- small Phillips screwdriver
- a drill and a **1/16 in** bit, a bit of tape, and a fine marker
- flush cutters (side cutters)
- super glue (gel is easiest)
- a computer with **Chrome** or **Edge** (only once, to load the software)
- the tablet
- the file **`gate-timer.bin`** (in `firmware/bin/`)

---

# Part A: Get ready (once, at the kitchen table)

## A1. Charge

Charge both power banks until they're full.

## A2. Load the software (do this for each board)

1. On the computer, open **Chrome** or **Edge**.
2. Go to **espressif.github.io/esptool-js**
3. Plug the board into the computer with a USB cable.
4. Click **Connect**. Pick the port that shows up (it's called **CP210x** or **USB Serial**).
5. Set **Flash Address** to **`0x0`**. Choose the file **`gate-timer.bin`**.
6. Click **Program**. Wait about 30 seconds until it finishes.
7. Unplug the board. Do the next board.

> **No port shows up?** Try another cable (some only charge), or install the
> **"CP210x" driver** from Silicon Labs.
>
> **"Failed to connect"?** Hold the board's **BOOT** button, click **Connect**, and let go after 2 seconds.

## A3. Wire the sensor to the board (do this for each gate)

Push 4 of the sensor cable's sockets onto the board's pins:

![Wiring: pin 1 to VIN, pin 2 to TX2, pin 3 to RX2, pin 4 to GND](docs/img/quickstart/wiring.svg)

| Sensor pin | Board pin |
|---|---|
| **1** | **VIN** (or 5V) |
| **2** | **TX2** (or 17) |
| **3** | **RX2** (or 16) |
| **4** | **GND** |
| 5 and 6 | nothing, leave them hanging |

> **Careful:**
>
> - Go by the **pin numbers**, not the wire colours. Colours differ between sellers.
> - **Check pins 1 and 4 twice** before you plug in power.
> - **Never** connect pin 5 to GND.

## A4. Table test (10 minutes)

Do this before anything goes in a box. Lay the boards pins-up, or on their foam.

**Aim both sensors at open space more than 7 ft away**, across the room or down a hallway. A wall or cabinet that's closer looks like someone standing in the beam: the blue light stays on and waving does nothing.

1. **Plug in the first gate.** Short cable from the board to its power bank.
   (Bank stays dark? Press its button once.)
   - Wait until the blue light **blips twice** every 2 seconds.
2. **Plug in the second gate.** Wait 10 seconds, then label them:
   - The one that **blips twice** every 2 seconds is your **FINISH** gate. Stick a piece of tape on it that says FINISH.
   - The one that **blips once** is your **START** gate. Tape it: START.
   - The two gates decide this between them. The boards are the same, so either way is fine.
3. **On the tablet,** join the Wi-Fi **GateTimer**. The password is **gatetimer**.
   - If it says "no internet", tap **Stay connected**.
4. **Open the browser** and go to **192.168.4.1**. It says **READY**.
5. **Wave a hand** about a foot in front of the START sensor. The clock runs.
6. **Wave at the FINISH sensor.** Your time pops up.
7. **Leave both on for 30 minutes.** The **Start** and **Finish** dots at the top of the page should stay green.

> **Blue light flashes 3 times, over and over?** The board can't hear the sensor.
> Swap the sockets on **TX2** and **RX2**. It can't hurt anything.
>
> **A power bank switches itself off?** Turn on its low-power mode: press the bank's
> button **twice** (its light turns green).

The gates remember FINISH and START from now on. You can turn them on in any order.

---

# Part B: Build each box (about 20 minutes per box)

**You drill 6 small holes per box: 4 for the board, 2 for the sensor.** You hold each part in place and mark through its own holes, so the holes always line up. The box body is printed at **100 % infill** ([`docs/gate_box.md`](docs/gate_box.md)), so the screws bite wherever you drill.

**First, the small screws.**

- They must slide through the sensor's ear holes. **M2** screws do. Old-laptop screws are mostly M2 or M2.5, and M2.5 won't fit the sensor.
- About **¼ in** (6 mm) long under the head. Self-tapping screws grip best; machine screws work too.
- Use the **1/16 in** bit. Hold it behind a screw: you should see the threads stick out on both sides.
- Wrap tape round the bit **¼ in** from its tip. Stop drilling when the tape touches the plastic.

**In the pictures:** the sensor end is at the **right**. The **orange** part is the one you add in that step.

The gate with the **FINISH** tape gets the **FINISH** lid.

### Step 1: Nut

![Step 1](docs/img/quickstart/step1.png)

1. Put 3 small dots of super glue on the nut's **outside** edges. Keep glue out of the threads.
2. Press the nut into the six-sided hole in the floor, all the way down. It sits flat and doesn't turn.
3. Let it dry 10 minutes before you screw it onto a tripod.

### Step 2: Board

![Step 2](docs/img/quickstart/step2.png)

The sensor stays wired to the board. Let it hang outside the front for now.

1. Set the board on the 4 posts, **pins down**, its wires hanging between them.
   - The silver metal square goes **toward the sensor end**.
   - Push that end against the **little stop** on the front posts.
2. Mark through the board's 4 corner holes. Lift it off.
3. Drill each mark straight down, to the tape.
4. Set the board back and put in its 4 screws. **Stop as soon as they're snug.**

### Step 3: Sensor

![Step 3](docs/img/quickstart/step3.png)

1. Lay the sensor's cable down into the **slot in the front wall**.
2. Stand the sensor on the **shelf** outside, its **back flat against the wall**, plug on top, under the slot. Lenses face out.
3. Hold it there and mark through its 2 ear holes. Take it away.
4. Drill both marks straight in, to the tape.
5. Put in its 2 screws. **Snug.**

### Step 4: USB cable

![Step 4](docs/img/quickstart/step4.png)

1. Plug the small end (**USB-C**) into the board.
2. Lay the cable down into the **slot in the back wall**, so the big end hangs outside.

### Step 5: Lid

![Step 5](docs/img/quickstart/step5.png)

Letters up, the roof over the sensor. The two tabs under the lid drop into the cable slots, on top of the cables. Put in the 4 screws. **Stop as soon as they're snug.**

### Step 6: Bank holder (once, on each tripod)

![Step 6](docs/img/quickstart/step6.png)

1. Thread one zip tie through both top holes in the ribs on its back, one through both bottom holes.
2. Hold it to a tripod leg, near the top, the leg between the ribs. Pull both ties tight.
3. Drop the bank in, **ports up**. (No holder? Zip-tie the bank to the leg.)

**Done!** Build the other box the same way.

---

# Part C: At the track

![Seen from above: START gate at the start line, FINISH gate at the finish line, both on the same side, sensors facing across the lane](docs/img/quickstart/track.svg)

1. **Tripods:** screw a box onto each tripod. Snug, not tight.
2. **Place them:**
   - START gate at the start line, FINISH gate at the finish line, both on the same side of the lane.
   - Point each sensor **straight across** the lane.
   - Nothing is needed on the other side.
3. **Height:** the sensor should be **18–24 in** off the ground.
4. **Lane width:** **6 ft or less** works best. Don't go over 8 ft.
5. **Turn both gates on.** Plug each box's cable into its bank.
6. **Tablet:** join **GateTimer**, then open **192.168.4.1**.
   - **Tip:** in the browser menu, tap **Add to Home screen**. Next time it's one tap.

### Set the beam width (once for each new place)

1. Tap **Setup**.
2. Someone stands at the far side of the lane, right across from the **START** gate. (While Setup is open, this won't start the clock.)
3. In the **Start gate** box, tap **Far side = where it sees now**.
4. Do the same at the **FINISH** gate, in the **Finish gate** box.
5. Tap **Close**.

### Run!

1. Tap **Runner** to pick who's running, or tap **Add a runner**.
2. Stand just behind the start beam.
3. **Go when you're ready.** There's no countdown: the clock starts when you cross the start beam.
4. Your time **pops up** when you cross the finish beam.

To cancel a run, tap the clock **twice**.

---

# Every day

| To... | Do this |
|---|---|
| **Turn on** | Plug the USB cable into the power bank. |
| **Turn off** | Pull the cable out of the power bank. It's safe at any time: finished times are already saved. |
| **Your times** | They're saved inside the **FINISH** gate, not on the tablet. They stay there when it's off. Any phone or tablet on GateTimer sees them. |
| **Keep a copy** | Tap **Results** → **Download results**. A spreadsheet file goes to the tablet's **Downloads** folder. Open it in Google Sheets or Excel. |
| **Charge** | Lift the bank out of its holder, or charge it right there. |
| **Pack up** | Take the bank out of its holder before you fold the tripod. |
| **How long it lasts** | A full bank runs a gate for about a day. |

# If something's wrong

| Problem | Fix |
|---|---|
| Tablet can't find **GateTimer** | Turn on the FINISH gate and wait 10 seconds. |
| The page won't open | Type **192.168.4.1** exactly. If the tablet says "no internet", tap **Stay connected**. |
| Top of the page says **No start gate yet** | Turn on the START gate. |
| **Can't hear the start gate** | Move the gates closer together, or lift them off the ground. |
| **No sensor data, check its wires** | Open that box and check the 4 wires (Part A3). |
| The clock starts or stops by itself | Something is in the beam (a cone, a bag, tall grass), or the beam is too long. Redo **Set the beam width**. |
| A gate misses runners | Point the sensor straight across. Redo **Set the beam width**. Keep the lane under 8 ft. |
| A power bank turns itself off | Press the bank's button **twice** (its light turns green). |
| Bright sun makes the tablet hard to read | **Setup** → **Sun mode**. |

More detail: [`firmware/README.md`](firmware/README.md) (software) and [`docs/gate_box.md`](docs/gate_box.md) (box).
