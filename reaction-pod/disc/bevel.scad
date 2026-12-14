// =====================================================================
//  BEVEL HALO  -  concept mock-up: an 8.5 in black striker with a glowing halo round it
//  Parametric OpenSCAD model. Units: millimetres. OpenSCAD 2021.01+
//
//  Three printed parts, nothing glued, no paper, nothing bought but a spring for the ground base:
//    - the base (black): one print. A post-like ring (the carrier) stands in the middle; the strip
//      wraps round it twice, LEDs facing out. The electronics sit inside the carrier.
//    - the diffuser (natural): ONE piece, 215 mm across, so there are no seams in the light. A short
//      vertical wall and a 45 degree bevel. It drops over the carrier and twists 30 degrees onto
//      the base (3 lugs, a bayonet), like a jar lid.
//    - the striker (black): 173 mm across, 4 screws into the carrier's top. Kids hit this.
//  The light goes straight from the LEDs to the diffuser, 22 mm away: no light box, no reflector.
//  The strip's two turns are level, not a spiral: at 12 o'clock it gets a quarter twist, lifts one
//  row and twists back (a spiral makes one side of the bevel 65 % brighter, with a step).
//  The bevel has a raised band in the middle (2.4 mm thick, the rest 1.2 mm): the light model puts
//  the halo within about +-9 % across its width with it.
//
//  bv_*   the ring, in its own frame: axis Z, face along +Z, z = 0 the base's top round the carrier,
//         +Y is 12 o'clock.
//  bp_*   the spring base, in ground coordinates (as disc/saucer.scad's sp_*).
//  A mock-up: the detent that clicks the bayonet shut and the strip's clips are not drawn.
// =====================================================================

use <../cad/pod.scad>       // v_glyph()
use <ring.scad>             // rig_loop()
use <../stick/stick.scad>   // rig_carabiner()

part = "bv_base";

$fa = 2;
$fs = 0.5;
E = 0.01;

module ccube(s, z0) translate([-s[0] / 2, -s[1] / 2, z0]) cube(s);
module box(x0, x1, y0, y1, z0, z1) translate([min(x0, x1), min(y0, y1), min(z0, z1)])
    cube([abs(x1 - x0), abs(y1 - y0), abs(z1 - z0)]);
function polar(r, a) = [r * cos(a), r * sin(a)];

// ---------------------------------------------------------------- bought parts (as Light Stick v3)
BANK   = [84, 53.2, 26];     // INIU P50, lying flat; ports on the -x end
PLUG_A = [32, 20, 11.5];
PLUG_C = [26, 12, 7];
SWBOX  = [36, 12, 14];       // switch box, button out of the back
STRIP_W = 12;
LED_PITCH = 1000 / 144;

// ---------------------------------------------------------------- the halo
R_OUT  = 107.5;              // the diffuser's outside: 215 mm across (8.5 in)
R_WI   = 105.9;              // its vertical wall's inside (1.6 mm)
Z_DB   = -6;                 // its bottom edge, on the base's ledge
Z_KN   = 12;                 // the wall's top outside: the bevel starts here
C_OUT  = R_OUT + Z_KN;       // the bevel's outside: r + z = 119.5 (45 degrees)...
C_BAND = C_OUT + 1.2 * sqrt(2);   // ...raised 1.2 mm between these radii...
BAND   = [89, 99];
C_IN   = C_OUT - 1.2 * sqrt(2);   // ...and its inside: r + z = 117.8
R_BI   = 85;                 // the bevel's inner edge, just outside the LEDs
R_CS   = 81.45;              // the carrier's outside: the strip's back. 2 turns of 513 mm
R_CI   = 79.05;              // the carrier's inside
ROWS   = [3, 16];            // the strip's two turns: their bottom edges
JOG    = [74, 98];           // the lift from the bottom turn to the top one (12 o'clock); the strip starts at 98
Z_CT   = C_OUT - R_BI + 0.3; // the carrier's top = the striker's underside: 34.8
R_ST   = 86.5;               // the striker: 173 mm across, over the bevel's inner 1.5 mm
ST_T   = 5;
BOSS   = [75.5, 8, [45 : 90 : 315]];   // the striker's 4 screws (M3 x 10): r, boss diameter, angles
// the base: a black cup under the halo; the diffuser twists onto its rim
Z_BK   = -20;                // its back
R_BK   = 95.5;               // the back's edge; the side runs up at 45 degrees to the ledge
Z_FL   = -17.6;              // the electronics' floor, inside the carrier
R_RIM  = 105.6;              // the rim inside the diffuser's wall, with the bayonet's grooves
LUG    = [103.3, 14, [30, 150, 270]];  // the diffuser's lugs: tip r, width (deg), angles once twisted shut
TWIST  = 30;
KEY    = [0, 180];          // the striker's keys: they sit in notches in the diffuser's inner edge, so it can't untwist
C_SOCK = [-35, -42];         // USB-C panel socket, through the back, flush
C_SW   = [-22, 50];          // switch box: its button through the back
EYE    = [121, 6.5];         // the hanging eye at 12 o'clock: centre y, hole radius (z Z_BK..-8.5)
Z_TAB  = -8.5;               // top of the hinge hooks, under the diffuser's edge
Z_EYE  = -13;                // top of the eye tab: 7 mm thick, to fit inside a carabiner
H_PIN  = [-112, -13.5, 4];   // hinge pin for the spring base: y, z, radius
H_HOOK = 24;                 // the hinge hooks: x

function bevel_out(r) = (r >= BAND[0] && r <= BAND[1]) ? C_BAND - r : C_OUT - r;

// ===================================================================== the parts
// the base: one black print, back down. Solid (sparse infill) under the halo, the bay inside the carrier.
module bv_base() difference() {
    union() {
        rotate_extrude($fn = 720) polygon([[0, Z_BK], [R_BK, Z_BK], [R_OUT, Z_BK + R_OUT - R_BK], [R_OUT, Z_DB],
            [R_RIM, Z_DB], [R_RIM, 0], [R_CS, 0], [R_CS, Z_CT], [R_CI, Z_CT], [R_CI, Z_FL], [0, Z_FL]]);
        for (a = BOSS[2]) translate(concat(polar(BOSS[0], a), [Z_FL - E])) cylinder(d = BOSS[1], h = Z_CT - Z_FL + E);
        translate(concat(C_SOCK, [Z_FL - E])) cylinder(d = 34, h = 3.6);          // the socket's boss
        bv_eye_tab();
        for (s = [-1, 1]) bv_hook(s);
    }
    // the bayonet: an entry channel for each lug, then a groove it twists along (shut = clockwise, from the front)
    for (a = LUG[2]) {
        rotate(a + TWIST - LUG[1] / 2 - 2) rotate_extrude(angle = LUG[1] + 4, $fn = 720)
            translate([LUG[0] - 0.3, Z_DB - E]) square([5, -Z_DB + 1]);
        rotate(a - LUG[1] / 2 - 2) rotate_extrude(angle = LUG[1] + TWIST + 4, $fn = 720)
            polygon([[LUG[0] - 0.3, Z_DB - E], [R_OUT + 1, Z_DB - E], [R_OUT + 1, -3.7 + R_OUT + 1.3 - LUG[0]], [LUG[0] - 0.3, -3.7]]);
    }
    for (a = BOSS[2]) translate(concat(polar(BOSS[0], a), [Z_CT - 14])) cylinder(d = 2.5, h = 15);
    translate(concat(C_SOCK, [Z_BK - 1])) { cylinder(d = 27.4, h = 2.6 + 1); cylinder(d = 22.2, h = 10); }
    translate([C_SW[0], C_SW[1], Z_BK - 1]) ccube([12, 8, 6], 0);
    rotate(JOG[1]) translate([R_CI - 1, 0, ROWS[0] + 6]) rotate([0, 90, 0]) cylinder(d = 7, h = 5);   // the strip's wires
    translate([0, EYE[0], Z_BK - 1]) cylinder(r = EYE[1], h = 20);
    for (s = [-1, 1]) translate([s * H_HOOK, 0, 0]) {
        translate([-6, H_PIN[0], H_PIN[1]]) rotate([0, 90, 0]) cylinder(r = H_PIN[2] + 0.25, h = 12);
        translate([-6, H_PIN[0], H_PIN[1] - H_PIN[2] - 0.2]) cube([12, 13, 2 * H_PIN[2] + 0.4]);
    }
}
module bv_eye_tab() hull() {
    box(-9, 9, 88, 96, Z_BK, Z_EYE);
    translate([0, EYE[0], Z_BK]) cylinder(r = 13, h = Z_EYE - Z_BK);
}
// a C-hook round the base's pin, open toward the middle: slide the ring toward you, then lift it off
module bv_hook(s) translate([s * H_HOOK - 5, 0, 0]) intersection() {
    hull() {
        translate([0, -98, Z_BK]) cube([10, 8, 3]);
        translate([0, H_PIN[0], H_PIN[1]]) rotate([0, 90, 0]) cylinder(r = 7, h = 10);
        translate([0, H_PIN[0] + 4, Z_BK]) cube([10, 1, 1]);
    }
    translate([-1, -200, Z_BK]) cube([12, 200, Z_TAB - Z_BK]);
}
// the diffuser: natural PETG, one print, bottom edge down. The wall, then the bevel growing inward at 45 degrees.
module bv_diffuser() difference() {
  union() {
    rotate_extrude($fn = 720) polygon([[R_OUT, Z_DB], [R_OUT, Z_KN], [BAND[1], C_OUT - BAND[1]], [BAND[1], C_BAND - BAND[1]],
        [BAND[0], C_BAND - BAND[0]], [BAND[0], C_OUT - BAND[0]], [R_BI, C_OUT - R_BI], [R_BI, C_IN - R_BI],
        [R_WI, C_IN - R_WI], [R_WI, Z_DB]]);
    for (a = LUG[2]) rotate(a - LUG[1] / 2) rotate_extrude(angle = LUG[1], $fn = 360)
        polygon([[LUG[0], Z_DB], [R_WI + E, Z_DB], [R_WI + E, -4 + R_WI - LUG[0]], [LUG[0], -4]]);
  }
    for (a = KEY) rotate(a - 3.5) rotate_extrude(angle = 7, $fn = 720) translate([R_BI - 1, 30]) square([R_ST - 0.1 - R_BI + 1, 6]);
}
module bv_diffuser_in() rotate(TWIST) bv_diffuser();      // as it drops on, before the twist
// the striker: black, 4 countersunk screws into the carrier's bosses
module bv_striker() difference() {
    union() {
        translate([0, 0, Z_CT]) hull() { cylinder(r = R_ST, h = ST_T - 1.5); cylinder(r = R_ST - 1.5, h = ST_T); }
        translate([0, 0, Z_CT - 3]) difference() { cylinder(r = R_CI - 0.3, h = 3 + E); translate([0, 0, -1]) cylinder(r = R_CI - 2.5, h = 5); }
        for (a = KEY) rotate(a - 3) rotate_extrude(angle = 6, $fn = 720) translate([R_BI + 0.3, Z_CT - 2.5]) square([R_ST - 0.4 - R_BI - 0.3, 2.5 + E]);
    }
    for (a = BOSS[2]) translate(concat(polar(BOSS[0], a), [0])) {
        translate([0, 0, Z_CT - 5]) cylinder(d = 3.4, h = 12);
        translate([0, 0, Z_CT + ST_T - 1.7]) cylinder(d1 = 3.4, d2 = 6.8, h = 1.7 + E);
    }
    for (a = BOSS[2]) translate(concat(polar(BOSS[0], a), [Z_CT - 4])) cylinder(d = BOSS[1] + 0.6, h = 4 + E);
}
module bv_v() translate([0, 0, Z_CT + ST_T - E]) linear_extrude(1) scale(1.6) v_glyph();
// the strip: the bottom turn from 98 deg round to 74, the lift, the top turn from 98 round to 74
function strip_at(u) =    // u along the strip, 0..1: [angle, bottom edge]
    let(L = 1000, l1 = (360 - (JOG[1] - JOG[0])) / 360, rs = R_CS + 0.25, len1 = l1 * 2 * PI * rs, lj = L - 2 * len1, s = u * L)
    s < len1 ? [JOG[1] + s / rs * 180 / PI, ROWS[0]] :
    s < len1 + lj ? let(f = (s - len1) / lj) [JOG[0] + 360 + f * (JOG[1] - JOG[0]), ROWS[0] + f * (ROWS[1] - ROWS[0])] :
    [JOG[1] + (s - len1 - lj) / rs * 180 / PI, ROWS[1]];
module bv_strip() let(k = 600) for (i = [0 : k - 1]) let(p0 = strip_at(i / k), p1 = strip_at((i + 1) / k))
    hull() for (p = [p0, p1]) rotate(p[0]) translate([R_CS + 0.1, -0.01, p[1]]) cube([0.5, 0.02, STRIP_W]);
// electronics, in the carrier: the bank and its plugs on the floor, the rest round it
module bv_bank()   box(-26, 58, -BANK[1] / 2, BANK[1] / 2, Z_FL, Z_FL + BANK[2]);
module bv_plug()   let(z = Z_FL + BANK[2] / 2) {
    box(-26 - PLUG_A[0], -26, -18, 2, z - PLUG_A[2] / 2, z + PLUG_A[2] / 2);
    box(-26 - PLUG_C[0], -26, 6, 18, z - PLUG_C[2] / 2, z + PLUG_C[2] / 2);
}
module bv_board()  { box(8, 40.3, 32, 51.7, Z_FL + 2.5, Z_FL + 4.1); box(12, 36, 34, 50, Z_FL + 2.5, Z_FL + 14.5); }
module bv_imu()    { box(20, 46, -56, -38.2, Z_FL + 2, Z_FL + 3.6); box(21, 45, -54, -40.2, Z_FL + 2, Z_FL + 6.6); }
module bv_switch() translate([C_SW[0], C_SW[1], Z_FL]) ccube(SWBOX, 0);
module bv_joint()  box(-14, 32, -36, -27, Z_FL, Z_FL + 9);
module bv_socket() translate([C_SOCK[0], C_SOCK[1], 0]) {
    translate([0, 0, Z_BK]) cylinder(d = 27, h = 2.5);
    translate([0, 0, Z_FL + 3.6]) cylinder(d = 29.5, h = 3, $fn = 6);
    translate([0, 0, Z_BK + 2.5]) cylinder(d = 20, h = 16);
}

// ===================================================================== SPRING BASE (ground coordinates)
// As disc/saucer.scad's: the ring hooks onto a pin at 6 o'clock and a plunger on a steel spring props
// it up at 20 degrees. Taller bumpers, as the ring's back is 20 mm behind its z = 0.
B_T     = 5;
ZF      = 45;                // the ring's z = 0 when it is slapped flat: its back on the bumpers
B_TILT  = 20;
PIN_G   = [H_PIN[0], ZF + H_PIN[1]];
B_BUMP  = [[49, -10], [-49, -10]];
B_STAKE = [[74, -10], [-74, -10], [0, 14]];
PL      = [-62, 30, 21, 22.5];    // y, dome radius, cup diameter, cup height
PL_BORE = [26, 31, 2, 22];
SPRING  = [16, 1.4, 10];
function pl_top(t) = let(m = tan(t), o = Z_BK - H_PIN[1], y0 = PIN_G[0] - o * sin(t), z0 = PIN_G[1] + o * cos(t))
    (z0 - m * y0) + m * PL[0] - PL[1] / cos(t) + PL[1];
function pl_inner(t) = pl_top(t) - (PL[1] - sqrt(PL[1] * PL[1] - PL[2] * PL[2] / 4)) - 2;
module on_base(t = B_TILT) translate([0, PIN_G[0], PIN_G[1]]) rotate([t, 0, 0])
    translate([0, -PIN_G[0], ZF - PIN_G[1]]) children();
module bp_plate() difference() {
    union() {
        box(-16, 16, PIN_G[0] - 10, 24, 0, B_T);
        box(-41, 41, PIN_G[0] - 10, PIN_G[0] + 10, 0, B_T);
        box(-80, 80, -20, 0, 0, B_T);
        for (s = [-1, 1]) for (x = [13, 35]) translate([s * x - 3, PIN_G[0], 0]) hull() {
            translate([0, -8, 0]) cube([6, 16, B_T]);
            translate([0, 0, PIN_G[1]]) rotate([0, 90, 0]) cylinder(r = 6.5, h = 6);
        }
        translate([0, PL[0], 0]) cylinder(d = PL_BORE[1], h = PL_BORE[3] + 2);
    }
    translate([-60, PIN_G[0], PIN_G[1]]) rotate([0, 90, 0]) cylinder(r = H_PIN[2] + 0.2, h = 120);
    translate([0, PL[0], PL_BORE[2]]) cylinder(d = PL_BORE[0], h = PL_BORE[3] - PL_BORE[2] + E);
    translate([0, PL[0], PL_BORE[3] - 1]) cylinder(d = PL[2] + 0.5, h = 10);
    for (p = B_STAKE) translate([p[0], p[1], -1]) ccube([6.4, 6.4, 10], 0);
}
module bp_pin() translate([-41, PIN_G[0], PIN_G[1]]) rotate([0, 90, 0]) cylinder(r = H_PIN[2], h = 82);
module bp_bumpers() for (p = B_BUMP) translate([p[0], p[1], B_T]) cylinder(d = 18, h = ZF + Z_BK - B_T);
module bp_plunger(t = B_TILT) let(top = pl_top(t), r = PL[2] / 2) translate([0, PL[0], 0]) difference() {
    union() {
        intersection() {
            translate([0, 0, top - PL[1]]) sphere(r = PL[1], $fn = 96);
            translate([0, 0, top - PL[3]]) cylinder(r = r, h = PL[3]);
        }
        translate([0, 0, top - PL[3]]) cylinder(r = r, h = PL[3] - 4);
        translate([0, 0, top - PL[3]]) cylinder(d = PL_BORE[0] - 1, h = 2);
    }
    translate([0, 0, top - PL[3] - 1]) cylinder(d = SPRING[0] + 1, h = pl_inner(t) - top + PL[3] + 1);
}
module bp_spring(t = B_TILT) let(h = pl_inner(t) - PL_BORE[2]) translate([0, PL[0], PL_BORE[2]])
    linear_extrude(height = h, twist = -360 * SPRING[2], slices = 24 * SPRING[2], convexity = 10)
        translate([(SPRING[0] - SPRING[1]) / 2, 0]) circle(d = SPRING[1], $fn = 12);
module bp_stakes() for (p = B_STAKE) translate([p[0], p[1], 0]) {
    ccube([28, 6, 3], B_T);
    hull() { ccube([6, 6, 1], B_T - 1); translate([0, 0, -140]) ccube([2, 2, 1], 0); }
}

// ===================================================================== dispatch
if (part == "bv_base")        bv_base();
if (part == "bv_diffuser")    bv_diffuser();
if (part == "bv_diffuser_in") bv_diffuser_in();
if (part == "bv_striker")     bv_striker();
if (part == "bv_v")           bv_v();
if (part == "bv_strip")       bv_strip();
if (part == "bv_bank")        bv_bank();
if (part == "bv_plug")        bv_plug();
if (part == "bv_board")       bv_board();
if (part == "bv_imu")         bv_imu();
if (part == "bv_switch")      bv_switch();
if (part == "bv_joint")       bv_joint();
if (part == "bv_socket")      bv_socket();
if (part == "bp_plate")       bp_plate();
if (part == "bp_pin")         bp_pin();
if (part == "bp_bumpers")     bp_bumpers();
if (part == "bp_spring")      bp_spring();
if (part == "bp_plunger")     bp_plunger();
if (part == "bp_plunger_flat") bp_plunger(0);
if (part == "bp_spring_flat")  bp_spring(0);
if (part == "bp_stakes")      bp_stakes();
if (part == "rig_loop")       rig_loop();
if (part == "rig_carabiner")  rig_carabiner();
if (part == "info") echo(carrier_top = Z_CT, turn = 2 * PI * (R_CS + 0.25), rest = pl_top(B_TILT), flat = pl_top(0),
    spring_rest = pl_inner(B_TILT) - PL_BORE[2], spring_flat = pl_inner(0) - PL_BORE[2],
    strip_end = strip_at(1), jog_start = strip_at(0.479));
if (part == "assembly") {
    bp_plate(); bp_pin(); bp_bumpers(); bp_spring(); bp_plunger();
    on_base() { bv_base(); bv_diffuser(); bv_striker(); bv_v(); }
}
