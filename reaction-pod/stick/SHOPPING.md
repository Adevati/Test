# Shopping list: 2 Light Sticks and the timing gate

This covers everything you need for two Light Sticks, the filament, the soldering tools and the timing gate ([section 5](#5-timing-gate)). Parts the two builds share are marked.

**You already have:** a saw, a drill and bits, wire strippers, a precision screwdriver set, carabiners, straps, paracord, a multimeter, safety glasses, USB-C chargers, PLA, and the Adventurer 5M with its stock 0.4 mm nozzle. Nothing below repeats them.

**Before you check out:**
- **I can't open your wish list or Amazon's product pages, only search results.** Where you picked your own listing, this list says what to check on it.
- For each item, check two things in the cart:
  - the delivery date is **Dec 13 or sooner**
  - the listing says **"Ships from Amazon"**
- If an item fails either check, use the **backup** listed under it, or the hardware-store option.
- Prices are approximate and move about.
- Tick the boxes as you go: GitHub shows them as checkboxes.

---

## 1. Light Stick parts (for 2)

### Electronics

- [ ] **Seeed XIAO ESP32-C3, 3-pack:** [B0DGX3LSC7](https://www.amazon.com/dp/B0DGX3LSC7), about $18
  - **Shared:** two boards go in the sticks, and the third runs the timing gate.
  - Backup: buy singles, [B0B94JZ2YF](https://www.amazon.com/dp/B0B94JZ2YF), about $10 each (sold by Seeed).
  - For a spare in case one dies while soldering, buy a second 3-pack.
- [ ] **BTF-LIGHTING WS2812B LED strip, 1 m × 2:** [B01CDTEJR0](https://www.amazon.com/dp/B01CDTEJR0), about $17 each
  - On the listing, choose **144 LEDs/m, 1 m, IP30, black PCB**.
  - Don't buy the "ECO" version.
  - Each reel gives 4 strips of 35 LEDs. Two sticks use 6 strips, which leaves 2 spare.
- [ ] **18650 cells with a protection board and plug leads, 2-pack:** XINLANTECH 2600 mAh, [B0CZY4BDN6](https://www.amazon.com/dp/B0CZY4BDN6), about $15–20
  - Backup: 2 singles, [B0D1NHXSFR](https://www.amazon.com/dp/B0D1NHXSFR).
  - The cell must be **protected** and must have **wire leads**. Never solder to a bare cell.
  - **Optional, if you find one, for up to 35 % more run time:** a 3000–3500 mAh protected cell with wire leads instead. 2600 mAh is fine. It costs a few dollars more, but it must pass the same checks below.
  - When it arrives, check that it slides through a PVC offcut by hand, and that it's **72 mm or less** long, including the board (see the [battery check](README.md#3-check-the-parts-when-they-arrive)).
- [ ] **GY-521 (MPU-6050) motion sensor, 3-pack:** HiLetgo [B078SS8NQV](https://www.amazon.com/dp/B078SS8NQV), about $6
  - Backup: [B0HDTWF4XQ](https://www.amazon.com/dp/B0HDTWF4XQ).
- [ ] **KCD11 mini rocker switches, 10 × 15 mm, 2-pin ON-OFF:** [B0FG2KGFJF](https://www.amazon.com/dp/B0FG2KGFJF), about $7
  - Backup: [B0HDC94R5V](https://www.amazon.com/dp/B0HDC94R5V), or any KCD11 pack that ships from Amazon.
  - "KCD11" is a loose name, and packs vary a little. That's what the size complaints in reviews are about. Check the listing for:
    - a face of about **15 × 10 mm**. A 21 × 15 mm face is the bigger KCD1, which won't fit.
    - **2 pins**, ON-OFF. A 3-pin one works too: use the middle pin and one end pin.
  - The body snaps into a **13.5 × 9 mm** hole in the printed plate. Some brands need 14 × 9 mm: if yours is tight, file the hole a little.
- [ ] **Resistor kit:** KSOPUERT 600 pcs, [B0CN6N5DC4](https://www.amazon.com/dp/B0CN6N5DC4), about $8
  - You need 330 Ω (3 per stick, and 1 for the gate) and 220 kΩ (2 per stick).
  - If your kit has no 220 kΩ, any two **equal** resistors from 100 kΩ to 470 kΩ work: the firmware only needs the two halves to match. For 330 Ω, anything from 220 Ω to 470 Ω works.

### Hardware

- [ ] **10 × 3 mm neodymium disc magnets, 50-pack:** your pick (VSKIZ), about $8
  - You need 3 per stick.
  - **Any grade works** (N35, N42 or N52). The size must be exactly **10 × 3 mm**.
  - The wind figures assume ordinary N35-strength magnets: the stick holds in about 44 km/h (27 mph) of wind. N52 only raises that to about 48 km/h.
- [ ] **6 in landscape staples, 11 gauge, 16-pack:** AAGUT [B09SYY7992](https://www.amazon.com/dp/B09SYY7992), about $6.50
  - You need 3 per pad.
  - Backup: HOOPLE 100-pack, [B07G3J6GRL](https://www.amazon.com/dp/B07G3J6GRL), or any garden centre.
- The screws, nuts and washers come from the hardware store: see [section 6](#6-hardware-store).

### Wire, glue and tape

- [ ] **26 AWG silicone wire:** TUOFENG [B07G2LRX68](https://www.amazon.com/dp/B07G2LRX68), about $10. This is for the strip leads.
- [ ] **22 AWG silicone wire:** TUOFENG [B07G2JWYDW](https://www.amazon.com/dp/B07G2JWYDW), about $10. This is for the battery and switch.
  - **Shared:** the gate needs under 1 m of it, so one kit covers both.
- [ ] **Heat-shrink tubing assortment:** Ginsco 580 pcs, [B0H82FXY2P](https://www.amazon.com/dp/B0H82FXY2P), about $7
- [ ] **5-minute epoxy:** Gorilla [B001Z3C3AG](https://www.amazon.com/dp/B001Z3C3AG), about $6
- [ ] **Thin CA (super) glue:** Starbond Thin ([search](https://www.amazon.com/s?k=Starbond+thin+CA+glue)), about $8
  - Backup: any thin super glue from a store.
- [ ] **Double-sided foam tape, 1/16 in × 3/8 in:** your pick
  - **Shared:** the gate uses it too.
  - The thickness is right. At 3/8 in wide, lay **two strips side by side** under the GY-521 and under each Wago.

**Sticks total: about $155.** That's for the packs, and most of them leave plenty spare for more sticks later.

---

## 2. Filament and printer parts

You have only PLA, and PLA softens in a hot car or in summer sun, so none of these parts use it.

- [ ] **Black PETG, 1 kg:** your pick, Elegoo, about $15
  - The sticks use about 240 g: the bases, plates, joints, crown faces and both grass pads.
  - The gate uses about 350 g: the board grids and backs.
  - That's about 590 g, so one spool covers both.
- [ ] **Clear (transparent) PETG, 1 kg:** your pick, Elegoo, about $15
  - Uses about 280 g for the glowing tubes and crowns.
  - Print `tube_test.stl` first (20 minutes). Hold it over a lit strip: you want an even glow, not bright dots.
- [ ] **Clear TPU, 1 kg:** your pick, Sunlu, about $20
  - It's good enough. Check that the listing says **95A**.
  - Uses about 40 g, for the crown bands and foot rings.
  - Print it at 20–25 mm/s. If it strings or crackles, it's damp: dry it for 4–6 hours at 50 °C (a food dehydrator, or the oven on its lowest setting with the door ajar).
- [ ] **White PETG, 1 kg:** your pick, Sunlu, about $15
  - For the gate's sensor box and lid, about 90 g.
  - The box could be black, but white stays cooler in the sun, and the sensor is inside it.
- [ ] **Spare 0.4 mm nozzle for the Adventurer 5M:** official FlashForge, [B0D4YJM7FS](https://www.amazon.com/dp/B0D4YJM7FS), about $10
  - Your stock 0.4 mm nozzle prints PETG and TPU fine, so you don't need a different size.
  - The spare is cheap insurance, in case the year-old one is partly clogged or TPU jams it. It swaps in seconds, with no tools.
  - **Don't** buy the 0.6 mm or a hardened nozzle: nothing here needs them.
- [ ] **A glue stick** (any store, for example Elmer's purple). It stops PETG bonding too hard to the build plate.

**Filament and nozzle: about $75.**

---

## 3. Soldering tools

You need these once. The gate uses the same ones.

- [ ] **WEP 926LED V3 soldering station kit:** your pick, [B0BX2N258S](https://www.amazon.com/dp/B0BX2N258S)
  - Temperature controlled, with a stand, a tip cleaner, 5 spare tips and a small spool of lead-free solder.
  - Backup: the YIHUA 926 LED III ([search](https://www.amazon.com/s?k=YIHUA+926+LED+III+soldering+station)), which is the same station under another name.
- [ ] **Lead-free rosin-core solder, 0.8 mm, 60 g:** your pick, HUAREW HR990307 (Sn99 Ag0.3 Cu0.7), [B08CRNHLKV](https://www.amazon.com/dp/B08CRNHLKV)
  - Choose the **0.8 mm** option. 0.6 mm works but is slower, and 1.0 mm is too thick for the XIAO's small pads.
  - 60 g is about 4 times what both builds need.
  - The kit's spool probably isn't enough. Its weight isn't listed, and kit spools are usually small. Both builds need about 10–15 g, plus some for practice joints.
  - Set the iron to **350–370 °C**.
  - Keep the tip tinned, and let the station sleep between joints. Lead-free solder wears tips faster when they sit hot and dry.
  - Lead-free melts about 35 °C hotter than leaded solder and flows less easily. That's what the flux pen is for.
- [ ] **No-clean flux pen:** MG Chemicals 835 or 836, or Kester 951 ([search](https://www.amazon.com/s?k=no+clean+flux+pen+MG+Chemicals)), about $8–12
  - With lead-free solder, it's worth it. Wipe it on the strip pads and the XIAO pads before soldering, and the solder flows onto them instead of balling up.
  - Wipe any sticky leftover off with isopropyl alcohol.

You don't need a separate stand, a helping-hands stand or flush cutters: the station includes the stand, and your strippers cut the wire.

**Tools: about $60–75.**

---

## 4. Things you may already have

- **A USB-C data cable** for flashing the XIAOs from your computer. The charge-only cables that come with gadgets won't work.
  - A cable with a **slim plug** fits the stick's recess best when charging.
- **A phone** to run the drills. It joins the sticks' own Wi-Fi, so no internet is needed.
- **Zip ties and a Velcro strap** for the gate.

---

## 5. Timing gate

The build guide is [gate/README.md](../gate/README.md). It's a single post with a beam sensor in a box at hip height, and a 32 × 16 LED board on top showing the time.

It also uses these, from the lists above:
- the third XIAO from the 3-pack
- a 330 Ω resistor, 22 AWG wire, heat-shrink and foam tape
- the black and white PETG
- the soldering tools

### Parts that go into the gate

- [ ] **Benewake TF-Luna LiDAR:** DIYmall [B086MJQSLR](https://www.amazon.com/dp/B086MJQSLR), about $27
  - Check that it includes its 6-wire cable. The ends don't matter: you cut them off.
  - Backup: youyeetoo kit, [B088BBJ9SQ](https://www.amazon.com/dp/B088BBJ9SQ).
- [ ] **BTF-LIGHTING WS2812B 16 × 16 flexible LED panels, 2-pack:** [B09XWQTZZN](https://www.amazon.com/dp/B09XWQTZZN), about $45–55
  - Backup: 2 singles, [B088BTYJH6](https://www.amazon.com/dp/B088BTYJH6).
  - Check the listing says **16 × 16, 256 LEDs, WS2812B, 5 V**. Each panel is 160 mm square, with the LEDs 10 mm apart.
- [ ] **1 × Sanwa OBSF-30 arcade button:** [B005BZ421M](https://www.amazon.com/dp/B005BZ421M)
  - You need **one**. The switch is built in, so there's nothing else to buy: solder a wire to each of its 2 tabs.
  - It must be the **30 mm** size. The 24 mm OBSF-24 won't fit the printed lid's hole.
  - Any 30 mm snap-in arcade button works, if it's cheaper. Genuine Sanwa buttons are about $3 at arcade-parts shops, but those won't ship in time.
- [ ] **BTF-LIGHTING 3-pin JST SM extension cable, 1 m or 2 m** ([search](https://www.amazon.com/s?k=BTF-LIGHTING+3+pin+JST+SM+extension+cable+WS2812B)), about $8
  - It plugs into the first panel's input lead and carries power and data down to the box. You cut the plug off the far end.
  - Any 3-pin JST SM extension works: it has a plug on each end, so one end will fit the panel.
- [ ] **USB-A to bare-wire cable, 22 AWG, 1 ft:** your pick
  - It must have a **male** USB-A plug, because it plugs into the bank. On the Jienk listing, choose the **Male** size, not Female.
  - 1 ft is enough: the power bank straps to the pole right under the box.
  - Check it's **22 AWG or thicker** (20 AWG is fine).
- [ ] **Wago 221-415 lever connectors:** 25-pack, [B0107SYYGU](https://www.amazon.com/dp/B0107SYYGU)
  - You need **2**. A smaller Wago 221 assortment is fine if it has at least two 221-415s, the 5-hole kind ([search](https://www.amazon.com/s?k=wago+221+assortment)).
- [ ] **Power bank, 20,000 mAh, with a USB-A port rated 5 V ⎓ 3 A:** INIU Carry P512 ([search](https://www.amazon.com/s?k=INIU+Carry+P512+power+bank)), about $25
  - Backup: any 20,000 mAh, 22.5 W bank whose **USB-A port** says **5 V ⎓ 3 A** in the listing's photos or specs.
  - A 2.4 A port works too, at a slightly lower brightness (see the gate guide's Power section).
- [ ] *Optional:* **1N4001 diodes** ([search](https://www.amazon.com/s?k=1N4001+diode)), about $6
  - Only needed if the panels flicker. The fix is in the gate guide's Troubleshooting.
  - It's cheap insurance, because ordering it later takes a week.

### What the old gate needed that this one doesn't

The ESP32 board, the 74HCT245 and its socket, the prototype boards and headers, the shrouded header, the solid-core wire kit, the M3 kit, the steel bars, the 10-pack of buttons with cables and the tripod adapter parts.

**Gate: about $140–150,** with the power bank and the diodes. That's about $65 less than the old gate, even though the full-colour panels cost more than the red ones.

---

## 6. Hardware store

Same day, for the sticks and the gate.

- [ ] **¾ in Schedule 40 PVC, 10 ft.** It covers the gate pole (1.31 m, 51½ in) and both stick spines (242 mm each).
- [ ] **½ in × 24 in rebar stake,** for the gate on grass.
- [ ] **M3 Phillips pan-head screws and nuts,** from the metric bins (M3-0.5 thread):
  - **8 × M3 × 35 mm:** 2 for the sticks, 6 for the gate's pole clamps
  - **8 × M3 hex nuts:** the same split
  - **18 × M3 × 10 mm:** 6 for the sticks, 12 for the gate
  - Take a couple extra of each. They're easy to drop in grass.
- [ ] **2 × ½ in × 2 in zinc-plated steel fender washers,** 1 per grass pad
  - **Not stainless:** take a magnet to the store. It must snap on hard.
- [ ] Landscape staples, if the Amazon ones won't arrive in time.

**Hardware store: about $25–30.** Loose metric screws cost more each than a kit, but you only need 34.
