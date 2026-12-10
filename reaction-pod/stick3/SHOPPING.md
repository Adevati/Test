# Shopping list: 2 Light Sticks v3

Everything for two v3 sticks (the 2.5 in blade with the glowing cap): the plug-together electronics, the hardware and the filament. Nothing for the timing gate. There's **no soldering** in this build, so there's no soldering kit on this list.

Your old cart from the v2 design still has parts this build doesn't use: [section 5](#5-take-out-of-your-old-cart) lists them.

**Total: about $180–205 for both sticks** for what they need, plus filament. The charging sockets ($20) and the grass hold-down (about $16) are optional and bring it to about $215–235. Prices are estimates and move about.

**Before you check out:**
- **Adafruit only takes back unopened items** ([policy](https://www.adafruit.com/shippinginfo)). Order both sets, but open only one board and one sensor for the bench test. Keep the second set sealed until the first one passes.
- **I can't open Amazon's or Adafruit's pages from here, only search results.** The Amazon items below are searches: check each listing against the notes.
- For each Amazon item, check two things in the cart:
  - the delivery date is **Dec 13 or sooner**
  - the listing says **"Ships from Amazon"**
- Tick the boxes as you go: GitHub shows them as checkboxes. There's a tick-off page too: [shopping.html](shopping.html).

**You already have:** carabiners, straps, paracord, USB-C phone chargers, a screwdriver set, the Adventurer 5M with its 0.4 mm nozzle, and a phone. Nothing below repeats them.

---

## 1. From Adafruit (one order)

Adafruit usually ships within 1–2 business days from New York ([shipping](https://www.adafruit.com/shipping)).

- [ ] **2 × Adafruit Sparkle Motion** (product 6100): [$24.95 each](https://www.adafruit.com/product/6100)
  - The brain: an ESP32 board made for LED strips, with Wi-Fi, screw terminals for the strip, a built-in 5 V level shifter and a STEMMA QT socket for the sensor.
  - Stock varies at other shops. If Adafruit is out, search Amazon for "Adafruit Sparkle Motion 6100": it's listed in Europe as B0F7H3YW29, but I couldn't confirm a US listing.
- [ ] **2 × Adafruit MPU-6050, STEMMA QT** (product 3886): [$12.95 each](https://www.adafruit.com/product/3886)
  - The motion sensor. It plugs into the board, with no soldering.
- [ ] **2 × STEMMA QT cable, 200 mm:** about $1 each. Search Adafruit for "STEMMA QT cable 200mm".
  - The sensor doesn't come with one. 200 mm reaches from the sensor in the base to the board on the wall.
- [ ] **2 × USB-C round panel-mount extension, 30 cm** (product 4218): [$9.95 each](https://www.adafruit.com/product/4218)
  - The charging socket on the back of the hilt. Its plug goes into the power bank, so you charge the stick without opening it.
  - It fits a 21.5–27 mm hole in a panel up to 16 mm thick ([Core Electronics](https://core-electronics.com.au/usb-c-round-panel-mount-extension-cable-30cm.html)). The hilt's hole is 22.2 mm.
  - **To save $20:** skip these, and charge by taking the dish off (4 screws) and plugging a charger into the bank from below.
- Shipping: about $10.

**Adafruit: about $88 with shipping,** or $108 with the charging sockets.

---

## 2. From Amazon: electronics

- [ ] **BTF-LIGHTING WS2812B LED strip, 1 m × 2:** [B01CDTEJR0](https://www.amazon.com/dp/B01CDTEJR0), about $16–22 each
  - On the listing, choose **144 LEDs/m, 1 m, IP30, 5 V**. Not the "ECO" version.
  - **White PCB** if it's offered: light that bounces back off the blade's inside reflects off a white strip, so the glow is brighter and more even. Black works too.
  - **Don't cut it.** It winds round the core and on into the cap in one piece, so it stays returnable until the bench test passes.
- [ ] **Anker 321 power bank (PowerCore 5K) × 2:** [search](https://www.amazon.com/s?k=Anker+321+PowerCore+5K), about $16–20 each
  - Check: **5000 mAh**, about **97 × 46 × 22 mm** ([Anker specs](https://service.anker.com/product-description/a085g000004xeYYAAY)), with a USB-A port and a USB-C port.
  - The hilt is made for that size. A different bank won't fit.
  - **Buy it new, sold by Anker or Amazon:** not "renewed", and not from another seller.
  - Anker recalled one batch of this model in 2024, made in March and April 2023, because the cells could overheat ([Android Authority](https://www.androidauthority.com/anker-321-power-bank-recall-3450049/), [Health Canada](https://recalls-rappels.canada.ca/en/alert-recall/anker-321-power-banks-powercore-5k-recalled-due-potential-fire-hazard)). New stock should be fine. The day they arrive, check each serial number on Anker's recall form, and send back any it flags.
  - If only other sellers have it, don't buy it: tell me, and I'll fit the hilt to another bank.
- [ ] **Short USB-A extension with an on/off switch, 2-pack:** [search](https://www.amazon.com/s?k=usb+a+extension+cable+on+off+switch+short), about $7–9
  - The stick's power switch. A push button in a small box on the cable.
  - Check: the box is about **36 × 12 × 14 mm** or smaller, and the cable is **30 cm (1 ft) or shorter**.
- [ ] **Short USB-A to USB-C cable with a right-angle C end, 2-pack:** [search](https://www.amazon.com/s?k=short+usb+a+to+usb+c+cable+right+angle+2+pack), about $8
  - About 15–30 cm long. It runs from the switch cable to the board.
  - The right-angle end fits whichever edge of the board its USB-C socket is on.
  - Check it's a **data** cable, not charge-only: you'll use it to update the firmware later.
- [ ] **3-pin JST SM pigtails:** [search](https://www.amazon.com/s?k=BTF-LIGHTING+JST+SM+3+pin+pigtail), about $7–8
  - One clicks into each strip's input plug. Its bare wires go into the board's screw terminals.
  - Buy a pack with both halves (male and female), so one of them fits the strip.

**Amazon electronics: about $86–109.**

---

## 3. Hardware

- [ ] *Grass pad only:* **10 × 3 mm neodymium disc magnets:** a pack of 20 or more ([search](https://www.amazon.com/s?k=10mm+x+3mm+neodymium+disc+magnets)), about $8
  - 3 per stick, for the grass pad. Any grade works. The size must be exactly **10 × 3 mm**.
- [ ] *Grass pad only:* **6 in landscape staples, 11 gauge:** AAGUT [B09SYY7992](https://www.amazon.com/dp/B09SYY7992), about $6.50
  - 3 per grass pad. Or any garden centre.
- [ ] **Small zip ties, about 100 mm (4 in) long and 2.5 mm wide:** about $3–5
  - 4 per stick: 2 for the USB joint, 1 for the switch and 1 for the sensor. Take spares.
- From the hardware store, the metric bins (M3-0.5 thread):
  - [ ] **14 × M3 × 10 mm Phillips pan-head screws:** 6 per stick and 2 spare (4 hold the dish, 2 hold the lid). About $3–5. If you already bought some with the gate's 8, you need 14 on top of those.
  - [ ] *Grass pad only:* **2 × ½ in × 2 in zinc-plated steel fender washers,** 1 per grass pad. **Not stainless:** take a magnet to the store. It must snap on hard.

**Hardware: about $8 for the screws and zip ties,** and about $16 more for the grass pad's magnets, staples and washers.

---

## 4. Filament

Not in the total. The stock 0.4 mm nozzle prints all of it.

- [ ] **Elegoo black PETG, 1 kg (your pick):** about $15. The sticks use about 400 g (hilts, dishes, lids and dividers), and the two grass pads about 120 g more. The gate boxes are white, so they don't use it.
- [ ] **Natural PETG, 1 kg:** about $15–20. The blades, caps, cores and crowns use about 480 g, with the test pieces and the open rings.
  - **Natural, not clear.** Natural PETG is undyed and prints milky, which is what spreads the light into a glow. Look for "natural" in the colour name. Crystal-clear or "transparent" PETG prints more see-through, so the strip would show.
  - It replaces the Elegoo clear PETG in your old cart.
- [ ] **Sunlu TPU 95A (your pick):** about $20. A few grams, for the two foot rings. Skip it if it came with the gate order.
- [ ] **A glue stick,** for the build plate.
- [ ] *Optional:* **White PETG,** only if the glow test shows the bands more than you like. If you bought Sunlu white PETG for the gate boxes, use that for a second glow test.
- [ ] *Optional:* **Spare 0.4 mm Adventurer 5M nozzle** ([B0D4YJM7FS](https://www.amazon.com/dp/B0D4YJM7FS)), about $10. Insurance if the year-old nozzle is partly clogged. Not 0.6 mm, not hardened.

---

## 5. Take out of your old cart

The v2 design's parts. The v3 sticks don't use any of them, and the new timing gate doesn't either. If any already arrived, send it back unopened.

- [ ] Seeed XIAO ESP32-C3 3-pack: the Sparkle Motion replaces it.
- [ ] XINLANTECH 18650 cells: the Anker power bank replaces them.
- [ ] HiLetgo GY-521 sensors: the Adafruit MPU-6050 replaces them.
- [ ] KCD11 rocker switches: the USB switch cable replaces them.
- [ ] The resistor kit.
- [ ] The 26 AWG and 22 AWG silicone wire, and the heat-shrink.
- [ ] The Gorilla epoxy, thin CA glue and foam tape.
- [ ] The WEP 926LED soldering station, HUAREW solder and flux pen: nothing in the sticks or the gate needs soldering now.
- [ ] Elegoo clear PETG: natural PETG instead (section 4).
- [ ] Hardware store: the ¾ in PVC, and the M3 × 35 screws and nuts.
