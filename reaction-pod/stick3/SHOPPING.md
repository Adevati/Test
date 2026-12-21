# Shopping list: 2 Light Sticks v3

Everything for two v3 sticks (the 2.5 in blade with the glowing cap): the plug-together electronics, the hardware and the filament. Nothing for the timing gate. There's **no soldering** in this build, so there's no soldering kit on this list.

Your old cart from the v2 design still has parts this build doesn't use: [section 5](#5-take-out-of-your-old-cart) lists them.

**Total: about $185–205 for both sticks** for what they need, plus filament. The charging sockets ($20) and the grass hold-down (about $16) are optional and bring it to about $225–240. Prices are estimates and move about.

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

- [ ] **2 × Adafruit Mini Sparkle Motion, with the terminal block already soldered on** (product 6314): about $19.95 each
  - The brain: a small ESP32 board made for LED strips, with Wi-Fi, a screw terminal block for the strip, a built-in 5 V level shifter and a STEMMA QT socket for the sensor.
  - **Get 6314, not 6160.** 6160 is the same board without the terminal block, so it needs soldering.
  - It replaces the bigger Sparkle Motion (6100), which is out of stock.
- [ ] **2 × Adafruit LSM6DSOX 6-axis motion sensor, STEMMA QT** (product 4438): about $11.95 each
  - The motion sensor. It plugs into the board, with no soldering.
  - If it's out of stock, get the **LSM6DS3TR-C** (product 4503, about $9.95) instead. The firmware works with either, and with the MPU-6050 (3886) if that comes back.
  - **Not the LSM6DSO32:** it looks the same to the firmware, but every reading would come out half size.
- [ ] **2 × STEMMA QT cable, 300 mm** ("QT to QT Cable – 300mm Long"): $1.25 each
  - The sensor doesn't come with one. It runs from the sensor at the bottom of the hilt to the board about 6 cm higher up. The spare length folds up beside the bank's plugs.
  - 200 mm also works, if it's back in stock. **50 mm is too short.**
- [ ] **2 × USB-C round panel-mount extension, 30 cm** (product 4218): [$9.95 each](https://www.adafruit.com/product/4218)
  - The charging socket on the back of the hilt. Its plug goes into the power bank, so you charge the stick with your USB-C laptop charger without opening it.
  - It fits a 21.5–27 mm hole in a panel up to 16 mm thick ([Core Electronics](https://core-electronics.com.au/usb-c-round-panel-mount-extension-cable-30cm.html)). The hilt's hole is 22.2 mm.
  - **Optional, but worth it.** Without it you charge by taking the dish off (4 screws) and plugging the charger into the bank from below, every time.
  - **You bought a different one:** a 2-pack of small panel sockets with an M11 thread and a 15 cm cable. The halo ring's base is made for those. The stick's hilt hole is sized for the 4218, so it would need changing for them.
- Shipping: about $10.

**Adafruit: about $76 with shipping,** or $96 with the charging sockets.

---

## 2. From Amazon: electronics

- [ ] **BTF-LIGHTING WS2812B LED strip, 1 m × 2:** [B01CDTEJR0](https://www.amazon.com/dp/B01CDTEJR0), about $16–22 each
  - On the listing, choose **144 LEDs/m, 1 m, IP30, 5 V**. Not the "ECO" version.
  - **White PCB** if it's offered: light that bounces back off the blade's inside reflects off a white strip, so the glow is brighter and more even. Black works too.
  - **Don't cut it.** It winds round the core and on into the cap in one piece, so it stays returnable until the bench test passes.
- [ ] **2 × INIU Pocket Rocket P50 power bank, 10,000 mAh:** [search](https://www.amazon.com/s?k=INIU+P50+10000mAh+power+bank), about $22 each
  - Check: model **P50**, **10,000 mAh**, about **83 × 52 × 26 mm** (3.3 × 2.0 × 1.0 in), with a **USB-A port** as well as its USB-C ports.
  - The hilt is made for that size. A different bank won't fit.
  - Any colour.
  - **Buy it new, sold by INIU or Amazon:** not "renewed", and not from another seller.
  - It runs a stick for about 28 hours switched on and waiting, or about 7 hours of non-stop drills.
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

**Amazon electronics: about $98–113.**

---

## 3. Hardware

- [ ] *Grass pad only:* **10 × 3 mm neodymium disc magnets:** a pack of 20 or more ([search](https://www.amazon.com/s?k=10mm+x+3mm+neodymium+disc+magnets)), about $8
  - 3 per stick, for the grass pad. Any grade works. The size must be exactly **10 × 3 mm**.
- [ ] *Grass pad only:* **6 in landscape staples, 11 gauge:** AAGUT [B09SYY7992](https://www.amazon.com/dp/B09SYY7992), about $6.50
  - 3 per grass pad. Or any garden centre.
- [ ] **Small zip ties, about 100 mm (4 in) long and 2.5 mm wide:** about $3–5
  - 5 per stick: 2 for the USB joint, 1 for the switch, 1 for the sensor and 1 to bundle the sensor cable's spare length. Take spares.
  - **Halo rings instead:** 11 per ring, to tie each cable down near its plug. A pack of 100 covers both rings, with spares for re-tying.
- [ ] *Halo rings only:* **Long zip ties, 8 in, 40 lb, no wider than 4 mm (0.16 in):** about $5 a pack
  - 2 per ring, for the bank strap: it runs about 14 cm from anchor to anchor, too far for 4 in ties.
  - 50 lb and heavy-duty ties are about 4.8 mm wide: too wide for the ring's anchors.
  - Get black ones marked UV or outdoor, and the same pack covers the timing gates' 4 long ties too.
  - No long ties? Chain 3 small ones per ring instead (the ring guide's step 7).
- [ ] **2-part epoxy,** a slow-setting one (20–30 minutes to work) if they have it: about $6–8, hardware store or Walmart. It glues each blade into its lid. Epoxy fills the 0.3 mm gap and takes knocks better than super glue ([Hackaday's PETG glue test](https://hackaday.com/2025/01/30/comparing-adhesives-for-gluing-petg-prints)).
- From the hardware store, the metric bins (M3-0.5 thread):
  - [ ] **14 × M3 × 10 mm Phillips pan-head screws:** 6 per stick and 2 spare (4 hold the dish, 2 hold the lid). About $3–5. If you already bought some with the gate's 8, you need 14 on top of those.
  - **Halo rings instead:** per ring, **4 × M3 × 10 flat-head (countersunk)** for the striker and **2 × M3 × 10 pan-head** for the switch clamp.
  - [ ] *Grass pad only:* **2 × ½ in × 2 in zinc-plated steel fender washers,** 1 per grass pad. **Not stainless:** take a magnet to the store. It must snap on hard.

**Hardware: about $15 for the screws, zip ties and epoxy,** and about $16 more for the grass pad's magnets, staples and washers.

---

## 4. Filament

Not in the total. The stock 0.4 mm nozzle prints all of it.

- [ ] **Elegoo black PETG, 1 kg (your pick):** about $15. The sticks use about 400 g (hilts, dishes, lids and dividers), and the two grass pads about 120 g more.
  - **Halo rings instead:** two rings and the gate's 2 grids use about 858 g ([disc/README.md](../disc/README.md#filament-two-rings-and-the-timing-gate)). The gate's backs, box and lid then go in natural PETG.
- [ ] **Natural PETG, 1 kg:** about $15–20. The blades, caps, cores and crowns use about 480 g, with the test pieces and the open rings.
  - **Natural, not clear.** Natural PETG is undyed and prints milky, which is what spreads the light into a glow. Look for "natural" in the colour name. Crystal-clear or "transparent" PETG prints more see-through, so the strip would show.
  - It replaces the Elegoo clear PETG in your old cart.
- [ ] **TPU 95A, 1 kg (Sunlu or similar):** about $20. **You don't have it yet.**
  - The sticks' two foot rings take a few grams, and the halo rings' 8 feet about 25 g.
  - If you might print the halo ring's TPU diffuser (about 70 g each), buy **clear or translucent** TPU: it does for the feet too.
- [ ] **A glue stick,** for the build plate.
- [ ] *Optional:* **White PETG,** only if the glow test shows the bands more than you like. If you bought Sunlu white PETG for the gate boxes, use that for a second glow test.
- [ ] *Optional:* **Spare 0.4 mm Adventurer 5M nozzle** ([B0D4YJM7FS](https://www.amazon.com/dp/B0D4YJM7FS)), about $10. Insurance if the year-old nozzle is partly clogged. Not 0.6 mm, not hardened.

---

## 5. Take out of your old cart

The v2 design's parts. The v3 sticks don't use any of them, and the new timing gate doesn't either. If any already arrived, send it back unopened.

- [ ] Seeed XIAO ESP32-C3 3-pack: the Mini Sparkle Motion replaces it.
- [ ] XINLANTECH 18650 cells: the INIU power bank replaces them.
- [ ] HiLetgo GY-521 sensors: the Adafruit motion sensor replaces them.
- [ ] KCD11 rocker switches: the USB switch cable replaces them.
- [ ] The resistor kit.
- [ ] The 26 AWG and 22 AWG silicone wire, and the heat-shrink.
- [ ] The Gorilla epoxy, thin CA glue and foam tape.
- [ ] The WEP 926LED soldering station, HUAREW solder and flux pen: nothing in the sticks or the gate needs soldering now.
- [ ] Elegoo clear PETG: natural PETG instead (section 4).
- [ ] Hardware store: the ¾ in PVC, and the M3 × 35 screws and nuts.
