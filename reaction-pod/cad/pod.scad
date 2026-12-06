// =====================================================================
//  REACTION POD  -  "Grid" two-ring reaction light
//  Parametric OpenSCAD model. Units: millimetres. OpenSCAD 2021.01+
//
//  Every part is modelled in its ASSEMBLED position (pod axis = Z,
//  floor contact at Z=0). Set print_orient=true to export a part laid
//  flat in its recommended print orientation.
//
//  Printed parts (8 + 2 tiny optional spacers):
//    top_body   black PETG    bezel + chamfer + both LED strip lands + light box
//    halo       translucent   top glowing ring (press fit, crush ribs)
//    band       translucent   side glowing band
//    cap_push / cap_prox  black PETG  strike cap with V (pick one)
//    deck       black PETG    hit-sensor deck: 3 switch towers / stops, IMU pad
//    base       black PETG    floor, battery bay, XIAO cradle, USB-C + switch,
//                             6 bottom-magnet pockets
//    bumper     TPU 95A       side impact ring (snaps into base channel)
//    foot       TPU 95A       bottom ring (dovetail groove)
//    lock_spacer x3 (PETG)    only for the fixed / proximity cap
//
//  Bought parts are the Amazon-available set in README.md: XIAO ESP32-C3,
//  WS2812B 144/m IP30 strip, 603450 1200 mAh LiPo, VL53L0X (GY-530) ToF
//  sensor, SS12D00G3 slide switch, 6 x 10 x 3 mm neodymium disc magnets,
//  3 x M3 x 10 pan-head screws. LEDs run straight off the LiPo (no boost,
//  no level shifter).
// =====================================================================

/* [View] */
part = "assembly"; // [assembly, top_body, halo, band, cap_push, cap_prox, deck, base, bumper, foot, lock_spacer, ghosts, ghosts_prox, v_logo]
print_orient = false;
cap_mode = "push"; // [push, prox]  (assembly view only)
show_ghosts = true;

gname = "";  // ghost item when part == "ghost"

/* [Logo] */
// Leave empty to use the built-in original V glyph (no licence issues).
// Or name an installed font, e.g. "Russo One" or "Tektur:style=Bold" (both SIL OFL).
v_font = "";
v_depth = 1.0;   // deboss depth on the cap face

/* [Hardware] */
// false: M3 x 10 pan- or button-head screws thread straight into 2.7 mm holes in the bosses.
// true:  M3 heat-set inserts (4.2 mm holes) for many open/close cycles.
use_inserts = false;
// Bottom magnets: 10 x 3 mm neodymium discs in pockets opened from the inside,
// 0.6 mm floor skin underneath, so the pull of the steel seats them against plastic.
use_magnets = true;

/* [Resolution] */
$fa = 2;
$fs = 0.5;

// ---------------------------------------------------------------- Z levels
Z_BASE_BOT = 1.5;    // underside of base (foot ring lifts it 1.5 off the ground)
Z_FLOOR    = 4.0;    // top of floor = where top_body stands
Z_BAND_BOT = 10.0;   // band seat / side light-box floor
Z_LIP      = 12.0;   // top of base lip & bumper = bottom of visible band
Z_DECK_BOT = 13.0;
Z_DECK_TOP = 15.5;
Z_TB_BOT   = 15.6;   // tower + light-box floor underside (crush bumps close 0.1 gap)
Z_LB_FLOOR = 17.6;   // light-box floor (top ring)
Z_SKIRT    = 21.0;   // bottom of top_body skirt = top of visible band
Z_BAND_TOP = 22.7;
Z_LID      = 23.0;   // side light-box ceiling
Z_LEDGE    = 31.0;   // halo seat
Z_TOP      = 34.0;   // overall height (without foot: 32.5)
CAP_T      = 4.0;
Z_CAP_BOT  = Z_TOP - CAP_T;          // 30.0
CAP_TRAVEL = 2.5;
Z_STOP     = Z_CAP_BOT - CAP_TRAVEL; // 27.5  top of switch towers = hard stop

// ---------------------------------------------------------------- radii
R_POD      = 63.5;   // Ø127 over bumper
R_BASE_OUT = 61.7;
R_BUMP_CH  = 60.9;   // bumper channel floor
R_GROOVE   = 60.7;   // base lip inner / top_body skirt inner
R_BAND_OUT = 60.5;   // side band Ø121
R_BAND_IN  = 58.5;
R_RING_IN  = 52.7;   // base outer ring inner edge
R_SW_OUT   = 52.5;   // shared wall: side strip land (Ø105)
R_SW_IN    = 50.5;   // shared wall: top light-box reflector
R_HALO_OUT = 50.3;
R_HALO_IN  = 44.2;
R_TW_OUT   = 44.0;   // tower: top strip land (Ø88)
R_TW_IN    = 42.0;
R_LIP      = 41.0;   // tower lip (retains cap flange)
R_CAP      = 40.8;   // visible strike face Ø81.6
R_CAP_FL   = 41.7;
R_DECK     = 43.6;
R_SKIRT    = 62.0;
R_BEZEL    = 54.0;   // flat top bezel outer edge

// ---------------------------------------------------------------- features
BOSS_R     = 48;  BOSS_ANG = [30, 150, 270];  BOSS_D = 8;
INSERT_D     = use_inserts ? 4.2 : 2.7;     // heat-set insert / self-tap pilot
INSERT_DEPTH = 10.0;                         // M3 x 10 under a pan head ends at z 12.9
SCREW_CB_D   = 6.6;                          // counterbore: pan (<= 6.0), button (5.7) or flat head
SCREW_CB_TOP = 2.9;                          // pan head (k <= 2.4) stays >= 0.5 above the ground
KEY_ANG    = 90;  KEY_W = 3.0;  KEY_SLOT_W = 3.6;
WIRE_ANG   = 128;                            // strip lead exits
SW_R       = 28;  SW_ANG = [90, 210, 330];   // switch towers (push) / spacer seats (prox)
TOWER_W    = 20;  TOWER_IN = 16.2;
MX_CUT     = 14.0; MX_PLATE = 1.5; Z_PLATE_TOP = 17.5;
COL_POS    = [[0, 40], [37.5, -10], [-37.5, -10]]; // deck support columns
XIAO_C     = [-26, 15];                          // XIAO ESP32-C3, standing, USB-C down
XIAO_W     = 17.5;                               // board width (a XIAO ESP32-C6 would need 17.8)
BAT_C      = [0, -19.5]; BAT_POCKET = [52.5, 35.6];  // 603450 LiPo 50 x 34 x 6 (+ PCM / tolerance)
BAT_SIZE   = [50, 34, 6];
SLIDE_C    = [19.5, 26];
SLIDE_BODY = [8.6, 3.6, 3.5]; SLIDE_LEVER = 3.0; SLIDE_SEAT = 1.0;  // SS12D00G3
PROX_C     = [0, 6];                             // proximity window, inside the V
DECK_HOLES = [[15, 30], [-12, -31], [-33, 4]];   // wire pass-throughs
NUB_D      = 7;   NUB_LEN = 1.0;                 // + M3 grub screw for fine adjust
MAG_D      = 10;  MAG_H = 3;  MAG_SKIN = 0.6;   // 10 x 3 mm disc, 0.6 floor skin below
MAG_POCKET = MAG_D + 0.3;  MAG_BOSS = MAG_D + 3;
MAG_TOP    = Z_BASE_BOT + MAG_SKIN + MAG_H + 0.5;  // boss rim 0.5 above the magnet (glue well)
MAG_POS    = [[42.9, 3], [-42.9, 3], [18.4, 39.4], [-18.4, 39.4],
              [34.8, -25.8], [-34.8, -25.8]];    // clear of battery, XIAO, switch, columns, bosses

E = 0.01;

// =================================================================== utils
module ring(r1, r2, z0, z1) {
    translate([0, 0, z0]) difference() {
        cylinder(r = r2, h = z1 - z0);
        translate([0, 0, -E]) cylinder(r = r1, h = z1 - z0 + 2*E);
    }
}
module at_xy(p, z = 0) translate([p[0], p[1], z]) children();
module ccube(s, z0) translate([-s[0]/2, -s[1]/2, z0]) cube(s);

// =================================================================== V logo
// Original glyph: forward-leaning V, faceted terminals, one horizontal
// "light gap" cut through both arms. Free to use, no font needed.
module v_glyph() {
    if (v_font != "") {
        text("V", size = 44, font = v_font, halign = "center", valign = "center");
    } else {
        W = 26; S = 9; H = 22; B = 4; GAP = 1.6; GY = 3.0; T = 4.0;
        yi = H - 2*H*(W - S)/(W - B);              // inner vertex (-12)
        multmatrix([[1, 0.12, 0, 0], [0, 1, 0, 0], [0, 0, 1, 0], [0, 0, 0, 1]])
        difference() {
            polygon([[-W, H - T], [-W + S, H], [0, yi], [W - S, H], [W, H - T],
                     [B, -H], [-B, -H]]);
            translate([-50, GY - GAP/2]) square([100, GAP]);
        }
    }
}

// =================================================================== TOP BODY
TB_PROFILE = [
    [R_TW_IN, Z_TB_BOT],
    [R_SW_IN, Z_TB_BOT],
    [R_SW_IN, Z_FLOOR],
    [R_SW_OUT, Z_FLOOR],
    [R_SW_OUT, Z_LID],
    [R_GROOVE, Z_LID],
    [R_GROOVE, Z_SKIRT],
    [R_SKIRT, Z_SKIRT],
    [R_SKIRT, 24.5],
    [R_BEZEL + 0.6, Z_TOP - 0.6],
    [R_BEZEL, Z_TOP],
    [R_SW_IN, Z_TOP],
    [R_SW_IN, Z_LEDGE],
    [R_SW_IN - 1, Z_LEDGE],
    [R_SW_IN - 1, Z_LEDGE - 1],
    [R_SW_IN, Z_LEDGE - 1],
    [R_SW_IN, Z_LB_FLOOR],
    [R_TW_OUT, Z_LB_FLOOR],
    [R_TW_OUT, Z_LEDGE - 1],
    [R_TW_OUT + 1, Z_LEDGE - 1],
    [R_TW_OUT + 1, Z_LEDGE],
    [R_TW_OUT, Z_LEDGE],
    [R_TW_OUT, Z_TOP],
    [R_LIP, Z_TOP],
    [R_LIP, Z_TOP - 1],
    [R_TW_IN, Z_TOP - 1]
];

module top_body() {
    difference() {
        union() {
            rotate_extrude($fa = 1) polygon(TB_PROFILE);
            for (a = BOSS_ANG) rotate(a) translate([BOSS_R, 0, Z_FLOOR])
                cylinder(d = BOSS_D, h = Z_TB_BOT - Z_FLOOR + E);
        }
        // M3 screw holes: self-tap pilots or heat-set inserts (screws come up through the base)
        for (a = BOSS_ANG) rotate(a) translate([BOSS_R, 0, Z_FLOOR - E])
            cylinder(d = INSERT_D, h = INSERT_DEPTH);
        // anti-rotation key slot for the cap
        rotate(KEY_ANG) translate([R_TW_IN - 0.1, -KEY_SLOT_W/2, Z_TB_BOT - 0.1])
            cube([0.9, KEY_SLOT_W, (Z_TOP - 1) - Z_TB_BOT + 0.1]);
        // top-ring strip leads: down through light-box floor
        rotate(WIRE_ANG) translate([R_TW_OUT + 2.6, 0, Z_TB_BOT - 0.2])
            cylinder(d = 4.5, h = 2.6);
        // side-band strip leads: through the shared wall, under the light box
        rotate(WIRE_ANG) translate([R_SW_IN - 0.2, -4, 10.6])
            cube([2.4, 8, 3.4]);
    }
}

// =================================================================== HALO
module halo() {
    difference() {
        union() {
            ring(R_HALO_IN, R_HALO_OUT, Z_LEDGE, Z_TOP);
            // 8 crush ribs -> tolerant press fit into the top_body slot
            for (i = [0:7]) rotate(i*45 + 22.5)
                translate([R_HALO_OUT - 0.3, -0.5, Z_LEDGE + 0.4])
                    cube([0.65, 1.0, 2.0]);
        }
        // soften the top edges
        rotate_extrude($fa = 1) {
            translate([R_HALO_OUT, Z_TOP]) rotate(45) square(0.5, center = true);
            translate([R_HALO_IN,  Z_TOP]) rotate(45) square(0.5, center = true);
        }
    }
}

// =================================================================== BAND
module band() ring(R_BAND_IN, R_BAND_OUT, Z_BAND_BOT, Z_BAND_TOP, $fa = 1);

// =================================================================== CAP
module cap(mode = "push") {
    difference() {
        union() {
            translate([0, 0, Z_CAP_BOT]) cylinder(r = R_CAP, h = CAP_T, $fa = 1);
            ring(R_CAP - 0.5, R_CAP_FL, 31.4, Z_TOP - 1);                 // retaining flange
            rotate(KEY_ANG) translate([R_CAP_FL - 0.5, -KEY_W/2, 31.4])
                cube([1.4, KEY_W, (Z_TOP - 1) - 31.4]);                  // key tab
            for (a = SW_ANG) rotate(a) translate([SW_R, 0, Z_CAP_BOT - NUB_LEN])
                cylinder(d = NUB_D, h = NUB_LEN + E);                     // switch nubs
            if (mode == "prox") at_xy(PROX_C, Z_STOP) difference() {      // sensor cradle: fits GY-530 (13.3 x 10.5) up to 25.8 x 18.3 boards
                ccube([25.8 + 2.4, 18.3 + 2.4, Z_CAP_BOT - Z_STOP + E], 0);
                ccube([25.8, 18.3, 10], -1);
            }
        }
        // V logo, debossed
        translate([0, 0, Z_TOP - v_depth]) linear_extrude(v_depth + 1) v_glyph();
        // top edge chamfer
        rotate_extrude($fa = 1) translate([R_CAP, Z_TOP]) rotate(45) square(0.9, center = true);
        // M3 grub-screw pilots in the nubs (fine-tune switch preload)
        for (a = SW_ANG) rotate(a) translate([SW_R, 0, Z_CAP_BOT - NUB_LEN - E])
            cylinder(d = 2.5, h = 4.5);
        if (mode == "prox") {
            at_xy(PROX_C, Z_CAP_BOT - 1) cylinder(d = 7, h = 10);               // window
            at_xy(PROX_C, Z_CAP_BOT - 1) cylinder(d = 11, h = 1 + 1.0);         // seat for 1 mm clear disc
        }
    }
}

// =================================================================== DECK
module tower_body(a) rotate(a) translate([SW_R, 0, 0]) ccube([TOWER_W, TOWER_W, Z_STOP - Z_DECK_BOT], Z_DECK_BOT);
module tower_cut(a) rotate(a) translate([SW_R, 0, 0]) {
    ccube([TOWER_IN, TOWER_IN, 20], Z_PLATE_TOP);                         // switch body above plate
    ccube([MX_CUT, MX_CUT, 3], Z_PLATE_TOP - MX_PLATE - 1);               // 14 x 14 plate cut-out
    ccube([15.4, 15.4, Z_PLATE_TOP - MX_PLATE - Z_DECK_BOT + 0.1], Z_DECK_BOT - 0.1); // clip relief
}

module deck() {
    difference() {
        union() {
            translate([0, 0, Z_DECK_BOT]) cylinder(r = R_DECK, h = Z_DECK_TOP - Z_DECK_BOT, $fa = 1);
            for (a = SW_ANG) tower_body(a);
            // crush bumps: take up stack tolerance under the top_body tower
            for (i = [0:5]) rotate(i*60) translate([42.8, 0, Z_DECK_TOP - E])
                cylinder(d = 1.6, h = 0.35 + E, $fn = 16);
        }
        for (a = SW_ANG) tower_cut(a);
        for (p = COL_POS) at_xy(p, Z_DECK_BOT - 1) cylinder(d = 3.4, h = 5, $fn = 24);
        at_xy(XIAO_C, Z_DECK_BOT - 1) ccube([5.2, XIAO_W + 0.7, 5], 0);
        for (p = DECK_HOLES) at_xy(p, Z_DECK_BOT - 1) cylinder(d = 7, h = 5);
        ccube([26, 18.5, 1], Z_DECK_TOP - 0.5);                                // IMU pad
    }
}

// =================================================================== BASE
module base() {
    difference() {
        union() {
            translate([0, 0, Z_BASE_BOT]) cylinder(r = R_BASE_OUT, h = Z_FLOOR - Z_BASE_BOT, $fa = 1);
            ring(R_RING_IN, R_BASE_OUT, Z_FLOOR - E, Z_BAND_BOT, $fa = 1);
            ring(R_GROOVE, R_BASE_OUT, Z_BAND_BOT - E, Z_LIP, $fa = 1);
            // deck support columns + locating pins
            for (p = COL_POS) at_xy(p, Z_FLOOR - E) {
                cylinder(d = 7, h = Z_DECK_BOT - Z_FLOOR + E);
                cylinder(d = 3.0, h = Z_DECK_BOT - Z_FLOOR + 1.8, $fn = 24);
            }
            // XIAO cradle
            at_xy(XIAO_C, Z_FLOOR - E) ccube([9, 22, 4], 0);
            // slide switch seat: holds the body lever-down, 1 mm above the floor
            at_xy(SLIDE_C, Z_FLOOR - E) ccube([SLIDE_BODY[0] + 3.6, SLIDE_BODY[1] + 3.6, SLIDE_SEAT + 2.0], 0);
            // magnet bosses (the 3 mm discs stand 1.1 proud of the 2.5 mm floor)
            if (use_magnets) for (p = MAG_POS) at_xy(p, Z_FLOOR - E)
                cylinder(d = MAG_BOSS, h = MAG_TOP - Z_FLOOR + E, $fn = 48);
            // battery retention ribs
            at_xy(BAT_C, Z_FLOOR - E) {
                for (s = [-1, 1]) translate([0, s*(BAT_POCKET[1]/2 + 0.5), 0]) ccube([36, 1, 3], 0);
                for (s = [-1, 1]) translate([s*(BAT_POCKET[0]/2 + 0.4), -1, 0]) ccube([0.8, 18, 3], 0);
            }
        }
        // bumper snap channel
        ring(R_BUMP_CH, R_BASE_OUT + 1, 4.0, 9.5, $fa = 1);
        // foot-ring dovetail groove (narrow mouth)
        rotate_extrude($fa = 1) polygon([[54.1, Z_BASE_BOT - 1], [58.9, Z_BASE_BOT - 1],
                                         [58.9, Z_BASE_BOT], [59.1, Z_BASE_BOT + 2.0],
                                         [53.9, Z_BASE_BOT + 2.0], [54.1, Z_BASE_BOT]]);
        // M3 clearance holes up into the top_body bosses, counterbored for pan / button heads
        for (a = BOSS_ANG) rotate(a) translate([BOSS_R, 0, 0]) {
            cylinder(d = 3.4, h = 10, $fn = 24);
            translate([0, 0, -1]) cylinder(d = SCREW_CB_D, h = SCREW_CB_TOP + 1, $fn = 32);
        }
        // magnet pockets, open to the inside
        if (use_magnets) for (p = MAG_POS) at_xy(p, Z_BASE_BOT + MAG_SKIN)
            cylinder(d = MAG_POCKET, h = 10, $fn = 48);
        // XIAO slot + USB-C plug opening (charge with the pod upside down)
        at_xy(XIAO_C, Z_FLOOR) ccube([4.9, XIAO_W + 0.4, 10], 0);
        at_xy(XIAO_C, 0) ccube([8.5, 13, 10], Z_BASE_BOT - 1);
        // slide switch: body pocket, lever slot + finger recess underneath
        at_xy(SLIDE_C, Z_FLOOR + SLIDE_SEAT) ccube([SLIDE_BODY[0] + 0.3, SLIDE_BODY[1] + 0.3, 10], 0);
        at_xy(SLIDE_C, 0) ccube([6.5, 2.4, Z_FLOOR + SLIDE_SEAT + E], 0);
        at_xy(SLIDE_C, 0) ccube([12, 8, 1.0 + Z_BASE_BOT], 0);
    }
}

// =================================================================== TPU
module bumper() {
    rotate_extrude($fa = 1) polygon([
        [61.6, Z_BASE_BOT], [R_POD - 0.6, Z_BASE_BOT], [R_POD, Z_BASE_BOT + 0.6],
        [R_POD, Z_LIP - 0.6], [R_POD - 0.6, Z_LIP], [61.6, Z_LIP],
        [61.6, 9.4], [61.0, 8.8], [61.0, 4.7], [61.6, 4.1]]);
}

module foot() {
    rotate_extrude($fa = 1) polygon([
        [54.5, 0], [58.5, 0], [59.0, 0.5], [59.0, 1.3], [58.85, Z_BASE_BOT],
        [59.05, Z_BASE_BOT + 1.95], [53.95, Z_BASE_BOT + 1.95], [54.15, Z_BASE_BOT],
        [54.0, 1.3], [54.0, 0.5]]);
}

module lock_spacer(a = 90) rotate(a) translate([SW_R, 0, 0]) difference() {
    ccube([TOWER_W, TOWER_W, CAP_TRAVEL], Z_STOP);
    ccube([TOWER_IN + 0.4, TOWER_IN + 0.4, 10], Z_STOP - 1);
}

// =================================================================== GHOSTS
// Reserved envelopes of bought parts (for fit checking, not printed).
GHOSTS_PUSH = ["battery", "foam", "xiao", "slide", "imu", "antenna",
               "strip_side", "strip_top", "magnets", "screws", "mx"];
GHOSTS_PROX = ["battery", "foam", "xiao", "slide", "imu", "antenna",
               "strip_side", "strip_top", "magnets", "screws", "prox"];
module ghost(g) {
    if (g == "battery") color("silver") at_xy(BAT_C, Z_FLOOR) ccube(BAT_SIZE, 0);      // 603450 1200 mAh LiPo
    if (g == "foam")    color("#3a3a3a") at_xy(BAT_C, Z_FLOOR + BAT_SIZE[2]) ccube([46, 30, 1.5], 0);
    if (g == "xiao")    color("#1e7a3c") at_xy(XIAO_C, Z_FLOOR) ccube([4.5, XIAO_W, 21.2], 0); // XIAO ESP32-C3 standing
    if (g == "slide")   color("#999") at_xy(SLIDE_C, 0) {                              // SS12D00G3, lever down
        ccube(SLIDE_BODY, Z_FLOOR + SLIDE_SEAT);
        ccube([1.5, 1.5, SLIDE_LEVER], Z_FLOOR + SLIDE_SEAT - SLIDE_LEVER);              // lever (centre)
        ccube([6.0, 1.0, 3.5], Z_FLOOR + SLIDE_SEAT + SLIDE_BODY[2]);                    // 3 pins + solder
    }
    if (g == "imu")     color("#d1a02d") ccube([21.2, 16.4, 3.3], Z_DECK_TOP);           // optional MPU-6050 (GY-521)
    if (g == "antenna") color("#ffcc00") rotate(30) translate([30, 0, Z_DECK_TOP]) rotate(90) ccube([30, 15, 1], 0);
    if (g == "strip_side") color("white") ring(R_SW_OUT + 0.02, R_SW_OUT + 2, 10.5, 22.5, $fa = 1);
    if (g == "strip_top")  color("white") ring(R_TW_OUT + 0.02, R_TW_OUT + 2, 17.8, 29.8, $fa = 1);
    if (g == "mx") for (a = SW_ANG) rotate(a) translate([SW_R, 0, 0]) color("#e33") {
        ccube([14, 14, 5.0], Z_PLATE_TOP - 5.0);      // housing below plate
        ccube([15.6, 15.6, 6.6], Z_PLATE_TOP);        // housing above plate
        ccube([6, 4, 3.6], Z_PLATE_TOP + 6.6);        // stem, top ~ plate + 10.2
    }
    if (g == "magnets") color("#8a8f96") for (p = MAG_POS)                              // 6 x 10 x 3 mm discs
        at_xy(p, Z_BASE_BOT + MAG_SKIN) cylinder(d = MAG_D, h = MAG_H, $fn = 48);
    if (g == "screws") color("#b8bec6") for (a = BOSS_ANG) rotate(a) translate([BOSS_R, 0, 0]) {
        translate([0, 0, SCREW_CB_TOP - 2.4]) cylinder(d = 6.0, h = 2.4, $fn = 32);       // M3 pan head (worst case)
        translate([0, 0, SCREW_CB_TOP]) cylinder(d = 2.6, h = 10, $fn = 16);             // M3 x 10 shank (minor dia)
    }
    if (g == "prox") color("#2dd1c4") at_xy(PROX_C, Z_CAP_BOT - 3.2) ccube([13.3, 10.5, 3.2], 0); // VL53L0X GY-530
}
module ghosts(mode = "push") for (g = (mode == "push" ? GHOSTS_PUSH : GHOSTS_PROX)) ghost(g);

// =================================================================== ASSEMBLY
module pod(mode = "push") {
    color("#151719") top_body();
    color("#8fe9ff", 0.75) halo();
    color("#8fe9ff", 0.75) band();
    color("#1b1d20") cap(mode);
    color("#26292d") deck();
    color("#151719") base();
    color("#0b0b0b") bumper();
    color("#0b0b0b") foot();
    if (mode == "prox") for (a = SW_ANG) color("#444") lock_spacer(a);
    if (show_ghosts) ghosts(mode);
}

// print orientation: flip parts whose best face is the top
module oriented(flip, z0) {
    if (!print_orient) children();
    else if (flip) translate([0, 0, Z_TOP]) mirror([0, 0, 1]) children();   // top face on the bed
    else translate([0, 0, -z0]) children();
}

if (part == "assembly")    pod(cap_mode);
if (part == "top_body")    oriented(true)  top_body();
if (part == "halo")        oriented(false, Z_LEDGE) halo();
if (part == "band")        oriented(false, Z_BAND_BOT) band();
if (part == "cap_push")    oriented(true)  cap("push");
if (part == "cap_prox")    oriented(true)  cap("prox");
if (part == "deck")        oriented(false, Z_DECK_BOT) deck();
if (part == "base")        oriented(false, Z_BASE_BOT) base();
if (part == "bumper")      oriented(false, Z_BASE_BOT) bumper();
if (part == "foot")        oriented(false, 0) foot();
if (part == "lock_spacer") oriented(false, Z_STOP) lock_spacer(0);
if (part == "ghosts")      ghosts("push");
if (part == "ghosts_prox") ghosts("prox");
if (part == "ghost") ghost(gname);
if (part == "v_logo")      linear_extrude(1) v_glyph();
// viewer only: the colour-swap layer that shows at the bottom of the V deboss
if (part == "v_inlay")     translate([0, 0, Z_TOP - v_depth]) linear_extrude(0.3) v_glyph();
