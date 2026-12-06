# Shopping list: 2 Light Sticks and the timing gate

This covers everything you need for two Light Sticks, the filament and the soldering tools. The parts for the timing gate are in a separate section ([section 5](#5-timing-gate)). Some parts are shared, and those are marked.

**You already have:** a saw, a drill and bits, wire strippers, a precision screwdriver set, carabiners and straps, PLA, and the Adventurer 5M with its stock 0.4 mm nozzle. Nothing below repeats them.

**Before you check out:**
- **I couldn't open Amazon's product pages, only search results.** Every pick was chosen to be sold or shipped by Amazon. Delivery dates change daily, though, so check each one in the cart before you pay.
- For each item, check two things:
  - the delivery date is **Dec 13 or sooner**
  - the listing says **"Ships from Amazon"**
- If an item fails either check, use the **backup** listed under it, or the hardware-store option.
- Prices are approximate and move about.
- Tick the boxes as you go: GitHub shows them as checkboxes.

---

## 1. Light Stick parts (for 2)

### Electronics

- [ ] **Seeed XIAO ESP32-C3, 3-pack:** [B0DGX3LSC7](https://www.amazon.com/dp/B0DGX3LSC7), about $18
  - Two boards, plus one spare.
  - Backup: buy 2 singles, [B0B94JZ2YF](https://www.amazon.com/dp/B0B94JZ2YF), about $10 each (sold by Seeed).
- [ ] **BTF-LIGHTING WS2812B LED strip, 1 m × 2:** [B01CDTEJR0](https://www.amazon.com/dp/B01CDTEJR0), about $17 each
  - On the listing, choose **144 LEDs/m, 1 m, IP30, black PCB**.
  - Don't buy the "ECO" version.
  - Each reel gives 4 strips of 35 LEDs. Two sticks use 6 strips, which leaves 2 spare.
- [ ] **18650 cells with a protection board and plug leads, 2-pack:** XINLANTECH 2600 mAh, [B0CZY4BDN6](https://www.amazon.com/dp/B0CZY4BDN6), about $15–20
  - Backup: 2 singles, [B0D1NHXSFR](https://www.amazon.com/dp/B0D1NHXSFR).
  - The cell must be **protected** and must have **wire leads**. Never solder to a bare cell.
  - When it arrives, check that it slides through a PVC offcut by hand, and that it's **72 mm or less** long, including the board (see the [battery check](README.md#3-check-the-parts-when-they-arrive)).
- [ ] **GY-521 (MPU-6050) motion sensor, 3-pack:** HiLetgo [B078SS8NQV](https://www.amazon.com/dp/B078SS8NQV), about $6
  - Backup: [B0HDTWF4XQ](https://www.amazon.com/dp/B0HDTWF4XQ).
- [ ] **KCD11 mini rocker switches, 10 × 15 mm, 10-pack:** [B0FG2KGFJF](https://www.amazon.com/dp/B0FG2KGFJF), about $7
  - Backup: [B0HDC94R5V](https://www.amazon.com/dp/B0HDC94R5V).
  - Any 2-pin ON-OFF KCD11 (10 × 15 mm) will fit. It snaps into a 13.5 × 9 mm hole in the plate.
- [ ] **Resistor kit:** KSOPUERT 600 pcs, [B0CN6N5DC4](https://www.amazon.com/dp/B0CN6N5DC4), about $8
  - You need 330 Ω (3 per stick) and 220 kΩ (2 per stick) from it.

### Hardware

- [ ] **10 × 3 mm N52 disc magnets, 60-pack:** AplysiaTech [B0GF7RLFXR](https://www.amazon.com/dp/B0GF7RLFXR), about $9
  - You need 3 per stick.
  - Backup: any "10x3mm N52" 50-pack that ships from Amazon ([search](https://www.amazon.com/s?k=10x3mm+N52+neodymium+disc+magnets)).
- [ ] **M3 × 35 mm Phillips pan-head screws, 10-pack:** uxcell [B07P41MZ8W](https://www.amazon.com/dp/B07P41MZ8W), about $6
  - You need 1 per stick.
  - Backup: the 50-pack, [B07D42TT7B](https://www.amazon.com/dp/B07D42TT7B).
  - **The nuts and the M3 × 10 screws come from the M3 kit in [section 5](#5-timing-gate) (shared).** Buy that kit even if you build the gate later.
- [ ] **½ in × 2 in zinc-plated steel fender washers, 8-pack:** Hard-to-Find Fastener [B00KM4M94E](https://www.amazon.com/dp/B00KM4M94E), about $8
  - You need 1 per grass pad.
  - Backup: Materro 50-pack, [B076CLKHT9](https://www.amazon.com/dp/B076CLKHT9), or any hardware store.
  - **Not stainless:** take a magnet to the store. It must snap on hard.
- [ ] **6 in landscape staples, 11 gauge, 16-pack:** AAGUT [B09SYY7992](https://www.amazon.com/dp/B09SYY7992), about $6.50
  - You need 3 per pad.
  - Backup: HOOPLE 100-pack, [B07G3J6GRL](https://www.amazon.com/dp/B07G3J6GRL), or any garden centre.
- [ ] **Paracord, 50 ft:** Coghlan's [B00GPEJTR0](https://www.amazon.com/dp/B00GPEJTR0), about $8
  - **Skip it** if you have any strong cord. Each stick only needs a 40 cm loop.

### Wire, glue and tape

- [ ] **26 AWG silicone wire:** TUOFENG [B07G2LRX68](https://www.amazon.com/dp/B07G2LRX68), about $10. This is for the strip leads.
- [ ] **22 AWG silicone wire:** TUOFENG [B07G2JWYDW](https://www.amazon.com/dp/B07G2JWYDW), about $10. This is for the battery and switch.
- [ ] **Heat-shrink tubing assortment:** Ginsco 580 pcs, [B0H82FXY2P](https://www.amazon.com/dp/B0H82FXY2P), about $7
- [ ] **5-minute epoxy:** Gorilla [B001Z3C3AG](https://www.amazon.com/dp/B001Z3C3AG), about $6
- [ ] **Thin CA (super) glue:** Starbond Thin ([search](https://www.amazon.com/s?k=Starbond+thin+CA+glue)), about $8
  - Backup: any thin super glue from a store.
- [ ] **Double-sided foam tape, 1/16 in:** 3M 4496, [B000V4P6F4](https://www.amazon.com/dp/B000V4P6F4), about $10
  - **Shared:** the gate uses it too.

### From the hardware store (same day)

- [ ] **¾ in Schedule 40 PVC pipe.** A 10 ft length covers the gate pole and both stick spines (2 × 242 mm). For the sticks alone, a 2 ft length is enough.
- [ ] Washers and landscape staples, if the Amazon ones won't arrive in time.

**Sticks total: about $185.** That's for the packs, and most of them leave plenty spare for more sticks later.

---

## 2. Filament and printer parts

You have only PLA, and PLA softens in a hot car or in summer sun, so none of these parts use it. The amounts are for two sticks.

- [ ] **Black PETG, 1 kg:** Overture [B07PGYHYV8](https://www.amazon.com/dp/B07PGYHYV8), about $16
  - Uses about 240 g: the bases, plates, joints, crown faces and both grass pads.
- [ ] **Natural (clear) PETG, 1 kg:** FLASHFORGE PETG Pro Natural, [B07Y9SHSZH](https://www.amazon.com/dp/B07Y9SHSZH), about $20
  - Uses about 280 g for the glowing tubes and crowns.
  - Backups: SUNLU clear [B085TGGV3L](https://www.amazon.com/dp/B085TGGV3L), or Overture clear [B07SB761QR](https://www.amazon.com/dp/B07SB761QR).
- [ ] **TPU 95A, natural or clear:** eSUN [B07LFK16T2](https://www.amazon.com/dp/B07LFK16T2), about $25
  - Uses about 40 g, for the crown bands and foot rings.
  - Backup: Overture clear TPU, [B08BC1DX4S](https://www.amazon.com/dp/B08BC1DX4S).
- [ ] **White PETG, 1 kg, for the timing gate:** FLASHFORGE PETG Pro White, [B07Y9T8HLX](https://www.amazon.com/dp/B07Y9T8HLX), about $15
  - The gate uses under 200 g.
  - Skip it if you're not building the gate yet.
- [ ] **Spare 0.4 mm nozzle for the Adventurer 5M:** official FlashForge, [B0D4YJM7FS](https://www.amazon.com/dp/B0D4YJM7FS), about $10
  - Your stock 0.4 mm nozzle prints PETG and TPU fine, so you don't need a different size.
  - The spare is cheap insurance, in case the year-old one is partly clogged or TPU jams it. It swaps in seconds, with no tools.
  - **Don't** buy the 0.6 mm or a hardened nozzle: nothing here needs them.
- [ ] **A glue stick** (any store, for example Elmer's purple). It stops PETG bonding too hard to the build plate.

**Filament and nozzle: about $85** (about $70 without the white).

---

## 3. Soldering tools

You need these once. The gate uses the same ones.

- [ ] **FNIRSI HS-02A soldering iron:** [B0F8HBFQ7S](https://www.amazon.com/dp/B0F8HBFQ7S)
  - Backup: [B0DBLMH1HS](https://www.amazon.com/dp/B0DBLMH1HS).
  - It's USB-C powered and temperature controlled, and it heats in seconds.
  - Optional spare tips: [B0FHP5TJN7](https://www.amazon.com/dp/B0FHP5TJN7).
- [ ] **USB-C PD charger, 65–100 W:** Anker Prime 100W, [B0C4DGBHY2](https://www.amazon.com/dp/B0C4DGBHY2)
  - **Skip it** if you already have a USB-C laptop charger of 65 W or more.
  - A phone charger is too weak.
- [ ] **Iron stand with brass-wool cleaner:** AMZQWE [B09X9MVFPL](https://www.amazon.com/dp/B09X9MVFPL), about $10
- [ ] **Solder, 63/37 rosin-core, 0.8 mm:** MAIYUM 100 g, [B076QF1Y85](https://www.amazon.com/dp/B076QF1Y85), about $9
  - Or the 50 g size, [B075WB98FJ](https://www.amazon.com/dp/B075WB98FJ).
  - It contains lead, so wash your hands afterwards.
- [ ] **Multimeter (strongly recommended):** AstroAI AM33D, [B01ISAMUA6](https://www.amazon.com/dp/B01ISAMUA6), about $15
  - Use it to check for shorts before the first power-up, and to check the battery and the washer.
- [ ] **Safety glasses**, if you don't have any (any hardware store).

You don't need flux, a helping-hands stand or flush cutters: your strippers cut the wire.

---

## 4. Things you may already have

- **A USB-C data cable** for flashing the XIAOs from your computer. The charge-only cables that come with gadgets won't work.
  - A cable with a **slim plug** fits the stick's recess best when charging.
- **A phone** to run the drills. It joins the sticks' own Wi-Fi, so no internet is needed.

---

## 5. Timing gate

These parts follow the timing gate's latest design:
- one post, with the TF-LUNA sensor inside the scoreboard box
- no beeper
- an optional printed tripod adapter for hard ground

The full build guide is the timing gate README, on branch `claude/diy-run-timing-gate-iiyb47`. Its section 3 still recommends the Pinecil iron: **ignore that, and use the FNIRSI HS-02A** from [section 3](#3-soldering-tools) above.

### Parts that go into the timer

- [ ] **Benewake TF-Luna LiDAR:** DIYmall [B086MJQSLR](https://www.amazon.com/dp/B086MJQSLR), about $27
  - It includes its cable. Check that the cable has **Dupont (2.54 mm) ends**.
  - Backup: youyeetoo kit, [B088BBJ9SQ](https://www.amazon.com/dp/B088BBJ9SQ), which has Dupont ends.
- [ ] **P10 outdoor single-red LED panel, 32 × 16, × 2:** [B07CYK35LL](https://www.amazon.com/dp/B07CYK35LL)
  - Backup: [B075JFY12J](https://www.amazon.com/dp/B075JFY12J).
  - I couldn't confirm the connector from search results, so **check the listing before you buy**. It must say:
    - **single red** (not RGB)
    - **HUB12**, 16-pin (not HUB75)
    - **outdoor**
- [ ] **ESP32 dev board, USB-C, 2-pack:** AITRIP [B0HD9VJG9V](https://www.amazon.com/dp/B0HD9VJG9V). It has the CP2102 USB chip.
- [ ] **74HCT245, 5-pack:** [B08FZN8WM1](https://www.amazon.com/dp/B08FZN8WM1). It must be **HCT**, not HC.
- [ ] **DIP-20 IC socket:** Ganasome [B0CX8XM2YW](https://www.amazon.com/dp/B0CX8XM2YW)
- [ ] **30 mm arcade buttons:** EG STARTS 10-pack, [B01MU4PN41](https://www.amazon.com/dp/B01MU4PN41)
  - You also need **2.8 mm 2-pin button cables** ([search](https://www.amazon.com/s?k=2.8mm+arcade+button+cable+2+pin)).
  - Or buy 2 × Sanwa OBSF-30 instead, [B005BZ421M](https://www.amazon.com/dp/B005BZ421M).
- [ ] **Steel flat bar, 1 in × ⅛ in × 36 in, × 2:** hardware store
  - It must be plain steel: not aluminium, and not stainless.

### Small parts

- [ ] **Prototype boards:** ELEGOO 32 pcs, [B072Z7Y19F](https://www.amazon.com/dp/B072Z7Y19F)
  - These have no headers, so add **2.54 mm male and female header strips** ([search](https://www.amazon.com/s?k=2.54mm+male+female+header+strip+kit)).
- [ ] **2 × 8 shrouded box header:** [B009A471WC](https://www.amazon.com/dp/B009A471WC)
- [ ] **USB-A to bare-wire power cable, 22 AWG:** Jienk [B0DNJR1TCZ](https://www.amazon.com/dp/B0DNJR1TCZ)
  - Backup: [B0FQT4F244](https://www.amazon.com/dp/B0FQT4F244).
- [ ] **Wago 221-415 lever connectors, 25-pack:** [B0107SYYGU](https://www.amazon.com/dp/B0107SYYGU)
  - Backup: the 50-pack, [B01M6Y2UEK](https://www.amazon.com/dp/B01M6Y2UEK).
- [ ] **22 AWG solid-core wire kit:** TUOFENG [B07TX6BX47](https://www.amazon.com/dp/B07TX6BX47)
- [ ] **M3 Phillips screw and nut kit:** DTGN 360 pcs, [B0CLXYFMC4](https://www.amazon.com/dp/B0CLXYFMC4)
  - **Shared:** the sticks take their M3 × 10 screws and their nuts from it.
- [ ] Zip ties and a Velcro strap, if you have none.

### Power

- [ ] **Power bank, 20,000 mAh:** Anker 22.5W, [B09SFS9J2K](https://www.amazon.com/dp/B09SFS9J2K)
  - Its USB-A port should say **5 V ⎓ 3 A**.
  - Skip it if you have a power bank with a USB-A port rated 2.4 A or more.

### Hardware store

- [ ] **¾ in Schedule 40 PVC, 10 ft** (shared with the sticks)
- [ ] **For grass:** a ½ in × 24 in rebar stake.
- [ ] **For hard ground:** a ¾ in PVC slip coupling and a nut for `tripod_adapter.stl`.
  - Use a ¼-20 nut for a camera tripod.
  - Use a 5/8-11 nut for a laser-level tripod such as the Bosch BT160.

**Gate: about $105–135 in parts, plus about $30 of small parts.** Most of the small-parts packs are left over.
