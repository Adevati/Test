// =====================================================================
//  SAUCER RING  -  concept mock-up: the wide ring with a bought face
//  Parametric OpenSCAD model. Units: millimetres. OpenSCAD 2021.01+
//
//  The glowing face is a 12 in clear vinyl plant saucer, upside down: one
//  piece, so there are no seams where it glows, and vinyl bends instead of
//  cracking. Everything printed sits behind it, where seams don't show.
//  No glue anywhere:
//    - the back prints in 4 quarters; zip ties through the saucer's lip
//      hold their outer edges, and the hub holds their inner edges
//    - the hub drops in from the front and twists 30 degrees: 4 lugs lock
//      under the quarters (a bayonet)
//    - the cover's 4 M3 screws go through the saucer into the hub, which
//      clamps the face and stops the hub turning back
//
//  The same electronics as Light Stick v3. The strip makes one turn on a
//  wall just inside the saucer's slope, LEDs facing in (123 of its 144 LEDs;
//  cut the last 21 off at the copper pads, no soldering). White printer paper
//  on the back and round the hub; baking paper under the face spreads the
//  light, and a second ring of it from 110 mm out evens it out.
//
//  sc_*   the ring, in its own frame: axis Z, face along +Z, z = 0 the top of
//         the back (under the paper), +Y is 12 o'clock.
//  sp_*   the spring base, in ground coordinates (as disc/ring.scad's pad_*,
//         with its pin 3 mm lower and its plunger pushing on a flat back).
//  This is a mock-up: no strip clips, lap joints or cable clips yet. The
//  saucer's sizes are typical: measure yours (across the top, across the
//  bottom, depth, lip width) and the printed parts get refitted to it.
// =====================================================================

use <../cad/pod.scad>       // v_glyph()
use <ring.scad>             // rig_loop()
use <../stick/stick.scad>   // rig_carabiner()

part = "sc_back";

$fa = 2;
$fs = 0.5;
E = 0.01;

module ccube(s, z0) translate([-s[0] / 2, -s[1] / 2, z0]) cube(s);
module box(x0, x1, y0, y1, z0, z1) translate([min(x0, x1), min(y0, y1), min(z0, z1)])
    cube([abs(x1 - x0), abs(y1 - y0), abs(z1 - z0)]);
module ring(r1, r2, z0, z1) translate([0, 0, z0]) difference() {
    cylinder(r = r2, h = z1 - z0);
    translate([0, 0, -1]) cylinder(r = r1, h = z1 - z0 + 2);
}
function polar(r, a) = [r * cos(a), r * sin(a)];

// ---------------------------------------------------------------- bought parts (as Light Stick v3)
BANK   = [84, 53.2, 26];     // INIU P50, lying flat; ports on the -x end
PLUG_A = [32, 20, 11.5];
PLUG_C = [26, 12, 7];
BOARD  = [32.3, 19.7, 1.6];  // Mini Sparkle Motion 6314
IMU    = [26, 17.8, 1.6];    // LSM6DSOX 4438
SWBOX  = [36, 12, 14];       // switch box, button out of the back
STRIP_W = 12;
LED_PITCH = 1000 / 144;

// ---------------------------------------------------------------- the saucer (bought)
SC    = [305, 267, 32, 1.2, 6];    // across the top (over the lip), across the bottom (the face), depth, wall, lip
R_LO  = SC[0] / 2;                 // the lip's outer edge
R_LI  = R_LO - SC[4];              // where the slope meets the lip
R_FL  = SC[1] / 2;                 // the flat face's edge
Z_SF  = SC[2];                     // the face's outside
Z_HT  = Z_SF - SC[3];              // the face's inside: the hub's top
SL_D  = SC[3] / sin(atan(SC[2] / (R_LI - R_FL)));        // the slope's wall, measured across
function sc_in(z) = (R_LI - SL_D) - (R_LI - R_FL) * z / Z_HT;   // the slope's inside at height z

// ---------------------------------------------------------------- the printed ring
R_QI   = 72;                 // the back's inner edge (bevelled on top, under the hub's ledge)
R_BK   = 155;                // the back's outer edge, just past the lip
Z_BK   = -4;                 // the back's underside: flat, so the quarters print flat
SEAMS  = [60 : 90 : 330];    // the quarters' joints (lap joints in the real parts)
R_PCB  = 137.4;              // the strip's back, on the carrier wall
CW     = 1.6;                // carrier wall
Z_CW   = 13;                 // top of the wall; a cone runs on up under the saucer's slope
POSTS  = [105, 6, [15 : 30 : 345]];   // posts under the face: r, diameter, angles
TIE_R  = 149.5;              // zip ties through the lip
TIES   = [15, 45, 75, 105, 135, 165, 195, 225, 315, 345];
BAIL_T = [83.5, 96.5];       // the bail's ties, either side of its eye
HINGE_T = [262, 278];        // the hinge's ties
WIRE_A = 266;                // the strip's wires: a groove under the paper, into the hub
R_HC   = 66;                 // hub: inside
R_HW   = 69;                 // hub: outside of the wall
Z_HF   = -16;                // hub: underside of the floor
BOSS   = [62, 8, [45 : 90 : 315]];   // the cover's 4 screws (M3 x 10)
LUG    = [80, 20, [15, 105, 195, 285]];   // bayonet lugs: tip r, width (deg), angles once locked
TWIST  = 30;                 // drop the hub in with its lugs in the notches, then twist it this far
C_SOCK = [-22, -44];         // USB-C panel socket, through the hub's floor
C_SW   = [0, 40];            // switch box: its button through the hub's floor
EYE    = [172, 6, 1];        // bail eye: centre y, hole radius, centre z
H_PIN  = [-148, -15, 4];     // hinge pin for the spring base: y, z, radius
H_HOOK = 45;

// the saucer, upside down: flat face, sloped side, lip on the back's rim
module sc_saucer() difference() {
    rotate_extrude($fn = 720) polygon([[0, Z_HT], [0, Z_SF], [R_FL, Z_SF], [R_LI, SC[3]], [R_LO, SC[3]], [R_LO, 0],
        [R_LI - SL_D, 0], [R_FL - SL_D, Z_HT]]);
    for (a = BOSS[2]) translate(concat(polar(BOSS[0], a), [Z_HT - 1])) cylinder(d = 3.4, h = 3);
    for (a = concat(TIES, BAIL_T, HINGE_T)) translate(concat(polar(TIE_R, a), [-1])) cylinder(d = 4, h = 4);
}
// the back: natural PETG, 4 quarters. A flat plate, the strip's wall and a cone that hides the strip
// behind the saucer's slope, and 12 posts that hold the face up when it's slapped.
module sc_back() difference() {
    union() {
        rotate_extrude($fn = 720) polygon([[R_QI, Z_BK], [R_BK, Z_BK], [R_BK, 0], [R_QI + 3, 0], [R_QI, -3]]);
        rotate_extrude($fn = 720) polygon([[R_PCB, -E], [R_PCB + CW, -E], [R_PCB + CW, Z_CW],
            [sc_in(Z_HT - 0.5) - 0.5, Z_HT - 0.5], [sc_in(Z_HT - 0.5) - 2.3, Z_HT - 0.5], [R_PCB, Z_CW]]);
        for (a = POSTS[2]) translate(concat(polar(POSTS[0], a), [-E])) cylinder(d = POSTS[1], h = Z_HT - 1);
    }
    for (a = SEAMS) rotate(a) translate([0, -0.15, -10]) cube([200, 0.3, 50]);
    for (a = LUG[2]) rotate(a - TWIST - 11) rotate_extrude(angle = 22, $fn = 720)
        translate([R_QI - 1, Z_BK - 1]) square([LUG[0] + 0.6 - R_QI + 1, 6]);           // notches for the lugs
    for (a = concat(TIES, BAIL_T, HINGE_T)) translate(concat(polar(TIE_R, a), [-10])) cylinder(d = 4, h = 20);
    rotate(WIRE_A) translate([R_QI - 1, -3, -2]) cube([R_PCB - R_QI + 1, 6, 3]);         // wire groove
}
// one quarter, the one at 12 o'clock, for the bed check
module sc_back_q() intersection() {
    sc_back();
    rotate(SEAMS[0]) rotate_extrude(angle = 90, $fn = 360) translate([0, -20]) square([200, 80]);
}
// the hub: a black cup for the electronics. Its ledge sits on the quarters' bevel; its lugs lock under them.
module sc_hub() difference() {
    union() {
        translate([0, 0, Z_HF]) cylinder(r = R_HW, h = 2);
        ring(R_HC, R_HW, Z_HF, Z_HT);
        rotate_extrude($fn = 360) polygon([[R_HW - E, Z_HT - 5], [R_QI, Z_HT - 2], [R_QI, Z_HT], [R_HW - E, Z_HT]]);   // collar under the face
        rotate_extrude($fn = 360) polygon([[R_HW - E, -5.7], [R_QI + 2.7 + 3, 3], [R_HW - E, 3]]);   // ledge, on the bevel
        for (a = LUG[2]) rotate(a - LUG[1] / 2) rotate_extrude(angle = LUG[1], $fn = 360)
            polygon([[R_HW - E, Z_BK - 0.4], [LUG[0], Z_BK - 0.4], [LUG[0], Z_BK - 1.4], [R_HW + 0.4, Z_HF], [R_HW - E, Z_HF]]);
        for (a = BOSS[2]) translate(concat(polar(BOSS[0], a), [Z_HF + 2 - E])) cylinder(d = BOSS[1], h = Z_HT - Z_HF - 2 + E);
    }
    for (a = BOSS[2]) translate(concat(polar(BOSS[0], a), [Z_HT - 20])) cylinder(d = 2.5, h = 21);
    translate([C_SOCK[0], C_SOCK[1], Z_HF - 4]) cylinder(d = 22.2, h = 8);
    translate([C_SW[0], C_SW[1], Z_HF - 4]) ccube([12, 8, 8], 0);
    rotate(WIRE_A) translate([R_HC - 1, -4, -2.5]) cube([16, 8, 4]);
}
// the cover, on the outside of the face: its 4 screws go through the saucer into the hub
module sc_cover() difference() {
    translate([0, 0, Z_SF]) hull() { cylinder(r = R_QI, h = 1.5); cylinder(r = R_QI - 1, h = 2.5); }
    for (a = BOSS[2]) translate(concat(polar(BOSS[0], a), [0])) {
        translate([0, 0, Z_SF - 1]) cylinder(d = 3.4, h = 5);
        translate([0, 0, Z_SF + 1]) cylinder(d = 6.5, h = 5);
    }
}
module sc_v() translate([0, 0, Z_SF + 2.5 - E]) linear_extrude(1) scale(1.05) v_glyph();
// clips over the lip and the back's edge, tied through the lip: the bail at 12 o'clock, the hinge at 6
module clip(a, span) rotate(a - span / 2) rotate_extrude(angle = span, $fn = 720)
    polygon([[R_LI + 0.7, 4.2], [R_BK + 3, 4.2], [R_BK + 3, Z_BK - 3], [140, Z_BK - 3], [140, Z_BK - 0.2],
        [R_BK + 0.2, Z_BK - 0.2], [R_BK + 0.2, SC[3] + 0.2], [R_LI + 0.7, SC[3] + 0.2]]);
module sc_bail() difference() {
    union() {
        clip(90, 18);
        hull() { box(-14, 14, R_BK + 1, R_BK + 3, EYE[2] - 5, EYE[2] + 5); translate([0, EYE[0], EYE[2] - 5]) cylinder(r = 14, h = 10); }
    }
    translate([0, EYE[0], EYE[2] - 6]) cylinder(r = EYE[1], h = 12);
    for (a = BAIL_T) translate(concat(polar(TIE_R, a), [-10])) cylinder(d = 4, h = 20);
}
// two C-hooks round the base's pin, open to the hub side: slide the ring toward you to unhook it
module sc_hinge() difference() {
    union() {
        clip(270, 40);
        for (s = [-1, 1]) translate([s * H_HOOK, 0, 0]) hull() {
            translate([-5, -152, Z_BK - 3]) cube([10, 12, 1]);
            translate([-5, H_PIN[0], H_PIN[1]]) rotate([0, 90, 0]) cylinder(r = 7.5, h = 10);
        }
    }
    for (s = [-1, 1]) translate([s * H_HOOK, 0, 0]) {
        translate([-6, H_PIN[0], H_PIN[1]]) rotate([0, 90, 0]) cylinder(r = H_PIN[2] + 0.25, h = 12);
        translate([-6, H_PIN[0], H_PIN[1] - H_PIN[2] - 0.2]) cube([12, 14, 2 * H_PIN[2] + 0.4]);
    }
    for (a = HINGE_T) translate(concat(polar(TIE_R, a), [-10])) cylinder(d = 4, h = 20);
}
// zip ties: through the lip and the back, round their edges (and round the clips at 12 and 6)
module tie(a, r_out, z_top, z_bot) rotate(a) rotate([90, 0, 0]) linear_extrude(3.6, center = true) difference() {
    translate([TIE_R - 0.6, z_bot - 1.2]) square([r_out + 1.2 - TIE_R + 0.6, z_top - z_bot + 2.4]);
    translate([TIE_R + 0.6, z_bot]) square([r_out - TIE_R - 0.6, z_top - z_bot]);
}
module sc_ties() {
    for (a = TIES) tie(a, R_BK + 0.2, SC[3] + 0.1, Z_BK - 0.1);
    for (a = concat(BAIL_T, HINGE_T)) tie(a, R_BK + 3.2, 4.3, Z_BK - 3.1);
}
// the baking paper under the face: a disc, and a second ring from 110 mm out (shown as one)
module sc_paper() ring(R_QI + 0.5, sc_in(Z_HT) - 0.6, Z_HT - 0.3, Z_HT - 0.05);
// the strip: one turn on the carrier wall, LEDs facing in, from just past the wire groove
module sc_strip() let(rs = R_PCB - 0.25, n = 123, L = n * LED_PITCH, a0 = WIRE_A - 4 / rs * 180 / PI, k = 300)
    for (i = [0 : k - 1]) let(s0 = i / k * L, s1 = (i + 1) / k * L)
        hull() for (s = [s0, s1]) rotate(a0 - s / rs * 180 / PI)
            translate([R_PCB - 0.5, -0.01, 0.05]) cube([0.45, 0.02, STRIP_W]);
// electronics, in the hub: the bank and its plugs on the floor, the board and the cable joint on top of the bank
module sc_bank()   box(-26, 58, -BANK[1] / 2, BANK[1] / 2, -14, -14 + BANK[2]);
module sc_plug()   let(z = -14 + BANK[2] / 2) {
    box(-26 - PLUG_A[0], -26, -18, 2, z - PLUG_A[2] / 2, z + PLUG_A[2] / 2);
    box(-26 - PLUG_C[0], -26, 6, 18, z - PLUG_C[2] / 2, z + PLUG_C[2] / 2);
}
module sc_board()  { box(-16, 16.3, -10, 9.7, 12.5, 14.1); box(-12, 12, -8, 8, 12.5, 24.9); }
module sc_imu()    { box(8, 34, -48, -30.2, -14, -12.4); box(9, 33, -46, -32.2, -14, -9.4); }
module sc_switch() translate([C_SW[0], C_SW[1], -14]) ccube(SWBOX, 0);
module sc_joint()  box(-23, 23, 13, 22, 12.5, 21.5);
module sc_socket() translate([C_SOCK[0], C_SOCK[1], 0]) {
    translate([0, 0, Z_HF - 2.5]) cylinder(d = 27, h = 2.5);
    translate([0, 0, -14]) cylinder(d = 29.5, h = 3, $fn = 6);
    translate([0, 0, -11]) cylinder(d = 20, h = 13);
}

// ===================================================================== SPRING BASE (ground coordinates)
// As disc/ring.scad's, with the pin 3 mm lower (the clips wrap the back's edge) and the plunger and
// the bumpers pushing on the back's flat underside.
B_T     = 5;
ZF      = 29;                // the ring's z = 0 when it is slapped flat: its back (z -4) on the bumpers
B_TILT  = 20;
PIN_G   = [H_PIN[0], ZF + H_PIN[1]];
B_BUMP  = [[98, 0], [-98, 0]];
B_STAKE = [[65, 0], [-65, 0], [0, 20]];
PL      = [-105, 30, 21, 22.5];   // y, dome radius, cup diameter, cup height
PL_BORE = [26, 31, 2, 22];
SPRING  = [16, 1.4, 10];
// the dome's top at tilt t: the dome touches the back's underside (ring z Z_BK), which turns about the pin
function pl_top(t) = let(m = tan(t), o = Z_BK - H_PIN[1], y0 = PIN_G[0] - o * sin(t), z0 = PIN_G[1] + o * cos(t))
    (z0 - m * y0) + m * PL[0] - PL[1] / cos(t) + PL[1];
function pl_inner(t) = pl_top(t) - (PL[1] - sqrt(PL[1] * PL[1] - PL[2] * PL[2] / 4)) - 2;
module on_base(t = B_TILT) translate([0, PIN_G[0], PIN_G[1]]) rotate([t, 0, 0])
    translate([0, -PIN_G[0], ZF - PIN_G[1]]) children();
module sp_plate() difference() {
    union() {
        box(-20, 20, -160, 30, 0, B_T);
        box(-66, 66, PIN_G[0] - 10, PIN_G[0] + 10, 0, B_T);
        box(-107, 107, -10, 10, 0, B_T);
        for (s = [-1, 1]) for (x = [36, 54]) translate([s * x - 3, PIN_G[0], 0]) hull() {
            translate([0, -8, 0]) cube([6, 16, B_T]);
            translate([0, 0, PIN_G[1]]) rotate([0, 90, 0]) cylinder(r = 6.5, h = 6);
        }
        translate([0, PL[0], 0]) cylinder(d = PL_BORE[1], h = PL_BORE[3] + 2);
    }
    translate([-80, PIN_G[0], PIN_G[1]]) rotate([0, 90, 0]) cylinder(r = H_PIN[2] + 0.2, h = 160);
    translate([0, PL[0], PL_BORE[2]]) cylinder(d = PL_BORE[0], h = PL_BORE[3] - PL_BORE[2] + E);
    translate([0, PL[0], PL_BORE[3] - 1]) cylinder(d = PL[2] + 0.5, h = 10);
    for (p = B_STAKE) translate([p[0], p[1], -1]) ccube([6.4, 6.4, 10], 0);
}
module sp_pin() translate([-62, PIN_G[0], PIN_G[1]]) rotate([0, 90, 0]) cylinder(r = H_PIN[2], h = 124);
module sp_bumpers() for (p = B_BUMP) translate([p[0], p[1], B_T]) cylinder(d = 18, h = ZF + Z_BK - B_T);
module sp_plunger(t = B_TILT) let(top = pl_top(t), r = PL[2] / 2) translate([0, PL[0], 0]) difference() {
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
module sp_spring(t = B_TILT) let(h = pl_inner(t) - PL_BORE[2]) translate([0, PL[0], PL_BORE[2]])
    linear_extrude(height = h, twist = -360 * SPRING[2], slices = 24 * SPRING[2], convexity = 10)
        translate([(SPRING[0] - SPRING[1]) / 2, 0]) circle(d = SPRING[1], $fn = 12);
module sp_stakes() for (p = B_STAKE) translate([p[0], p[1], 0]) {
    ccube([28, 6, 3], B_T);
    hull() { ccube([6, 6, 1], B_T - 1); translate([0, 0, -140]) ccube([2, 2, 1], 0); }
}

// ===================================================================== dispatch
if (part == "sc_saucer")  sc_saucer();
if (part == "sc_back")    sc_back();
if (part == "sc_back_q")  sc_back_q();
if (part == "sc_hub")     sc_hub();
if (part == "sc_hub_in")  rotate(-TWIST) sc_hub();      // as it drops in, before the twist
if (part == "sc_cover")   sc_cover();
if (part == "sc_v")       sc_v();
if (part == "sc_bail")    sc_bail();
if (part == "sc_hinge")   sc_hinge();
if (part == "sc_ties")    sc_ties();
if (part == "sc_paper")   sc_paper();
if (part == "sc_strip")   sc_strip();
if (part == "sc_bank")    sc_bank();
if (part == "sc_plug")    sc_plug();
if (part == "sc_board")   sc_board();
if (part == "sc_imu")     sc_imu();
if (part == "sc_switch")  sc_switch();
if (part == "sc_joint")   sc_joint();
if (part == "sc_socket")  sc_socket();
if (part == "sp_plate")   sp_plate();
if (part == "sp_pin")     sp_pin();
if (part == "sp_bumpers") sp_bumpers();
if (part == "sp_spring")  sp_spring();
if (part == "sp_plunger") sp_plunger();
if (part == "sp_plunger_flat") sp_plunger(0);
if (part == "sp_spring_flat")  sp_spring(0);
if (part == "sp_stakes")  sp_stakes();
if (part == "rig_loop")      rig_loop();
if (part == "rig_carabiner") rig_carabiner();
if (part == "info") echo(sc_in_13 = sc_in(Z_CW), sc_in_top = sc_in(Z_HT), slope_d = SL_D, rest = pl_top(B_TILT), flat = pl_top(0),
    spring_rest = pl_inner(B_TILT) - PL_BORE[2], spring_flat = pl_inner(0) - PL_BORE[2],
    leds = floor(2 * PI * (R_PCB - 0.25) / LED_PITCH));
if (part == "assembly") {
    sp_plate(); sp_pin(); sp_bumpers(); sp_spring(); sp_plunger();
    on_base() { sc_saucer(); sc_back(); sc_hub(); sc_cover(); sc_bail(); sc_hinge(); sc_ties(); }
}
