# Timing gate shopping list

A start gate and a finish gate, and an old tablet that shows the result.
Nothing gets cut or soldered: every part plugs in, so anything that fails can go back.
The gate boxes are ready to print: [`docs/gate_box.md`](docs/gate_box.md).

Tick-off version: `docs/shopping.html` (also published as a private page).

**Before you pay:**

- These links come from search results only, not from Amazon's own pages.
- Check each item marked **check listing** against its notes.
- Check each item says "Ships from Amazon" and has a delivery date you're happy with.
- Make sure returns are allowed. Keep the boxes until the first bench test passes.
- Prices are approximate.

**Roughly $185 in all** with the Amazon Basics tripods, or about $155 with $7 tripods that pass the checks under Stands.

## Both gates

The start gate and the finish gate use the same parts.

| Item | Qty | ≈ Cost | Check |
|---|---|---|---|
| [Benewake TF-Luna LiDAR](https://www.amazon.com/dp/B086MJQSLR) (backup: [youyeetoo kit](https://www.amazon.com/dp/B088BBJ9SQ)) | 2 | $27 each | **Check listing.** Your stick cart already has one: change it to 2. In the photos, the cable's loose end must be **6 separate black sockets** (female Dupont). They push straight onto the ESP32's pins. |
| [ESP32 dev boards, 3-pack](https://www.amazon.com/s?k=ESP32+WROOM-32+development+board+USB-C+30+pin+soldered+3+pack) (backup: [ShillehTek pre-soldered, CP2102, USB-C](https://shillehtek.com/products/esp32-wroom-dev-board-cp2102-usb-c-presoldered)) | 1 pack | $16–20 | **Check listing.** It must say **ESP32-WROOM-32** (not S2, S3 or C3), **pins already soldered**, and USB-C. 30-pin or 38-pin both work. One per gate, plus a spare. |
| [Anker 313 Power Bank (PowerCore 10K)](https://www.amazon.com/s?k=Anker+313+Power+Bank+PowerCore+10K+A1229) | 2 | $18–22 each | **Check listing.** Model **A1229**: 149 × 68 × 14 mm, 10,000 mAh, with a USB-A port. It is not on Anker's recall list. (The Anker 321 in the first version of this list was recalled.) Any 5,000–10,000 mAh bank **with a USB-A port** also works; send me its size, and I'll size the bank holder to whatever you buy. Skip wireless and MagSafe banks. |
| [Short USB-A to USB-C cables, 3-pack](https://www.amazon.com/s?k=short+USB+A+to+USB+C+cable+1+ft+data+sync+3+pack) | 1 pack | $8–10 | Must say **data** or **sync**. Use these, not C-to-C: some of these boards don't power up from a C-to-C cable. |

## Cheap insurance

| Item | ≈ Cost | Why |
|---|---|---|
| [Dupont jumper wire kit (M-F, M-M, F-F)](https://www.amazon.com/s?k=ELEGOO+120pcs+dupont+jumper+wire) | $7 | It rescues a TF-Luna cable that ends in pins or is too short. |
| [JST GH 1.25 mm 6-pin to female Dupont cable](https://www.amazon.com/s?k=JST+GH+1.25mm+6+pin+to+dupont+female+cable) | $7–9 | It rescues a TF-Luna that comes without the right cable. Skip it if both TF-Luna listings clearly show the socket cable. |
| [USB-C to USB-A adapter](https://www.amazon.com/s?k=USB+C+male+to+USB+A+female+adapter) | $5 | Only if your computer has nothing but USB-C ports. |

## Stands

[Amazon Basics 50-inch lightweight tripod](https://www.amazon.com/s?k=Amazon+Basics+50+inch+lightweight+tripod): 2 at about $20–25 each.

**A $7 phone tripod works too.** The box on top weighs only about 4 oz (the bank rides on a leg), so it needs just three things:

1. **Height:** the top reaches at least 18 in with the legs spread.
   - Many $7 tripods are 6–12 in tabletop ones, and those are too low.
   - A 40–50 in phone tripod, part extended, is right.
2. **A standard ¼"-20 screw on top.** A phone clamp is fine if it unscrews and leaves that screw behind.
3. **A head that locks firmly**, so the box stays level, and legs that spread wide enough not to tip if a runner brushes them.

- With the legs closed, it stands about 16 in tall, so the beam sits at 18–24 in (shin to knee). That works best on grass.
- A 6 in tabletop tripod puts the beam too close to the grass.
- Your Bosch tripod can hold one gate if it goes down to about 2 ft. Then buy one tripod and a 5/8"-11 to ¼"-20 adapter.

## Hardware store and printing

| Item | ≈ Cost | Notes |
|---|---|---|
| 3 × ¼"-20 hex nuts | $1 | One locks into each gate box so it screws onto a tripod, plus a spare. |
| 8 × M3 × 10 mm Phillips pan-head screws | $3 | Four per box, for the lid. |
| 12 × M2 × 6 mm pan-head screws, self-tapping | $0–9 | Six per box: 4 hold the board, 2 the sensor. A kit sold as "M2 self tapping screws, pan head" is easiest. Machine screws (old-laptop screws) work too. Not #2 sheet-metal screws: at 2.2 mm they won't pass the sensor's holes. M2 × 12 also works, with 8 M2 nuts as spacers on the sensor screws ([`docs/gate_box.md`](docs/gate_box.md)). |
| 1/16 in drill bit | $0–3 | For the pilot holes you drill for those screws. Any hand drill or pin vise. |
| 4 zip ties, 8 in or longer | $0–3 | Two per tripod, for the bank holder. |
| 1 × 5/8"-11 female to ¼"-20 male tripod adapter | $5–8 | Only if a gate goes on the Bosch tripod (or any tripod with a 5/8" screw). |
| Natural PETG | — | About 175 g: 145 g for both boxes and lids, 30 g for the two bank holders. No PLA: it sags in a hot car. |

## Changes to your stick cart

These apply if you're still building the sticks. If you're not, empty that cart except the TF-Luna and the white PETG.

- **Change:** the TF-Luna to 2.
- **Remove** these gate parts:
  - 16 × 16 LED panels
  - Sanwa arcade button
  - 3-pin JST SM extension
  - USB-A to bare-wire cable
  - Wago 221-415 connectors
  - 20,000 mAh power bank
  - 1N4001 diodes
- **Hardware store:**
  - Skip the rebar stake and the 10 ft pipe. The sticks need only about 20 in of ¾ in PVC, so a 2 ft length is enough.
  - Buy 2 M3 × 35 screws and 2 nuts instead of 8.
- **Keep everything else.** The third XIAO becomes a spare. The soldering kit is now for the sticks only.

## From this chat's first design

Remove any of these you added to a cart. The one-post scoreboard is replaced.

- P10 LED modules
- 74HCT245 chip and socket, prototype boards, headers, shrouded box headers and ribbon cable
- 30 mm arcade buttons
- Steel flat bars, PVC pipe and rebar
- USB-A bare-wire cable, Wagos and solid-core wire
- Pinecil, USB-C charger, iron stand and solder

## Later, not now

- **Tablet hood and stand:** on hold. The Lenovo tablet's own case and stand will do for now.
- **LED result board:** an Adafruit Sparkle Motion (about $25) plus BTF 16 × 16 panels ($45–55 for two), with screw terminals and no soldering. It listens to the same radio messages as the tablet.
- **More gates:** a split gate is one more TF-Luna, power bank, cable and tripod, about $60–75. The spare ESP32 covers the first one.

**You already have:**

- the old tablets
- a computer to load the gate software over USB
- the 3D printer
- USB chargers
- a small Phillips screwdriver
- super glue, to hold the tripod nut in each box
