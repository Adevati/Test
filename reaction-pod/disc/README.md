# Disc targets

Stronger alternatives to Light Stick v3: the same electronics in a flat shape, so nothing acts as a lever.
**The bevel halo is the one to build:** its files are ready to print. The saucer and the wide ring below it are earlier mock-ups, kept for reference.

## Bevel halo: build guide

![The bevel halo](images/bevel.png)

A glowing ring 215 mm (8.5 in) across: a black striker with a halo of light round it.
- One printed diffuser over two level turns of the strip: **all 144 LEDs, no seams in the light, no paper, nothing to cut.**
- No glue. 6 screws and 13 zip ties; everything else snaps or pushes in.
- Built to take a beating: every cable is zip-tied to an anchor in the floor near its plug, so a slap, kick or drop can't pull a plug out.
- It lies on the ground on 4 squashy TPU feet, or hangs on the rig from the eye at 12 o'clock.

3D viewer: [`index.html`](index.html). Printable assembly and setup guide, with a picture for each step: [`halo-ring-guide.pdf`](halo-ring-guide.pdf) (half-letter, 5.5 × 8.5 in). Operating instructions for running a session, with a card for the kids: [`halo-ring-operating.pdf`](halo-ring-operating.pdf).

### What you need for one ring

**Printed** (files in [`stl/print/`](stl/print), already turned to print):
- `base.stl`: black PETG. The base and its bay.
- `striker.stl`: black PETG. The plate you slap.
- `switch_clamp.stl`: black PETG. Holds the switch box.
- **One** diffuser, natural PETG or TPU ([which one?](#which-diffuser)):
  - `diffuser_petg.stl`: natural PETG;
  - or `diffuser_tpu.stl`: translucent TPU.
- `foot.stl` × 4: TPU.

**Bought:** the same parts as one stick ([shopping list](../stick3/SHOPPING.md)).
- The strip (1 m, 144 LEDs).
- The INIU P50 power bank.
- The Mini Sparkle Motion board (6314) and the LSM6DSOX sensor (4438) with its STEMMA QT cable.
- The switch cable, and the short USB-A to USB-C cable.
- A JST SM pigtail.
- Your USB-C charging socket: the small panel socket with an M11 thread, an 18 mm flange, a dust cap and a 15 cm cable. They came as a pair, one per ring.
- 6 × M3 × 10 Phillips screws: **4 flat-head (countersunk)** for the striker, so they sit flush in its face, and **2 pan-head** for the switch clamp.
- 13 zip ties:
  - 11 small ones (100 mm / 4 in, 2.5 mm wide) to tie the cables down. Keep spares: you use a new one whenever you unplug something.
  - 2 long ones (8 in, 40 lb, no wider than 4 mm) for the bank strap. It runs about 14 cm, anchor to anchor, so 4 in ties are too short. 50 lb ties are too wide for the anchors. No long ties? Chain 3 small ones (step 7).

**Still to buy:** TPU 95A, about $20. You don't have any yet.
- The feet need about 12 g per ring.
- A TPU diffuser needs about 70 g more.
- If you might print the TPU diffuser, buy **clear or translucent** TPU. It does for the feet too.

**The boards fit exactly.** The board and sensor mounts are sized from Adafruit's own PCB files:
- [Mini Sparkle Motion PCB](https://github.com/adafruit/Adafruit-Mini-Sparkle-Motion-PCB);
- [LSM6DSOX PCB](https://github.com/adafruit/Adafruit-LSM6DSOX-PCB).

They give each board's outline, its holes and where every part sits, the ESP32 module on the underside included. The mounts' hooks and latches only touch the boards where nothing is mounted.

### The switch box and its clamp

**The clamp is drawn for your switch box: 17 mm tall** at its highest point, lying button down (`SWBOX` in `bevel.scad`).
- Its bar is drawn 0.3 mm lower than the box, so the screws squeeze it a little and it can't rattle.
- Still loose once the screws are snug? Wrap 2 or 3 turns of electrical tape round the box where the bar crosses it.
- A different box: change `SWBOX`'s last number and export `bv_clamp_print` again. Only the clamp changes.
- The box must fit between the clamp's 2 posts: up to about 27 mm wide.
- The box lies face down over a 30 × 12 mm hole. Its button must be inside that hole: if yours is bigger or off-centre, measure where it is.

### Filament: two rings and the timing gate

Weigh your spools before you start: the black is the tight one. These grams come from slicing every part with the settings below.
- **Black PETG: about 858 g of your 1 kg,** so about 140 g spare.
  - Rings: the base, 231 g; the striker, 108 g; the clamp, 3 g. Two of each: 684 g.
  - Gate: 2 grids, 166 g; the grid test, 8 g.
  - Short on black? Print the gate's grid test in natural, or skip it.
- **Natural PETG: about 420 g of your 1 kg.**
  - Two PETG diffusers, 67 g each.
  - Gate: the 2 backs, the box and the lid, about 285 g. They print fine in natural instead of white or black. Only the grids, with their louvers, need to be black.
- **TPU: about 25 g** for 8 feet, plus **140 g** for two TPU diffusers if you choose them.
- Keep to the infill below: at 15 % the base alone takes about 15 g more, and the black gets too tight. A ring weighs about 670 g with everything in it.

### Which diffuser?

- **Natural PETG** (`diffuser_petg.stl`):
  - It drops on and twists 30° clockwise, like a jar lid. The striker's 2 keys then lock it.
  - It's the one the light model was made for: the bevel glows evenly, within about ±9 %.
  - Uses filament you have.
- **TPU** (`diffuser_tpu.stl`):
  - A lip all round snaps over the base's rim. It stretches 1.6 mm (1.5 %) going on.
  - It flexes instead of cracking, if a ring gets stepped on or dropped on concrete.
  - Slower to print, and how it glows depends on the spool: TPU is usually clearer than natural PETG, so the LEDs may show more as dots.
  - The same base and striker fit both, so you can try one and swap later.
- **My suggestion:** print the PETG diffusers first. Try one TPU diffuser on a ring once you have the TPU, and keep whichever you like.

### Printing (OrcaSlicer, Adventurer 5M)

**Supports off for every part.** Nothing needs them: every face that faces down slopes at 45° or less, or bridges a short gap.

**The base and the diffusers are 215 mm across on a 220 mm plate.**
- Put each one alone in the middle of the plate.
- **Skirt loops 0** and **Brim type none** (Others tab). A skirt would run off the plate. Orca's AD5M process profile already has both: just check.
- Start from Orca's **0.20mm Standard @Flashforge AD5M 0.4 Nozzle** process. Its infill pattern is crosshatch: change it to **gyroid** where a part below says so.

**PETG:** your stick settings.
- 240 °C nozzle, 70 °C bed, 0.2 mm layers, a glue stick on the plate.
- **Glue, thin and even:** wash the plate with dish soap and warm water every few prints. Warm the bed, rub the glue stick on, then wipe it with a damp paper towel until it's an even haze with no streaks or lumps. Let it dry: purple glue turns clear. On the textured plate the stick alone goes on streaky; the damp wipe fixes that.

**TPU (95A):**
- Start from Orca's **Generic TPU** filament profile.
- About 225–230 °C nozzle and 45 °C bed, with a glue stick on the plate. TPU sticks hard to a bare plate, and the glue helps it come off.
- Set **Max volumetric speed to about 3.5 mm³/s** (Filament tab). That keeps every move slow enough.
- Retraction about 1 mm.
- TPU soaks up damp. If it strings or pops, dry it (about 50 °C for 4–6 h).

**The parts:**
- **Base** (`base.stl`), black PETG, back down as the file stands.
  - **3 walls, 10 % gyroid.** The bay's walls and ribs are thin, so they print as solid walls anyway: the infill only fills the floor.
  - 215 × 215 × 57 mm, about 231 g. **About 7¼ h:** the longest print.
  - The 12 small crosses on the bay floor are the tie anchors. Their tunnels bridge 4 mm, so they print without supports.
  - The charging socket's hole is printed closed by a thin skin (0.4 mm), where it meets the round pocket in the back. The pocket's roof then prints as one clean bridge; a hole starting in that roof would have its edge printed in mid-air. You cut the skin out in step 2.
- **Striker** (`striker.stl`), black PETG, face down (ribs up).
  - **3 walls, 20 % gyroid.** The ribs make it stiff. More infill adds weight, not stiffness.
  - 173 × 173 × 17 mm, about 108 g. **About 3½ h.**
  - The V is sunk 0.6 mm into the face. Printed face down, the layer above it bridges over it: that's fine.
- **PETG diffuser** (`diffuser_petg.stl`), natural PETG, bottom edge down as the file stands.
  - **6 walls and 100 % infill:** solid plastic everywhere, so no infill pattern shows in the light.
  - **Seam position: Back** (Quality tab), and don't turn the part on the plate. The seam then lands at 12 o'clock, where the strip's climb is anyway.
  - 215 × 215 × 43 mm, about 67 g. **About 1 h 40 m.**
- **TPU diffuser** (`diffuser_tpu.stl`), TPU, bottom edge down. The same settings as the PETG one. About 70 g and **about 4 h 40 m:** TPU is slow.
- **Feet** (`foot.stl` × 4), TPU, pad down as the file stands.
  - **2 walls, 15 % gyroid**, so they squash.
  - Too hard? Reprint at 10 %. Too soft? 20 %.
  - Print all 4 on one plate, about 3 g each. **About 1 h** for the 4.
- **Switch clamp** (`switch_clamp.stl`), black PETG, bar down. 3 walls, 40 %. About 10 minutes.
  - Its screw holes are 6.4 mm wide and 10 mm deep, so use a screwdriver with a thin shaft (a #1 Phillips).
  - Its 2 screw holes are closed by a thin skin where the wide part for the screw head narrows, for the same reason. You poke it through in step 6.

**How long it all takes** (the slicer's estimates; Orca shows its own when you slice, and the printer usually runs a little longer):
- One ring with the PETG diffuser: about 13 h. Two rings: about 26 h.
- With TPU diffusers instead: add about 3 h a ring.
- The gate: about 16 h (see [gate/README.md](../gate/README.md#printing)).
- **Print the PETG diffuser first.** It takes 1 h 40 m and only natural PETG, and you can hold it over a lit strip to see the glow before you spend 10 h of black on a base and striker.

### Assembly

**Tools:** a Phillips screwdriver, a small flat screwdriver for the screw terminals, side cutters, a craft knife, and a 14 mm wrench or pliers for the socket's nut.

Do the board's bench test first, on the table. **Step by step, with every click:** [bench-test-guide.pdf](bench-test-guide.pdf) (or the short version in the [stick guide, step 2](../stick3/README.md#2-bench-test-the-day-the-parts-arrive)). Then upload the ring firmware ([Firmware](#firmware)).

1. **Feet.**
   - Push a foot into each of the 4 holes in the back, barb first, until its barb pops out inside.
   - The barb is cut into 4 prongs. They fold together to pass the 8 mm hole, then spring out behind it.
   - If a foot catches at the hole, the first layer may have left a lip round it: scrape it off with the craft knife, or twist an 8 mm drill bit in it by hand.
   - Feet printed before 20 Dec 2026 have one slit instead of 4 prongs. They don't fit: print new ones.
   - Pull it out with a firm tug if you need to.
2. **Charging socket.**
   - Take its nut off. If its dust cap's strap ends in a ring, slip the ring over the thread, up against the flange.
   - First cut out the thin skin: from the inside, run a craft knife round the inside of the hole in the socket's boss, and push the disc out. Trim any rough edge so the flange will sit flat.
   - From the back, push the socket through the 11 mm hole in the middle of the 24 mm round pocket (not one of the 4 smaller foot holes). Its flange sits in the pocket, flush with the back.
   - Turn it so the dust cap's strap lies flat, then tighten the nut on the inside, on the socket's boss. Firm, not hard: it's plastic.
   - Leave its plug loose for now (step 7).
3. **Strip.** Look at the base from the front, eye at 12 o'clock.
   1. Start at the **slot just left of 12 o'clock**, near the bottom of the wall. Push the strip's input plug (and its spare wires, if it has any) through the slot into the bay.
   2. Peel the backing off as you go. Stick the strip to the wall, LEDs facing out, **with its lower edge on the ledge** at the bottom of the wall. It stands on its edge, like a label round a can: it bends that way easily. Never bend it sideways, in its own plane: it won't go, and forcing it can crack its copper.
   3. Wind **anticlockwise** (toward 9 o'clock) once round. Its own tape holds it.
   4. Back at 12 o'clock, the strip climbs: angle it up across the gap at 12 o'clock so it comes round again **right on top of the first turn**.
      - It rises 13 mm in about 4 cm, so don't try to keep that part flat on the wall: that would bend it sideways.
      - Leave the backing on the climb's 4 cm (its 6 LEDs) and let it lift off the wall and twist a little as it rises. Up to 3–4 mm off the wall is fine: the diffuser is 14 mm or more away there.
      - Stick it down again once it's on top of the first turn. The top turn's upper edge must lie flat against the wall: the seat that holds the diffuser starts just above it.
   5. Wind the second turn round, its lower edge on top of the first turn's upper edge.
   6. It ends just right of 12 o'clock. Push the far end's plug (and any spare wires) through the **slot just past the end**, near the top of the wall.
   7. If your strip has spare red and white wires (many don't), tape over their bare ends at both ends, each one on its own.
4. **Board.**
   1. The pigtail's 3 wires should still be in the board's terminals from the bench test: **red `5V`, green `33`, white `G`**. If not, screw them in: with the board parts up and its USB-C on the left, the screws from the top are G (white), 33 (green), 32 (empty), 5V (red). Tug each one.
   2. Click the pigtail into the strip's input plug.
   3. The board goes on its mount at the bay's left, **parts up** (its ESP32 module underneath), its USB-C end toward the middle.
   4. Tilt its edge toward 6 o'clock in under the 2 hooks. Press the edge toward 12 o'clock down onto the 2 pins until both latches click over it.
5. **Sensor.**
   1. The STEMMA QT cable should still be in the sensor and the board's STEMMA QT socket from the bench test. If not, plug it into both.
   2. The sensor goes on its mount near 12 o'clock, **chip up**.
   3. Its 2 holes go toward 12 o'clock. Tilt the other long edge in under the 2 hooks, then press the edge with the holes down onto the pins until the latches click.
   4. Coil the spare cable beside the board. You'll tie it down in step 8.
6. **Switch.**
   1. Lay the switch box **face down** (button down) over the slot in the floor, near 6 o'clock. Its cords run toward 3 and 9 o'clock.
   2. Poke through the thin skin at the bottom of each of the clamp's 2 screw holes with a small screwdriver. Lay the clamp over the box and screw it to its 2 posts with 2 M3 × 10 pan-head screws. Snug, not tight.
   3. From the back, press the button through the slot to check it clicks.
7. **Bank.**
   1. Plug the switch cable's USB-A plug and the socket's USB-C plug into the bank's ports. The socket sits just past the plugs' ends, so its 15 cm cable reaches with about 8 cm spare: fold that in a loop beside the plugs.
   2. **Ready the bank strap before the bank goes in.** It's the 2 long zip ties, through the 2 anchors at the corral's long edges.
      1. Push the first tie's tail through one anchor, from the outside in. Its head is too big to follow, so it catches on the anchor.
      2. Run the tail across the empty corral and through the other anchor, from the inside out.
      3. Push it 2–3 clicks into the second tie's head, just outside that anchor. That head catches on the anchor too. Leave the strap loose.
      - No long ties? Chain 3 small ones. Push the first one through the anchor as above, then its tail 2–3 clicks into the second one's head. Push that one's tail through the other anchor, inside out, and 2–3 clicks into the third one's head.
   3. Lay the bank flat in its corral, under the strap, **ports toward the board**.
   4. Plug the short USB-A to USB-C cable into the switch cable's socket (this is the USB joint), and its C end into the board.
   5. Lay the joint on top of the bank, under the strap. Pull the tail (or both tails, if you chained small ties) until the strap is snug over the bank and the joint. Trim the tails, and snip the unused strap off the head at the far anchor.
8. **Tie the cables down.** This is what keeps every plug in when the ring gets slapped, kicked or dropped.
   - The floor has 12 small cross-shaped anchors. A zip tie threads under each one either way, so use whichever suit how your cables run. You won't need them all.
   - Tie each cable 2–4 cm from its plug, leaving a little slack between the tie and the plug. Then a tug pulls on the tie, not the plug.
   - Snug, not tight: the cable shouldn't slide through, but don't crush it.
   - At least these:
     - **STEMMA QT cable:** at the anchor just above the board, and at the one just right of the sensor.
     - **Short USB cable:** at the anchor just right of the board's USB-C plug, or the one below the plug if your plug's cable points down.
     - **Pigtail:** at the anchor left of the board, by its terminals. Its JST SM plug goes to the anchor left of the sensor, under the strip's input slot.
     - **Switch box:** each cord at the anchor beside its end of the box.
     - **The switch cable's USB-A plug:** at the anchor by the wall just past the bank's plugs, at about 10 o'clock.
   - Coil the spare STEMMA QT cable and the socket's spare cable, and tie each coil to a free anchor.
   - Tie the strip's far-end wires to the anchor right of the sensor, so they can't rattle.
   - Trim every tail flush.
   - To unplug something later, snip its tie and use a new one.
9. **Test.**
   - Press the switch on (through the back). A dot should breathe at 12 o'clock for a moment, then a light runs round the ring (it's the hub, waiting for a slap). Switch off.
   - Plug a USB-C charger into the socket on the back. The bank's lights should show it charging.
10. **Diffuser.**
    - **PETG:** turn it so its 3 lugs drop into the 3 gaps in the rim. Push down and **twist 30° clockwise**, until the 2 notches in its inner edge are at **3 and 9 o'clock**. The lugs are then under the rim, so it can't lift off.
      - It still turns freely, and nothing stops it at 30°. That's normal: the striker locks it in step 11. No glue.
    - **TPU:** line its seam up with 12 o'clock and press the lip over the rim, working round.
    - Either way, its hidden inner edge now rests on the seat at the top of the wall.
11. **Striker.**
    - Drop it on with its 2 keys in the 2 notches in the diffuser's inner edge, at 3 and 9 o'clock.
    - The keys stop the diffuser turning, and the striker's skirt holds its inner edge down. That's what holds the diffuser on.
    - The V points to 12 o'clock.
    - Screw it down with the 4 M3 × 10 flat-head screws. They sit flush in the striker's countersinks. Snug, not tight.

**To open it:** the 4 striker screws, then twist the PETG diffuser back (anticlockwise) or peel the TPU lip off. Charging doesn't need it opened: use the socket in the back.
To unplug anything inside, snip its zip tie and use a new one when you plug it back in.

### Firmware

The ring runs the stick's firmware with one setting changed. Sticks and rings work together in one drill.
1. Open [`config.h`](../stick3/firmware/LightStick3/config.h) and change `#define RING 0` to **`#define RING 1`**.
2. Upload as for a stick ([stick guide](../stick3/README.md#load-the-real-firmware)). Change it back to 0 before you upload to a stick.
3. **Calibrate level:** lay the rings **face up on a hard, level floor**, then on the phone page tap Setup → **Calibrate level**.

**What it does:**
- **Lying face up:** a slap is a sudden jolt. The TPU feet let the ring move a little, so the sensor feels it.
  - It counts if the jolt is over 0.8 g (ages 6–8), 1.2 g (9–14) or 1.6 g (adults).
  - If kids are jumping nearby and the floor keeps shaking, the threshold rises to 3 times the background, so thuds don't count.
  - The reaction time is taken from the start of the slap.
- **Hung on the rig:** the same detection as a stick. A slap on the face swings it front to back. Rocking in the plane of its face, from a bump on its edge, is ignored.
  - It looks for the slap's kick, not the size of the swing: the swing speed jumps within about 10 ms. A moving bar changes it smoothly, so a swing of any size never counts.
  - In the simulation, a ring swinging 45° each way for 20 s never counted. Its biggest kick was 7°/s, against 45°/s for ages 6–8. A slap of 55°/s on top of that swing did count.
  - The thresholds (45, 70 and 100°/s by age) are the kick a slap gives. From rest, they swing it about 7°, 11° and 15°.
  - A bar that jolts, or a knock that rings out, is ignored too. With both rings on the same bar, a kick both feel at once is the bar, not a slap.
- **The looks:**
  - A target drains round the ring like a clock, back to 12.
  - The 3-2-1 countdown, in white, fills the whole ring, then two thirds, then a third.
  - A hit flashes green, then stays green for 15 s, or until the ring lights again or you tap **Reset lights**.
  - Waiting for a slap to start, a light runs round the ring once every 3 s (with the phone page set to Phone only, a dot breathes at 12 o'clock instead).
  - Face down, it blinks red: turn it over. On its edge, the dot blinks red: lay it flat.
- **The drills** (phone page; details in the [stick guide](../stick3/README.md#the-drills)):
  - **Random:** one ring at a time, either ring, the same one up to 3 times in a row.
  - **In turn:** ring 1, 2, 1, 2…
  - **Beat the clock:** both rings light at once and drain together over 10–90 s. Hit both before they run out.
  - **Versus:** ring 1 team blue, ring 2 team orange (**Swap teams** swaps them). They light together; the faster hit glows green, the other its team colour. The page keeps the score.
  - **One ring on its own** plays random, in turn and beat the clock.
- **No phone needed** (details in the [stick guide](../stick3/README.md#no-phone-needed)):
  - Slap any ring to start a run with the last settings.
  - The next run starts by itself 15 s after each one, until a run nobody hits.
  - The phone page's **Start a run** setting turns this down to a slap only, or off.
- **The phone page** says Ring on its card, and shows the last jolt in g while it lies. Use that to tune:
  - slap it gently, and watch the reading;
  - if gentle slaps don't count, lower `tapCg` for that age in `PROFILES` (`stick_core.h`), in hundredths of a g.

The thresholds come from a model, not a real ring: **check them on the first ring** before a session.

### How it works

- **Base** (black, one print):
  - The carrier wall in the middle carries the strip: two level turns at r 81.7, with a ledge under the first.
  - Two slots in it pass the strip's plugs into the bay, each 12 mm wide and 11.6 mm tall (12 mm at the far end), so a JST SM plug goes through whichever way up. The far end's slot notches the underside of the seat; the seat's bearing face is untouched.
  - At its top, a 45° seat that the diffuser's hidden inner edge rests on. A slap on the bevel can't bend the diffuser: the seat takes it after 0.3 mm.
  - The bay inside holds the bank in a corral, the board and the sensor on snap-in mounts, the switch box face down under its clamp, and the charging socket just past the bank's plugs, its flange in a pocket in the back.
  - 12 cross-shaped tie anchors on the bay floor, one or two near every plug, so each cable can be tied down a few cm from its plug.
  - The striker's ribs stop the bank lifting out of its corral, with 7 mm to spare.
- **Strip:** 69 LEDs a turn, plus 6 in the climb at 12 o'clock. Level turns, not a spiral: as a spiral, one side of the bevel came out about 65 % brighter. The firmware drives the climb's 6 LEDs 1.65 times brighter.
- **Diffuser:** a 1.6 mm wall, and a 45° bevel with a raised band from r 89 to 99 (2.4 mm thick, the rest 1.2 mm). The band evens the glow across the bevel's width.
- **The light** (light model):
  - Face on, 128 cm² glows (r 86.5 to 107.5), plus 81 cm² round the side. The stick shows 166 cm².
  - One LED lights 17–27 mm of arc, so the two turns blend into one even ring.
- **Striker:** 173 mm across, ribbed underneath (12 mm deep), 2 keys and 4 screws. It covers the bevel's inner 3.5 mm.
- **Feet:** 26 mm pads, 12 mm tall, at 45° between the clock points. The ring stands 12 mm off the floor on them.
- **Hung:** its centre is 234 mm below the bar. It swings at about 1 Hz, and its face tips about 10° down.

### Files

- `bevel.scad`: the CAD. Set `part` to a name in its dispatch list; `info` echoes the derived sizes.
  - The parts that change with what you buy are at the top: `SWBOX` (the switch box), `C_SOCK` and `SOCK` (the socket), `MSM` and `IMU` (the boards).
- [`../tools/build_bevel.py`](../tools/build_bevel.py): exports `mesh/bv_*.json` for the viewer and `stl/print/*.stl`, and runs the checks:
  - clashes: assembled with each diffuser, as the diffuser drops on, and hung;
  - whether the lugs and the TPU lip hold the diffuser down, and whether the striker's keys lock it;
  - whether the seat catches the bevel, and that the striker's ribs clear the bay;
  - that every part is watertight and fits the 220 mm plate;
  - filament by colour against your spools, with the timing gate's parts;
  - the glowing area, the swing and the centre of mass.

## Saucer ring

![The saucer ring](images/saucer.png)

The wide ring with a bought face: a **12 in clear vinyl plant saucer, upside down**. One piece, so there are no
seams where it glows, and vinyl bends instead of cracking. Everything printed sits behind it. **No glue.**
305 mm across and 36 mm thick, with a glowing face 58 mm wide. Viewer: [`saucer.html`](saucer.html).

**To buy:** one saucer per ring, about $2.24
([Mainstays 12 in clear saucer, Walmart](https://www.walmart.com/ip/Mainstays-12-Clear-Heavy-Duty-Plastic-Circular-Plant-Saucer/443001877)),
plus the base's steel spring (or the free TPU loop). Everything else is from the stick's list or the house:

- the strip, bank, board, sensor, switch cable, USB cable and socket;
- 6 × M3 × 10 screws per ring and base (12 of the 14), and 15 zip ties per ring;
- baking paper (a 15 in roll) and white printer paper.

### How it works

- **The face:** the saucer's flat bottom is the face and its sloped side is the edge. Baking paper under it spreads the light: a disc, plus a second ring from 110 mm out.
- **The light:**
  - The strip makes one turn on a wall just inside the saucer's slope, LEDs facing in. The turn is 862 mm round, so 123 of the 144 LEDs fit.
  - Cut the last 21 off at the copper pads with scissors (no soldering) and keep them as spares.
  - The saucer is 30 mm deep inside, so the light has room to spread. The light model puts the glow within about ±10 % from the hub to the edge, with the second paper ring.
  - The face glows from r 72 to 130: 371 cm² face on. The printed ring had 522 cm², and the stick shows 166 cm².
- **No glue:**
  - The back prints in 4 natural-PETG quarters. Their joints sit behind the paper, so they don't show.
  - 15 zip ties through the saucer's lip hold the quarters' outer edges, along with the bail and hinge clips.
  - The hub drops in through the middle and twists 30°, so 4 lugs lock under the quarters' inner edges.
  - The cover's 4 M3 screws go through the saucer into the hub. That clamps the face and stops the hub twisting back.
  - The base's plunger lip takes 2 more M3 screws instead of glue.
- **Inside:**
  - Each quarter carries part of the strip's wall, part of a cone that hides the strip behind the saucer's slope, and 3 of the 12 posts that stop a slap pushing the face in more than 1 mm.
  - The hub is 132 mm across inside. The bank and its plugs lie on the floor, with the switch box, the sensor and the socket beside them. The board and the USB joint sit on top of the bank.
- **Spring base** (`sp_*`): as the printed ring's, with the pin 3 mm lower.
  - The plunger pushes on the back's flat underside and holds about 33 N at rest.
  - Push the spring to half its length on a kitchen scale: it should read about 3–3½ kg (7–8 lb).
- **Mass and filament:**
  - About 830 g with the bank and the saucer (the printed ring is 960 g).
  - Each ring and its base: about 214 g of natural PETG, 247 g of black PETG and 12 g of TPU.
  - Two of each need 428 g of natural and 494 g of black.
- **Prints:** 8 for the ring (4 quarters of 155 × 155 mm, the hub, the cover, the bail and the hinge) and the base's 9. Everything fits the 220 mm bed.

### Files

- `saucer.scad`: the CAD.
  - The saucer's sizes are at the top (`SC`): measure yours and refit.
  - Set `part` to a name in its dispatch list. `assembly` shows the ring on its base, and `info` echoes the derived sizes.
- `../tools/build_saucer.py`: exports `mesh/sc_*.json` and `mesh/sp_*.json` for the viewer, and runs the checks:
  - clashes: on its own, as the hub drops in, hung, and on the base both resting and slapped flat;
  - whether the twist lock holds;
  - the plunger's contact and the spring's force;
  - print sizes, with each part turned to its smallest footprint;
  - filament by colour, and the swing.

### Before printing it for real

1. Buy one saucer and measure it: across the top, across the bottom, the depth and the lip's width.
2. Test the glow with nothing printed. Stand the saucer upside down on printer paper and tape the strip round the inside of its rim, LEDs facing in. Put the baking paper under the face and switch on.
3. Test the spring in the printed cylinder and plunger.
4. Then add the lap joints, the clips for the strip and the cables, and the bank's cradle.

## Wide ring, all printed

![The wide ring](images/ring.png)

A flat glowing ring, 333 mm across and 24 mm thick (38 mm at the hub). Viewer: [`ring.html`](ring.html).
Its face prints in 4 glued quarters, so the seams sit in the glow: the saucer ring above replaces it.

**Nothing new to buy but one steel spring for the base,** a few dollars. Every other part is from the stick's
list or the house:

- the uncut strip, bank, board, sensor, switch cable, USB cable and socket;
- 4 × M3 × 10 screws per ring, epoxy and a glue stick;
- white printer paper, about 4 sheets per ring.

### How it works

- **The light:**
  - The uncut 1 m strip makes one flat turn round the inside of the rim, LEDs facing in. The rim is 1020 mm round, leaving a 20 mm gap at 6 o'clock for the wires.
  - The light runs inward between white printer paper on the back plate and the natural-PETG face, and leaves through the face.
  - The result is a band 69 mm wide (r 86 to 155), 522 cm² face on. That's about 3 times the stick's 166 cm² seen from the side.
- **Even glow:**
  - The face is 1.0 mm thick at the hub and rises in 7 steps to 3.4 mm at the rim. Paper also goes round the hub wall.
  - A Monte Carlo model of the light box puts the band within about ±8 % from edge to edge.
  - With a plain 2 mm face it was 4 times brighter at the rim than at the hub. Paper round the hub wall made the biggest difference.
  - The thicknesses are a guess at natural PETG's transmission, so a glow wedge settles them first.
- **Structure:**
  - The face stands on 12 natural-PETG posts at the hour positions, over a back ribbed underneath, with the rim wall all round.
  - The back is natural PETG behind the paper, so the back glows faintly. It's natural rather than black to save black filament.
- **Hub:**
  - A black cup, 172 mm across, holds the bank, board, sensor, switch box and USB joint.
  - The button and the USB-C socket come out of the back. The front cover with the V has 4 screws.
- **Hanging:** a bail at 12 o'clock takes the stick's carabiner. The ring faces along the bar and swings at about 0.9 Hz.
- **Spring base** (`pad_*`):
  - The ring's hinge clip at 6 o'clock hooks onto a printed pin, or an M6 bolt. To unhook it, slide the ring toward you.
  - A printed plunger on a steel compression spring pushes on the back's rib at 6 o'clock and holds the ring at 20°.
  - A slap pushes it down 14 mm onto two TPU bumpers under the ribs at 3 and 9 o'clock, then it springs back.
  - 3 printed stakes hold the base down.
- **The spring to buy:** about 5/8 in (16 mm) across or less, and 2½–3 in (64–76 mm) long.
  - On a kitchen scale, pushing it to half its length should read about 3½–4 kg (8–9 lb).
  - At rest it holds about 38 N.
  - Free alternative: a TPU loop, but TPU can slowly take a set under load and in the sun.
- **Mass and filament:**
  - About 960 g with the bank (the stick is about 690 g).
  - Each ring and its base: about 390 g of natural PETG, 370 g of black PETG and 12 g of TPU.
- **Prints:** 16 pieces for the ring and 9 for the base.
  - The face, back and rim are each 4 quarters (each about 167 × 167 mm), glued with epoxy. Everything fits the 220 mm bed.

### Files

- `ring.scad`: the CAD. Set `part` to a name in its dispatch list; `assembly` shows the ring on its base, and `info` echoes the plunger's heights.
- `../tools/build_ring.py`: exports `mesh/ring_*.json` and `mesh/pad_*.json` for the viewer, and runs the checks:
  - clashes: on its own, hung, and on the base both resting and slapped flat;
  - the plunger's contact and the spring's force;
  - print sizes;
  - filament by colour;
  - the swing.

### Before printing it for real

1. **A glow wedge:** a 30° slice of the back, face and rim, with paper on the back.
   - Lay part of the strip along its rim and switch on.
   - Adjust the face's steps until the band glows evenly.
2. **A spring test:** the cylinder and plunger with your spring.
3. **Then the real parts:**
   - the quarter splits and joints;
   - the strip's channel;
   - the wire path from 6 o'clock into the hub;
   - the bank's cradle;
   - the screw holes.

## Earlier mock-ups

The **halo disc** (200 mm, a glowing rim), its TPU-loop spring base and the **big hoop** (361 mm on three spokes).
CAD: `disc.scad`, checks: `../tools/build_disc.py`, viewer: [`halo.html`](halo.html), image: `images/mockups.png`.
