// =====================================================================
//  WIDE RING  -  concept mock-up: a flat glowing ring, 333 mm across
//  Parametric OpenSCAD model. Units: millimetres. OpenSCAD 2021.01+
//
//  The same electronics as Light Stick v3 (one uncut 1 m strip of 144 LEDs,
//  INIU P50 bank, Mini Sparkle Motion, LSM6DSOX, switch cable, USB-C socket).
//  Nothing new to buy: the reflector is white printer paper.
//
//  The strip makes one flat turn round the inside of the rim, LEDs facing
//  in. Their light runs inward between a white back (paper on a plate)
//  and a natural-PETG face, and leaves through the face: a glowing
//  band 69 mm wide, from the black hub to the black bezel. The face is
//  thin near the hub and thick near the rim, so the band glows evenly
//  (Monte Carlo light model: within about 8 % from edge to edge).
//
//  ring_*  the ring, in its own frame: its axis is Z, its face looks along
//          +Z, z = 0 is the top of the back plate (under the paper), and +Y
//          is 12 o'clock (up, when it hangs).
//  pad_*   the spring base, in ground coordinates: Z up, ground at Z = 0,
//          the kid stands at -Y. The ring hooks onto its pin at 6 o'clock
//          and a plunger on a steel spring props it up at 20 degrees.
//  This is a mock-up: no print splits, joints or strip channel yet.
// =====================================================================

use <../cad/pod.scad>       // v_glyph()
use <../stick/stick.scad>   // rig_carabiner(), yz_band()

part = "ring_face";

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
BANK   = [84, 53.2, 26];     // INIU P50, lying flat: length (x), width (y), thickness (z); ports on the -x end
PLUG_A = [32, 20, 11.5];     // USB-A plug of the switch cable
PLUG_C = [26, 12, 7];        // USB-C plug of the charging socket's cable
BOARD  = [32.3, 19.7, 1.6];  // Mini Sparkle Motion 6314
BOARD_H = 12.4;
IMU    = [26, 17.8, 1.6];    // LSM6DSOX 4438
IMU_H  = 4.6;
SWBOX  = [36, 12, 14];       // switch box, button down (out of the back)
JOINT  = [46, 9, 17];        // USB-A socket and USB-C plug, lying flat
STRIP_W = 12;
STRIP_L = 1000;

// ---------------------------------------------------------------- the ring
R_STRIP = 162.6;             // the rim wall's inside: the strip's back. 1021 mm round, a 20 mm gap
R_OUT   = 166.6;             // outside of the rim
R_HUB   = 86;                // the hub: the band glows from here...
R_BEZ   = 155;               // ...out to the bezel
GAP_A   = 270;               // the strip's two ends meet at 6 o'clock
Z_FACE  = 19.5;              // the face's outside
Z_TOP   = 22;                // the bezel's and the hub cover's outside
// Face thickness, natural PETG, in 7 steps of 2 layers: thin near the hub lets more light
// out there, thick near the rim holds it back. Tune the steps with a test piece.
F_T     = [1.0, 1.4, 1.8, 2.2, 2.6, 3.0, 3.4];
F_STEP  = (R_BEZ - R_HUB) / len(F_T);
function face_t(r) = F_T[max(0, min(len(F_T) - 1, floor((r - R_HUB) / F_STEP)))];
F_R     = [83, 162.4];       // the face: its inner edge on the hub wall, its outer edge inside the rim wall
POST    = [122, 8];          // 12 natural-PETG posts hold the face off the back: radius, diameter
ANG12   = [0 : 30 : 330];    // the hour positions: posts, and the back's radial ribs
RIB     = [97, 155, 3, 4];   // back ribs: r from, to, width, depth
C_SOCK  = [-28, -42];        // USB-C panel socket (Adafruit 4218), through the hub's back
C_SW    = [0, 42];           // switch box: its button through the hub's back
BOSS    = [78, 8, [45 : 90 : 315]];   // the hub cover's 4 screws (M3 x 10): r, boss diameter, angles
EYE     = [184, 6, 10];      // bail eye: centre y, hole radius, centre z
H_PIN   = [-148, -12, 4];    // hinge pin for the spring base: y, z, radius (printed, or an M6 bolt)
H_HOOK  = 45;                // the two hinge hooks: x

// the face: flat outside, stepped inside, with the 12 posts
module ring_face() {
    rotate_extrude($fn = 720) polygon(concat(
        [[F_R[0], Z_FACE], [F_R[1], Z_FACE], [F_R[1], Z_FACE - F_T[len(F_T) - 1]]],
        [for (k = [len(F_T) - 1 : -1 : 1]) each [[R_HUB + k * F_STEP, Z_FACE - F_T[k]], [R_HUB + k * F_STEP, Z_FACE - F_T[k - 1]]]],
        [[F_R[0], Z_FACE - F_T[0]]]));
    for (a = ANG12) translate(concat(polar(POST[0], a), [0])) cylinder(d = POST[1], h = Z_FACE - face_t(POST[0]) + E);
}
// the back: a natural-PETG plate with white printer paper glued on top, ribbed underneath.
// Natural, not black, to save black filament: the little light that gets through the paper
// gives the back a faint glow.
module ring_back() {
    rotate_extrude($fn = 720) polygon([[R_HUB + 0.2, 0], [R_OUT, 0], [R_OUT, -0.5], [R_OUT - 1.5, -2], [R_HUB + 0.2, -2]]);
    ring(POST[0] - 2, POST[0] + 2, -2 - RIB[3], -2 + E);
    for (a = ANG12) rotate(a) translate([RIB[0], -RIB[2] / 2, -2 - RIB[3]]) cube([RIB[1] - RIB[0], RIB[2], RIB[3] + E]);
}
// the rim: the bezel and the wall the strip sticks to, in one (printed bezel down)
module ring_rim() rotate_extrude($fn = 720)
    polygon([[R_BEZ, Z_TOP], [R_OUT - 1.5, Z_TOP], [R_OUT, Z_TOP - 1.5], [R_OUT, 0], [R_STRIP, 0], [R_STRIP, Z_FACE], [R_BEZ, Z_FACE]]);
// the hub: a black cup that carries the electronics, glued to the back plate. Wrap its wall in paper.
module ring_hub() difference() {
    union() {
        translate([0, 0, -16]) hull() { cylinder(r = R_HUB - 1, h = 2); translate([0, 0, 1]) cylinder(r = R_HUB, h = 1); }
        ring(82, R_HUB, -16, Z_FACE - F_T[0]);                 // wall: the face's edge rests on it
        ring(82, F_R[0], -16, Z_FACE);                         // its inner lip, up to the cover
        ring(R_HUB - E, 96, -4, -2);                           // flange under the back plate
        for (a = BOSS[2]) translate(concat(polar(BOSS[0], a), [-14 - E])) cylinder(d = BOSS[1], h = 14 + 17.5 + E);
    }
    for (a = BOSS[2]) translate(concat(polar(BOSS[0], a), [5])) cylinder(d = 2.5, h = 20);
    translate([C_SOCK[0], C_SOCK[1], -20]) cylinder(d = 22.2, h = 10);   // socket hole
    translate([C_SW[0], C_SW[1], -20]) ccube([12, 8, 10], 0);            // button window
    rotate(GAP_A) translate([78, -5, 0.5]) cube([10, 10, 6]);            // the strip's wires in
}
// the hub cover, with the V. Its 4 screws sit in counterbores, flush.
module ring_cover() difference() {
    union() {
        translate([0, 0, Z_FACE]) hull() { cylinder(r = R_HUB, h = 1.5); cylinder(r = R_HUB - 1, h = Z_TOP - Z_FACE); }
        for (a = BOSS[2]) translate(concat(polar(BOSS[0], a), [17.5])) cylinder(d = BOSS[1], h = 2 + E);
    }
    for (a = BOSS[2]) translate(concat(polar(BOSS[0], a), [0])) {
        translate([0, 0, 10]) cylinder(d = 3.4, h = 20);
        translate([0, 0, Z_TOP - 2.2]) cylinder(d = 6.5, h = 5);
    }
}
module ring_v() translate([0, 0, Z_TOP - E]) linear_extrude(1) scale(1.25) v_glyph();
// clips over the rim: the bail at 12 o'clock, the hinge at 6
ENV = [[150, Z_TOP], [R_OUT - 1.5, Z_TOP], [R_OUT, Z_TOP - 1.5], [R_OUT, -0.5], [R_OUT - 1.5, -2], [150, -2]];
module clip(a, span) rotate(a - span / 2) rotate_extrude(angle = span, $fn = 720) difference() {
    intersection() { offset(delta = 3) polygon(ENV); translate([157, -40]) square([30, 80]); }
    offset(delta = 0.1) polygon(ENV);
}
module ring_bail() {
    clip(90, 12);
    difference() {
        hull() { box(-14, 14, 168, 171, EYE[2] - 5, EYE[2] + 5); translate([0, EYE[0], EYE[2] - 5]) cylinder(r = 14, h = 10); }
        translate([0, EYE[0], EYE[2] - 6]) cylinder(r = EYE[1], h = 12);
    }
}
// two C-hooks round the base's pin, open to the hub side: slide the ring toward you to unhook it
module ring_hinge() {
    clip(270, 40);
    for (s = [-1, 1]) translate([s * H_HOOK, 0, 0]) difference() {
        hull() {
            translate([-5, -163, -5]) cube([10, 12, 1]);
            translate([-5, H_PIN[0], H_PIN[1]]) rotate([0, 90, 0]) cylinder(r = 7.5, h = 10);
        }
        translate([-6, H_PIN[0], H_PIN[1]]) rotate([0, 90, 0]) cylinder(r = H_PIN[2] + 0.25, h = 12);
        translate([-6, H_PIN[0], H_PIN[1] - H_PIN[2] - 0.2]) cube([12, 14, 2 * H_PIN[2] + 0.4]);
    }
}
// the strip: one flat turn on the rim wall, standing on the paper, LEDs facing in
module ring_strip() let(n = 360, rs = R_STRIP - 0.25, a0 = GAP_A - 10 / rs * 180 / PI)
    for (i = [0 : n - 1]) let(s0 = i / n * STRIP_L, s1 = (i + 1) / n * STRIP_L)
        hull() for (s = [s0, s1]) rotate(a0 - s / rs * 180 / PI)
            translate([R_STRIP - 0.5, -0.01, 0.05]) cube([0.45, 0.02, STRIP_W]);
// electronics, in the hub: the bank on the hub's floor, the rest beside it
module ring_bank()   box(-26, 58, -BANK[1] / 2, BANK[1] / 2, -14, -14 + BANK[2]);
module ring_plug()   let(z = -14 + BANK[2] / 2) {
    box(-26 - PLUG_A[0], -26, -18, 2, z - PLUG_A[2] / 2, z + PLUG_A[2] / 2);
    box(-26 - PLUG_C[0], -26, 6, 18, z - PLUG_C[2] / 2, z + PLUG_C[2] / 2);
}
module ring_board()  let(z = -11) { box(20, 20 + BOARD[0], 28, 28 + BOARD[1], z, z + BOARD[2]); box(24, 48, 30, 46, z, z + BOARD_H); }
module ring_imu()    { box(-50, -24, 28, 45.8, -14, -14 + IMU[2]); box(-49, -25, 30, 43.8, -14, -14 + IMU_H); }
module ring_switch() translate([C_SW[0], C_SW[1], -14]) ccube(SWBOX, 0);
module ring_joint()  box(-8, 38, -56, -47, -14, -14 + JOINT[1]);
module ring_socket() translate([C_SOCK[0], C_SOCK[1], 0]) {
    translate([0, 0, -18.5]) cylinder(d = 27, h = 2.5);
    translate([0, 0, -14]) cylinder(d = 29.5, h = 3, $fn = 6);
    translate([0, 0, -11]) cylinder(d = 20, h = 13);
}

// ===================================================================== SPRING BASE (ground coordinates)
B_T     = 5;
ZF      = 31;                // the ring's z = 0 when it is slapped flat: its back ribs (z -6) on the bumpers
B_TILT  = 20;
PIN_G   = [H_PIN[0], ZF + H_PIN[1]];     // the pin: y, z
B_BUMP  = [[98, 0], [-98, 0]];           // under the back ribs at 3 and 9 o'clock, clear of the hub
B_STAKE = [[65, 0], [-65, 0], [0, 20]];
// The plunger: a printed cup on a bought steel spring, in a printed cylinder on the base. Its
// domed top pushes on the back's rib at 6 o'clock. A flange at the cup's foot stops under a lip
// glued on top of the cylinder, so the spring can't push it out.
PL      = [-105, 30, 21, 22.5];   // y, dome radius, cup diameter, cup height
PL_BORE = [26, 31, 2, 22];   // cylinder: bore, outside diameter, floor z, top z (the 2 mm lip sits on top)
SPRING  = [16, 1.4, 10];     // steel compression spring: outside diameter, wire, coils (shown; buy by force)
// the dome's top at tilt t: the dome touches the back rib's underside (ring z -6), which turns about the pin
function pl_top(t) = let(m = tan(t), y0 = PIN_G[0] - 6 * sin(t), z0 = PIN_G[1] + 6 * cos(t))
    (z0 - m * y0) + m * PL[0] - PL[1] / cos(t) + PL[1];
function pl_inner(t) = pl_top(t) - (PL[1] - sqrt(PL[1] * PL[1] - PL[2] * PL[2] / 4)) - 2;   // under the dome
module on_base(t = B_TILT) translate([0, PIN_G[0], PIN_G[1]]) rotate([t, 0, 0])
    translate([0, -PIN_G[0], ZF - PIN_G[1]]) children();
module pad_plate() difference() {
    union() {
        box(-20, 20, -160, 30, 0, B_T);                          // spine
        box(-66, 66, PIN_G[0] - 10, PIN_G[0] + 10, 0, B_T);      // hinge bar
        box(-107, 107, -10, 10, 0, B_T);                         // cross bar
        for (s = [-1, 1]) for (x = [36, 54]) translate([s * x - 3, PIN_G[0], 0]) hull() {
            translate([0, -8, 0]) cube([6, 16, B_T]);
            translate([0, 0, PIN_G[1]]) rotate([0, 90, 0]) cylinder(r = 6.5, h = 6);
        }
        translate([0, PL[0], 0]) cylinder(d = PL_BORE[1], h = PL_BORE[3] + 2);   // the cylinder and its lip
    }
    translate([-80, PIN_G[0], PIN_G[1]]) rotate([0, 90, 0]) cylinder(r = H_PIN[2] + 0.2, h = 160);
    translate([0, PL[0], PL_BORE[2]]) cylinder(d = PL_BORE[0], h = PL_BORE[3] - PL_BORE[2] + E);
    translate([0, PL[0], PL_BORE[3] - 1]) cylinder(d = PL[2] + 0.5, h = 10);
    for (p = B_STAKE) translate([p[0], p[1], -1]) ccube([6.4, 6.4, 10], 0);
}
module pad_pin() translate([-62, PIN_G[0], PIN_G[1]]) rotate([0, 90, 0]) cylinder(r = H_PIN[2], h = 124);
module pad_bumpers() for (p = B_BUMP) translate([p[0], p[1], B_T]) cylinder(d = 18, h = ZF - 6 - B_T);
module pad_plunger(t = B_TILT) let(top = pl_top(t), r = PL[2] / 2) translate([0, PL[0], 0]) difference() {
    union() {
        intersection() {
            translate([0, 0, top - PL[1]]) sphere(r = PL[1], $fn = 96);
            translate([0, 0, top - PL[3]]) cylinder(r = r, h = PL[3]);
        }
        translate([0, 0, top - PL[3]]) cylinder(r = r, h = PL[3] - 4);
        translate([0, 0, top - PL[3]]) cylinder(d = PL_BORE[0] - 1, h = 2);   // the flange, under the lip
    }
    translate([0, 0, top - PL[3] - 1]) cylinder(d = SPRING[0] + 1, h = pl_inner(t) - top + PL[3] + 1);
}
// the steel spring, from the cylinder's floor to the inside of the cup
module pad_spring(t = B_TILT) let(h = pl_inner(t) - PL_BORE[2]) translate([0, PL[0], PL_BORE[2]])
    linear_extrude(height = h, twist = -360 * SPRING[2], slices = 24 * SPRING[2], convexity = 10)
        translate([(SPRING[0] - SPRING[1]) / 2, 0]) circle(d = SPRING[1], $fn = 12);
// printed T-stakes, 150 mm (or landscape staples, if you bought the grass kit)
module pad_stakes() for (p = B_STAKE) translate([p[0], p[1], 0]) {
    ccube([28, 6, 3], B_T);
    hull() { ccube([6, 6, 1], B_T - 1); translate([0, 0, -140]) ccube([2, 2, 1], 0); }
}

// ===================================================================== RIG (bar coordinates, as the v2 stick)
BAR_R = 20.32;
module rig_loop() yz_band() hull() { circle(r = BAR_R + 0.1); translate([0, -74.6]) circle(r = 2.6); }

// ===================================================================== dispatch
if (part == "ring_face")    ring_face();
if (part == "ring_back")    ring_back();
if (part == "ring_rim")     ring_rim();
if (part == "ring_hub")     ring_hub();
if (part == "ring_cover")   ring_cover();
if (part == "ring_v")       ring_v();
if (part == "ring_bail")    ring_bail();
if (part == "ring_hinge")   ring_hinge();
if (part == "ring_strip")   ring_strip();
if (part == "ring_bank")    ring_bank();
if (part == "ring_plug")    ring_plug();
if (part == "ring_board")   ring_board();
if (part == "ring_imu")     ring_imu();
if (part == "ring_switch")  ring_switch();
if (part == "ring_joint")   ring_joint();
if (part == "ring_socket")  ring_socket();
if (part == "pad_plate")   pad_plate();
if (part == "pad_pin")     pad_pin();
if (part == "pad_bumpers") pad_bumpers();
if (part == "pad_spring")  pad_spring();
if (part == "pad_plunger") pad_plunger();
if (part == "pad_plunger_flat") pad_plunger(0);
if (part == "pad_spring_flat") pad_spring(0);
if (part == "info") echo(rest = pl_top(B_TILT), flat = pl_top(0), spring_rest = pl_inner(B_TILT) - PL_BORE[2], spring_flat = pl_inner(0) - PL_BORE[2]);
if (part == "pad_stakes")  pad_stakes();
if (part == "rig_loop")     rig_loop();
if (part == "rig_carabiner") rig_carabiner();
if (part == "assembly") {
    pad_plate(); pad_pin(); pad_bumpers(); pad_spring(); pad_plunger();
    on_base() { ring_face(); ring_back(); ring_rim(); ring_hub(); ring_cover(); ring_bail(); ring_hinge(); }
}
