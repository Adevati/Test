// =====================================================================
//  LIGHT STICK v3  -  plug-together Tron light stick, 21.75 cm tall
//  Parametric OpenSCAD model. Units: millimetres. OpenSCAD 2021.01+
//
//  Built like a torch:
//  - The power bank stands inside a printed core.
//  - One uncut 1 m LED strip winds round the core in a spiral channel. It
//    snaps in with its adhesive backing left on.
//  - A clear tube covers the strip, and a crown twists on top.
//  - To charge, twist the crown off and plug a charger into the bank.
//  - The wide base underneath holds the Sparkle Motion board, the motion
//    sensor and the on/off switch.
//  No soldering: everything plugs in, screws down or is held by a zip tie.
//
//  Every part is modelled where it sits in the standing stick: the stick's
//  axis is Z and the floor is Z = 0. On a rig it hangs upside down from a
//  cord, like the v2 stick (rig kit from ../stick/stick.scad). Set
//  print_orient = true to export a part in its print orientation.
//
//  Printed parts (one stick):
//    body      black PETG    base shell, shoulder and core column in one piece, printed upright
//    dish      black PETG    bottom: cord bar, magnets, board rests, sensor and switch shelves
//    diffuser  clear PETG    the glowing tube
//    crown     clear PETG    twist-lock cap
//    keeper    black PETG    holds the power bank down when the stick falls or hangs
//    foot      TPU 95A       foot ring (the same as v2)
//    pad       black PETG    grass pad (the v2 part: ../stick/stl/print/pad.stl)
//
//  Bought parts:
//  - Adafruit Sparkle Motion, Adafruit MPU-6050 (STEMMA QT) and a STEMMA QT cable
//  - Anker 321 power bank (PowerCore 5K)
//  - USB-A extension with an on/off switch, and a short USB-A to USB-C cable
//  - BTF-Lighting WS2812B strip, 1 m, 144 LEDs/m, and a JST SM 3-pin pigtail
//  - 3 x M3 x 10 pan-head screws, 3 x 10 x 3 mm magnets, 2 small zip ties
// =====================================================================

use <../stick/stick.scad>   // pad(), pad_washer(), staples(), rig kit
use <../cad/pod.scad>       // v_glyph()

/* [View] */
part = "assembly";
print_orient = false;

/* [Resolution] */
$fa = 2;
$fs = 0.5;
E = 0.01;

// ---------------------------------------------------------------- helpers
module ring(r1, r2, z0, z1) translate([0, 0, z0]) difference() {
    cylinder(r = r2, h = z1 - z0);
    translate([0, 0, -1]) cylinder(r = r1, h = z1 - z0 + 2);
}
module ccube(s, z0) translate([-s[0]/2, -s[1]/2, z0]) cube(s);
module box(x0, x1, y0, y1, z0, z1) translate([x0, y0, z0]) cube([x1 - x0, y1 - y0, z1 - z0]);
module at_xy(p, z = 0) translate([p[0], p[1], z]) children();
function polar(r, a) = [r * cos(a), r * sin(a)];
// hex with flats facing +-x (as the v2 stick), inradius ri, corner radius rc
module hex2d(ri, rc = 5) rotate(30) offset(r = rc) offset(delta = -rc) circle(r = ri / cos(30), $fn = 6);
module hexp(ri, z0, z1, rc = 5) translate([0, 0, z0]) linear_extrude(z1 - z0) hex2d(ri, rc);

// ---------------------------------------------------------------- bought parts
BANK    = [45.8, 22, 97];        // Anker 321 (PowerCore 5K): ports on a 46 x 22 end, which faces UP
PLUG    = [20, 11.5, 30];        // USB-A plug and its moulding, standing in the bank's USB-A port
BOARD   = [33, 45, 1.6];         // Sparkle Motion, long side along y, USB-C at the +y end
BOARD_H = 10.3;                  // tallest part, from the bottom of the board
BOARD_C = [2, -6.5];             // board centre
USB_LEN = 24;                    // USB-C plug and moulding past the board's +y edge
IMU     = [17.8, 26, 1.6];       // Adafruit MPU-6050 (3886), long side along y
IMU_H   = 4.6;
IMU_C   = [-28.5, 0];
IMU_Z   = 17;                    // sensor sits in a 1 mm pocket: board bottom at 17
SWBOX   = [12, 36, 14];          // switch box on the USB extension, typical (the shelf takes 16 x 38 x 15)
SW_C    = [35.3, -1];
SHELF_Z = 20;                    // switch shelf top
JOINT   = [45, 9, 9];            // USB-A socket of the extension with the A-to-C cable plugged in
JOINT_C = [0.5, 28, 22];         // it lies in a cradle, held by a zip tie
MAG     = [10, 3];               // 10 x 3 mm disc magnets, as v2 and the pods

// ---------------------------------------------------------------- key sizes
HX      = 44;                    // base: hex inradius, 88 mm across flats
WALL    = 2.5;
HXI     = HX - WALL;             // 41.5 inside
Z_JOINT = 18;                    // dish rim = bottom of the body
Z_SEAT  = 58;                    // shoulder top: diffuser seat, bank ledge, foot of the core
CORE_R  = [26.4, 29.6];          // core column: 52.8 inside (the bank is 50.8 across its corners)
LEDGE   = [23, 55];              // the bank's corners rest on a 3 mm ledge: inner radius, underside
DIFF_R  = [40, 42];              // diffuser tube: 80 / 84 mm. Its inside is 9.8 mm in front of the LEDs, the gap
                                 // that blurs 144 LEDs into one glow. Closer, and each LED shows as a dot.
Z_TOP   = 212.5;                 // top of the core and the diffuser
CAP_T   = 5;                     // crown cap thickness
CROWN_TOP = Z_TOP + CAP_T;       // 217.5
Z_BANK  = [Z_SEAT, Z_SEAT + BANK[2]];   // 58 .. 155
RIB     = [23.3, 5];             // anti-turn ribs at +-x: inner face, half width
Z_RIB   = Z_BANK[1] + 0.5;       // rib tops: the keeper's legs land here
Z_KEEP  = [Z_RIB, 204.5];        // keeper: legs, then a ring under the crown
BAY_CONE = 92;                   // bay ceiling: r + z = 92 (45 degrees, prints without support)
TOP_CH   = 105;                  // the top edge of the base is chamfered at its corners: r + z <= 105
PL_Z    = [2, 5];                // dish floor: same heights as the v2 plate (same foot, pad and cord)
REST_Z  = 28;                    // the board's corners rest here
POCKET_R = 10;                   // cord pocket (v2)
MAG_A   = [90, 210, 330];
MAG_R   = 18;
MAG_Z   = [PL_Z[0] + 0.4, PL_Z[0] + 0.4 + MAG[1]];
BOSS_A  = [30, 150, 270];        // dish screws, in three of the hex corners
BOSS_R  = 44;
HEAD_Z  = 14;                    // screw heads seat here, inside the dish
WIN     = [-17, 15, 21.5, 33];   // switch window in the +x flat: y0, y1, z0, z1

// ---------------------------------------------------------------- spiral
STRIP   = [12, 0.5, 1.6];        // IP30 strip: width, board + tape + backing, LED height (12 mm wide at 144/m)
HEL_R   = CORE_R[1] - 1.5;       // channel floor = the back of the strip, 1.7 mm of wall behind it
HEL_L   = 1020;                  // groove length: the 1000 mm strip and 20 mm to spare
HEL_Z   = [69, 190];             // strip centre line, start and end
HEL_A0  = 240;                   // start angle: the input end, beside the bank's -y face
HEL_N   = sqrt(HEL_L * HEL_L - pow(HEL_Z[1] - HEL_Z[0], 2)) / (2 * PI * (HEL_R + 0.25));
function hel(u) = [HEL_A0 + 360 * HEL_N * u, HEL_Z[0] + (HEL_Z[1] - HEL_Z[0]) * u];
U_END   = 1000 / HEL_L;          // where the strip ends
SLOT    = [13, 15];              // wire slots through the core: along the spiral, along z

// A convex profile swept along the spiral from u0 to u1. prof: [[r, dz], ...]
// counter-clockwise in the (r, z) plane; dz is measured from the spiral's centre line.
module helix_sweep(prof, u0 = 0, u1 = 1, seg = 72) {
    m = len(prof);
    n = max(2, ceil(HEL_N * (u1 - u0) * seg));
    pts = [for (i = [0 : n]) let(u = u0 + (u1 - u0) * i / n, a = hel(u)[0], z = hel(u)[1])
           each [for (p = prof) [p[0] * cos(a), p[0] * sin(a), z + p[1]]]];
    e = m * n;
    faces = concat(
        [for (i = [0 : n - 1], k = [0 : m - 1], t = [0 : 1]) let(a = m * i, b = m * (i + 1))   // triangles: CGAL needs flat faces
            t == 0 ? [a + k, a + (k + 1) % m, b + (k + 1) % m] : [a + k, b + (k + 1) % m, b + k]],
        [for (j = [1 : m - 2]) [0, j + 1, j]],
        [for (j = [1 : m - 2]) [e, e + j, e + j + 1]]);
    polyhedron(pts, faces, convexity = 10);
}
// The strip's channel: the strip clicks in and is held by its edges, with its
// adhesive backing left on.
//   lower edge: sits in an undercut under a square lip
//   upper edge: sits under a 45 degree ledge, so the channel prints without support
// The opening is 11 mm and the strip 12 mm: press the strip in with a thumb and
// its edges flex past the lips. Each lip covers 0.4-0.7 mm of the strip's edge.
CH = let(r0 = HEL_R, r1 = HEL_R + 1.1, rs = CORE_R[1] + 0.3) [
    [[r0, -5.5], [r1, -5.5], [r1, 5.5], [r0, 6.6]],                                        // channel
    [[r1 - 0.3, -5.3], [rs, -5.5 - (rs - r1)], [rs, 5.5 + (rs - r1)], [r1 - 0.3, 5.3]],    // lead-in at the surface
    [[r0, -6.2], [r0 + 0.7, -6.2], [r0 + 0.7, -5.2], [r0, -5.2]]];                         // undercut for the lower edge
module groove() for (p = CH) helix_sweep(p, -0.006, 1.006);
// a slot through the core wall at spiral position u, len mm long along the spiral
module wire_slot(u, len = SLOT[0]) let(a = hel(u)[0], z = hel(u)[1])
    rotate(a) translate([CORE_R[0] - 1, -len / 2, z - SLOT[1] / 2]) cube([CORE_R[1] - CORE_R[0] + 2, len, SLOT[1]]);

// ===================================================================== BODY
// Base shell, shoulder and core column in one piece, printed upright.
module body_outside() union() {
    intersection() {
        hexp(HX, Z_JOINT, Z_SEAT);
        cylinder(r1 = TOP_CH, r2 = TOP_CH - Z_SEAT, h = Z_SEAT, $fn = 96);
    }
    translate([0, 0, Z_SEAT - E]) cylinder(r = CORE_R[1], h = Z_TOP - Z_SEAT + E);
}
// the bay underneath and the bank's well above
module body_inside() union() {
    intersection() {
        hexp(HXI, Z_JOINT - 1, LEDGE[1], 2.5);
        translate([0, 0, Z_JOINT - 1]) cylinder(r1 = BAY_CONE - Z_JOINT + 1, r2 = BAY_CONE - LEDGE[1], h = LEDGE[1] - Z_JOINT + 1, $fn = 96);
    }
    translate([0, 0, LEDGE[1] - 1]) cylinder(r = LEDGE[0], h = Z_SEAT - LEDGE[1] + 2);
    translate([0, 0, Z_SEAT]) cylinder(r = CORE_R[0], h = Z_TOP - Z_SEAT + 1);
}
// Bayonet: three L slots in the top of the core. The crown's pins drop in at
// BAY_A + BAY_TURN and turn clockwise (seen from above) to BAY_A, where a
// small neck in the slot clicks over them.
BAY_A    = [90, 210, 330];
BAY_TURN = 25;
BAY_PIN  = [3.5, 207.5];         // pin diameter, pin height
BAY_W    = BAY_PIN[0] + 0.4;     // slot width
module bayonet_slots() for (a = BAY_A) {
    r0 = CORE_R[0] - 1;
    t = CORE_R[1] - CORE_R[0] + 2;
    z0 = BAY_PIN[1] - BAY_W / 2;
    z1 = BAY_PIN[1] + BAY_W / 2;
    rotate(a + BAY_TURN) translate([r0, -BAY_W / 2, z0]) cube([t, BAY_W, 20]);       // way in, from the top edge
    difference() {
        rotate(a - 4.5) translate([0, 0, z0]) rotate_extrude(angle = BAY_TURN + 4.5, $fn = 360)
            translate([r0, 0]) square([t, BAY_W]);
        // the neck: 0.35 mm bumps on both edges of the slot, just before the locked position
        rotate(a + 5.5) {
            translate([r0 - 1, -0.6, z0 - 1]) cube([t + 2, 1.2, 1.35]);
            translate([r0 - 1, -0.6, z1 - 0.35]) cube([t + 2, 1.2, 1.35]);
        }
    }
}
module body() difference() {
    union() {
        difference() { body_outside(); body_inside(); }
        // anti-turn ribs: the bank's short ends sit between them
        for (s = [-1, 1]) box(s > 0 ? RIB[0] : -CORE_R[0] - 0.5, s > 0 ? CORE_R[0] + 0.5 : -RIB[0], -RIB[1], RIB[1], Z_SEAT - 1, Z_RIB);
        // screw bosses, in three corners of the base
        for (a = BOSS_A) at_xy(polar(BOSS_R, a), Z_JOINT) cylinder(d = 7.5, h = 12);
    }
    groove();
    wire_slot(0);                // strip input: its wires go in here and down to the board
    wire_slot(U_END, 34);        // strip output end: its connector tucks in here
    bayonet_slots();
    ring(DIFF_R[0] - 0.2, DIFF_R[1] + 0.2, Z_SEAT - 3, Z_SEAT + 1);   // diffuser seat
    box(HX - WALL - 1, HX + 1, WIN[0], WIN[1], WIN[2], WIN[3]);       // switch window, +x flat
    for (a = BOSS_A) at_xy(polar(BOSS_R, a), Z_JOINT - 1) cylinder(d = 2.7, h = 12.5);   // M3 pilots
}

// ===================================================================== DISH
// The bottom. Printed floor down, 100 % infill: the stick hangs from its cord bar.
FOOT = [[25, 0], [28.5, 0], [28.5, 2], [28.9, 3], [24.6, 3], [25, 2]];   // dovetail foot ring, as v2
FOOT_GROOVE = [[25, PL_Z[0] - 1], [28.5, PL_Z[0] - 1], [28.5, 2], [28.9, 3], [24.6, 3], [25, 2]];
module foot() rotate_extrude($fa = 1) polygon(FOOT);   // (defined here: ../cad/pod.scad has a foot() too)
module dish_outside() union() {
    hull() {
        translate([0, 0, PL_Z[0]]) cylinder(r = 31, h = E);
        hexp(HX, 15, 15 + E);
    }
    hexp(HX, 15, Z_JOINT);
}
module dish_inside() hull() {
    translate([0, 0, PL_Z[1]]) cylinder(r = 28, h = E);
    hexp(HXI, Z_JOINT, Z_JOINT + 4, 2.5);
}
// locating lip inside the body, notched round the bosses and the switch
module dish_lip() difference() {
    hexp(HXI - 0.25, Z_JOINT - E, Z_JOINT + 3, 2.25);
    hexp(HXI - 1.75, Z_JOINT - 1, Z_JOINT + 4, 1);
    for (a = BOSS_A) at_xy(polar(BOSS_R, a), Z_JOINT - 1) cylinder(d = 10, h = 6);
    box(SW_C[0] - 10, HX, SW_C[1] - SWBOX[1] / 2 - 1, SW_C[1] + SWBOX[1] / 2 + 1, SHELF_Z - E, Z_JOINT + 5);
}
// One corner rest for the board. The corner sits on a post, an L wall
// locates it, and a lip with a sloped top snaps over the corner.
// (u, v) = distance outwards from the board's corner along x and y.
LIP = [0.8, 1.2];                // how far the lip reaches over the board, lip thickness
module board_corner(sx, sy) {
    c = [BOARD_C[0] + sx * BOARD[0] / 2, BOARD_C[1] + sy * BOARD[1] / 2];
    l0 = REST_Z + BOARD[2] + 0.2;
    module uv(u0, u1, v0, v1, z0, z1) translate([c[0], c[1], 0]) mirror([sx < 0 ? 1 : 0, 0, 0]) mirror([0, sy < 0 ? 1 : 0, 0])
        box(u0, u1, v0, v1, z0, z1);
    uv(-3.5, 2.5, -3.5, 2.5, PL_Z[1] - E, REST_Z);                 // post
    uv(0.3, 2.5, -3.5, 2.5, REST_Z - E, l0 + LIP[1]);              // L wall
    uv(-3.5, 2.5, 0.3, 2.5, REST_Z - E, l0 + LIP[1]);
    hull() { uv(-LIP[0], 0.3 + E, -3.5, 0.3 + E, l0, l0 + 0.2); uv(0.3 - E, 0.3 + E, -3.5, 0.3 + E, l0 + LIP[1] - E, l0 + LIP[1]); }
    hull() { uv(-3.5, 0.3 + E, -LIP[0], 0.3 + E, l0, l0 + 0.2); uv(-3.5, 0.3 + E, 0.3 - E, 0.3 + E, l0 + LIP[1] - E, l0 + LIP[1]); }
}
module dish() difference() {
    union() {
        difference() { dish_outside(); dish_inside(); }
        dish_lip();
        translate([0, 0, PL_Z[0]]) cylinder(r = 31, h = PL_Z[1] - PL_Z[0]);          // floor
        intersection() {                                                             // screw columns
            dish_outside();
            for (a = BOSS_A) at_xy(polar(BOSS_R, a)) cylinder(d = 10, h = Z_JOINT);
        }
        ring(POCKET_R, POCKET_R + 2, PL_Z[1] - E, 16 + E);                           // cord pocket (v2)
        translate([0, 0, 16]) cylinder(r = POCKET_R + 2, h = 2);
        translate([-10.5, -4, PL_Z[0]]) cube([21, 8, 7]);                            // cord bar
        for (a = MAG_A) at_xy(polar(MAG_R, a), PL_Z[1] - E) cylinder(d = MAG[0] + 3, h = MAG_Z[1] - PL_Z[1] + 0.6);
        intersection() {     // everything inside the dish stays inside its sloped wall
        union() { dish_outside(); hexp(HXI - 0.3, Z_JOINT - E, 40, 2.2); }
        union() {
        for (sx = [-1, 1], sy = [-1, 1]) board_corner(sx, sy);
        // sensor shelf (-x); a zip tie goes under its deck and over the sensor
        difference() {
            box(IMU_C[0] - IMU[0] / 2 - 1.6, IMU_C[0] + IMU[0] / 2 + 1.6, IMU_C[1] - IMU[1] / 2 - 1.6, IMU_C[1] + IMU[1] / 2 + 1.6,
                PL_Z[1] - E, IMU_Z + 1);
            box(IMU_C[0] - 20, IMU_C[0] + 20, IMU_C[1] - 9, IMU_C[1] - 5, PL_Z[1] - 1, IMU_Z - 2.5);
        }
        // cradle for the USB joint (+y); a zip tie goes through it and round the joint
        difference() {
            box(JOINT_C[0] - 7, JOINT_C[0] + 7, JOINT_C[1] - JOINT[1] / 2 - 1.5, JOINT_C[1] + JOINT[1] / 2 + 1.5, PL_Z[1] - E,
                JOINT_C[2] - JOINT[2] / 2);
            box(JOINT_C[0] - 2, JOINT_C[0] + 2, 0, 60, JOINT_C[2] - JOINT[2] / 2 - 5.5, JOINT_C[2] - JOINT[2] / 2 - 2.5);
        }
        // switch shelf (+x), behind the window; a zip tie runs under it along y and over the box
        difference() {
            box(SW_C[0] - SWBOX[0] / 2 - 4, HXI - 0.3, SW_C[1] - SWBOX[1] / 2, SW_C[1] + SWBOX[1] / 2, PL_Z[1] - E, SHELF_Z);
            box(SW_C[0] - 2, SW_C[0] + 2, -40, 40, SHELF_Z - 6, SHELF_Z - 2.5);
        }
        }}
    }
    // magnets: pressed in from above before anything else, 0.4 mm skin underneath
    for (a = MAG_A) at_xy(polar(MAG_R, a), MAG_Z[0]) cylinder(d = MAG[0] + 0.3, h = 10);
    // cord pocket, open underneath, the bar spans it
    difference() {
        translate([0, 0, PL_Z[0] - 1]) cylinder(r = POCKET_R, h = 16 - PL_Z[0] + 1);
        translate([-10.5, -4, PL_Z[0] - 2]) cube([21, 8, 9]);
    }
    at_xy(IMU_C) ccube([IMU[0] + 0.4, IMU[1] + 0.4, 5], IMU_Z);                      // sensor pocket, 1 mm deep
    rotate_extrude($fa = 1) polygon(FOOT_GROOVE);                                    // foot ring dovetail (v2)
    // screws: M3 x 10 pan head, from below
    for (a = BOSS_A) at_xy(polar(BOSS_R, a)) {
        translate([0, 0, -1]) cylinder(d = 3.4, h = Z_JOINT + 5);
        translate([0, 0, -1]) cylinder(d = 6.6, h = HEAD_Z + 1);
    }
}

// ===================================================================== DIFFUSER
// Clear PETG, printed upright: 5 walls, so it is solid.
module diffuser() ring(DIFF_R[0], DIFF_R[1], Z_SEAT - 2.8, Z_TOP);

// ===================================================================== KEEPER
// Two legs land on the rib tops and overhang the bank's ends by 2 mm; a ring
// joins them under the crown. Printed ring down.
module keeper() difference() {
    union() {
        for (s = [-1, 1]) box(s > 0 ? 20.6 : -25.8, s > 0 ? 25.8 : -20.6, -RIB[1] + 0.4, RIB[1] - 0.4, Z_KEEP[0], Z_KEEP[1] - 2);
        ring(23.6, 26.1, Z_KEEP[1] - 5.5, Z_KEEP[1]);
    }
    // finger notches to lift it out
    for (a = [90, 270]) rotate(a) translate([24.85, 0, Z_KEEP[1]]) rotate([0, 90, 0]) cylinder(r = 3, h = 4, center = true, $fn = 32);
}

// ===================================================================== CROWN
// Clear PETG, printed cap down. Three pins lock in the core's L slots: push
// down, turn clockwise (seen from above) until it clicks.
module crown() difference() {
    union() {
        translate([0, 0, Z_TOP]) cylinder(r = DIFF_R[1] + 2, h = CAP_T - 1);
        translate([0, 0, Z_TOP + CAP_T - 1 - E]) cylinder(r1 = DIFF_R[1] + 2, r2 = DIFF_R[1] + 1, h = 1 + E);
        ring(DIFF_R[1] + 0.3, DIFF_R[1] + 2, Z_TOP - 7, Z_TOP + E);                 // skirt over the diffuser
        ring(23.6, CORE_R[0] - 0.2, Z_KEEP[1] + 0.3, Z_TOP + E);                   // inner ring
        for (a = BAY_A) rotate(a) translate([24.5, 0, BAY_PIN[1]]) rotate([0, 90, 0])
            cylinder(d = BAY_PIN[0], h = CORE_R[1] - 0.3 - 24.5, $fn = 24);
    }
    v_mark(1);
    for (a = [0 : 15 : 359]) rotate(a) translate([DIFF_R[1] + 2.4, 0, Z_TOP - 8]) cylinder(r = 1.2, h = CAP_T + 9, $fn = 16);   // grip
}

module v_mark(extra = 0) translate([0, 0, CROWN_TOP - 0.8]) linear_extrude(0.8 + extra) scale(0.9) v_glyph();   // V engraved 0.8 mm

// ===================================================================== BOUGHT PARTS (ghosts)
module bank() ccube(BANK, Z_BANK[0]);
module plug() translate([-8, 0, 0]) ccube(PLUG, Z_BANK[1]);
module board() at_xy(BOARD_C) {
    ccube(BOARD, REST_Z);
    ccube([BOARD[0] - 8, BOARD[1] - 8, BOARD_H - BOARD[2]], REST_Z + BOARD[2]);   // parts on top, clear of the corners
}
module usb_plug() translate([BOARD_C[0], BOARD_C[1] + BOARD[1] / 2, 0]) box(-6, 6, 0.5, USB_LEN, REST_Z - 1, REST_Z + 5.5);
module usb_joint() at_xy(JOINT_C) ccube(JOINT, JOINT_C[2] - JOINT[2] / 2);
module imu() at_xy(IMU_C) { ccube(IMU, IMU_Z); ccube([IMU[0] - 4, IMU[1] - 2, IMU_H - IMU[2]], IMU_Z + IMU[2]); }
module switchbox() at_xy(SW_C) ccube(SWBOX, SHELF_Z);
module strip() helix_sweep([[HEL_R + 0.05, -STRIP[0] / 2], [HEL_R + STRIP[1], -STRIP[0] / 2],
                             [HEL_R + STRIP[1], STRIP[0] / 2], [HEL_R + 0.05, STRIP[0] / 2]], 0, U_END);
// the 144 LEDs, 5 x 5 mm, on the strip's face (for the viewer)
module leds() for (i = [0 : 143]) let(u = (3.47 + 6.944 * i) / HEL_L, a = hel(u)[0], z = hel(u)[1])
    rotate(a) translate([HEL_R + STRIP[1], 0, z]) rotate([0, 90, 0]) ccube([5, 5, STRIP[2]], 0);
module magnets() for (a = MAG_A) at_xy(polar(MAG_R, a), MAG_Z[0]) cylinder(d = MAG[0], h = MAG[1]);
module screws() for (a = BOSS_A) at_xy(polar(BOSS_R, a)) {
    translate([0, 0, HEAD_Z - 2.4]) cylinder(d = 5.6, h = 2.4);
    translate([0, 0, HEAD_Z - E]) cylinder(d = 2.9, h = 10);
}

// ===================================================================== print poses
module flip(ztop) translate([0, 0, ztop]) rotate([180, 0, 0]) children();
module drop(z0) translate([0, 0, -z0]) children();

module printable(p) {
    if (p == "body")     { if (print_orient) drop(Z_JOINT) body(); else body(); }
    if (p == "dish")     { if (print_orient) drop(PL_Z[0]) dish(); else dish(); }
    if (p == "diffuser") { if (print_orient) drop(Z_SEAT - 2.8) diffuser(); else diffuser(); }
    if (p == "keeper")   { if (print_orient) flip(Z_KEEP[1]) keeper(); else keeper(); }
    if (p == "crown")    { if (print_orient) flip(CROWN_TOP) crown(); else crown(); }
    if (p == "foot")     foot();
    if (p == "clip_test") {   // 30 mm of the core with a turn of the channel: check the strip clicks in
        if (print_orient) drop(95) intersection() { body(); translate([0, 0, 95]) cylinder(r = 40, h = 30); }
        else intersection() { body(); translate([0, 0, 95]) cylinder(r = 40, h = 30); }
    }
    if (p == "glow_test")     // 30 mm of the diffuser on a flange that centres it over clip_test: check the glow
        union() { ring(DIFF_R[0], DIFF_R[1], 0, 30); ring(CORE_R[1] + 0.4, DIFF_R[1], 0, 1.2); }
    if (p == "lock_test") {   // the top 25 mm of the core: try the crown's twist lock before the 9 h body print
        if (print_orient) drop(Z_TOP - 25) intersection() { body(); translate([0, 0, Z_TOP - 25]) cylinder(r = 40, h = 26); }
        else intersection() { body(); translate([0, 0, Z_TOP - 25]) cylinder(r = 40, h = 26); }
    }
}

// ===================================================================== select
if (part == "assembly") {
    body(); dish(); diffuser(); keeper(); crown(); foot();
    %bank(); %plug(); %board(); %usb_plug(); %usb_joint(); %imu(); %switchbox(); %strip(); %magnets(); %screws();
}
printable(part);
if (part == "bank")       bank();
if (part == "plug")       plug();
if (part == "board")      board();
if (part == "usb_plug")   usb_plug();
if (part == "usb_joint")  usb_joint();
if (part == "imu")        imu();
if (part == "switchbox")  switchbox();
if (part == "strip")      strip();
if (part == "leds")       leds();
if (part == "v_mark")     v_mark();
if (part == "magnets")    magnets();
if (part == "screws")     screws();
if (part == "pad")        pad();
if (part == "pad_washer") pad_washer();
if (part == "staples")    staples();
if (part == "rig_bar")       rig_bar();
if (part == "rig_carabiner") rig_carabiner();
if (part == "rig_cord")      rig_cord();
if (part == "info") echo(str("spiral: ", HEL_N, " turns; start ", HEL_A0, " deg; strip ends at ", hel(U_END)[0] % 360,
                             " deg, z ", hel(U_END)[1], "; pitch ", (HEL_Z[1] - HEL_Z[0]) / HEL_N, " mm; LEDs per turn ",
                             144 / (HEL_N * U_END)));
