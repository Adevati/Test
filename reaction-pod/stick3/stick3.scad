// =====================================================================
//  LIGHT STICK v3  -  plug-together Tron light stick, 37.8 cm tall
//  Parametric OpenSCAD model. Units: millimetres. OpenSCAD 2021.01+
//
//  Built like a light sabre: a black hex hilt and a glowing blade.
//  - The hilt holds the power bank (standing up, ports down), the Sparkle
//    Motion board, the motion sensor, the on/off switch and a USB-C
//    charging socket.
//  - One uncut 1 m LED strip winds round a slim printed core in a spiral
//    channel. It snaps in with its adhesive backing left on.
//  - The blade is one natural-PETG print, tube and cap together, 51 mm
//    across. It twists onto the lid's collar.
//  - To charge, plug a USB-C charger into the socket on the back of the hilt.
//  No soldering: everything plugs in, screws down or is held by a zip tie.
//
//  Every part is modelled where it sits in the standing stick: the stick's
//  axis is Z and the floor is Z = 0. The hex has its flats facing +-y.
//  On a rig it hangs upside down from a cord, like the v2 stick (rig kit
//  from ../stick/stick.scad). Set print_orient = true to export a part in
//  its print orientation.
//
//  Printed parts (one stick):
//    hilt      black PETG     hex shell with the bank's guides and every seat, printed upright
//    dish      black PETG     bottom: cord bar, magnets, sensor deck
//    lid       black PETG     closes the hilt, clamps the core, carries the blade's twist-lock collar
//    core      natural PETG   slim column with the spiral channel for the strip
//    blade     natural PETG   the glowing tube and its cap, one piece
//    foot      TPU 95A        foot ring (the same as v2)
//    pad       black PETG     grass pad (the v2 part: ../stick/stl/print/pad.stl)
//
//  Bought parts:
//  - Adafruit Sparkle Motion, Adafruit MPU-6050 (STEMMA QT), a STEMMA QT cable
//    and a USB-C round panel-mount extension (Adafruit 4218)
//  - Anker 321 power bank (PowerCore 5K)
//  - USB-A extension with an on/off switch, and a short USB-A to USB-C cable
//  - BTF-Lighting WS2812B strip, 1 m, 144 LEDs/m, and a JST SM 3-pin pigtail
//  - 6 x M3 x 10 pan-head screws, 3 x 10 x 3 mm magnets, 4 small zip ties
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
module box(x0, x1, y0, y1, z0, z1) translate([min(x0, x1), min(y0, y1), min(z0, z1)])
    cube([abs(x1 - x0), abs(y1 - y0), abs(z1 - z0)]);
module at_xy(p, z = 0) translate([p[0], p[1], z]) children();
function polar(r, a) = [r * cos(a), r * sin(a)];
// hex with flats facing +-y (corners at +-x), inradius ri, corner radius rc
module hexy2d(ri, rc = 5) offset(r = rc) offset(delta = -rc) circle(r = ri / cos(30), $fn = 6);
module hexp(ri, z0, z1, rc = 5) translate([0, 0, z0]) linear_extrude(z1 - z0) hexy2d(ri, rc);

// ---------------------------------------------------------------- bought parts
BANK    = [45.8, 22, 97];        // Anker 321 (PowerCore 5K): ports on a 46 x 22 end, which faces DOWN
PLUG_A  = [20, 11.5, 32];        // USB-A plug of the switch extension, in the bank's USB-A port
PLUG_AX = -8;                    //   its centre (assumed: both ports within the middle 39 mm of the end)
PLUG_C  = [12, 7, 26];           // USB-C plug of the charging socket's cable, in the bank's USB-C port
PLUG_CX = 11;
BOARD   = [33, 45, 1.6];         // Sparkle Motion, standing on the +y wall: 33 across (x), 45 tall (z)
BOARD_H = 10.3;                  // tallest part, from the back of the board
BZ      = [72, 117];             // board bottom and top
BY      = [33.4, 35.0];          // board front (parts side, facing the middle) and back
IMU     = [26, 17.8, 1.6];       // Adafruit MPU-6050 (3886), flat, chip up, long side along x
IMU_H   = 4.6;
IMU_Z   = 17;                    // it sits in a 1 mm pocket in the sensor deck
SWBOX   = [36, 12, 14];          // switch box on the USB extension, typical (x, y, z)
SW_C    = [-2.5, -31.2];         // centre: against the -y wall, button out through the window
SW_Z    = 20;                    // switch shelf top
JOINT   = [17, 9, 46];           // USB-A socket of the extension with the A-to-C cable plugged in, standing up
JOINT_C = [11.5, 29];
JOINT_Z = 19;
SOCK_Z  = 50;                    // USB-C panel socket (Adafruit 4218) in the -y flat: centre height
SOCK_D  = 22.2;                  // its hole (Adafruit: 21.5 - 27 mm)
MAG     = [10, 3];               // 10 x 3 mm disc magnets, as v2 and the pods

// ---------------------------------------------------------------- key sizes
HX      = 40;                    // hilt: hex inradius, 80 mm across flats
WALL    = 2.5;
HXI     = HX - WALL;             // 37.5 inside
PL_Z    = [2, 5];                // dish floor: same heights as the v2 plate (same foot, pad and cord)
Z_JOINT = 16;                    // dish rim = bottom of the hilt
Z_BANK  = [60, 60 + BANK[2]];    // 60 .. 157: the bank stands on two pillars, ports down
Z_LID   = [Z_BANK[1], Z_BANK[1] + 8];   // 157 .. 165
COLLAR  = [25.7, 31, Z_LID[1], Z_LID[1] + 12];   // twist-lock collar on the lid: r0, r1, z0, z1
BLADE_R = [23.3, 25.5];          // blade tube: 51 mm outside, 2.2 mm wall (5 perimeters)
Z_TOP   = 378;                   // top of the blade's cap
CAP_T   = 3;
CORE_TOP = 372;
BORE_R  = 8.5;                   // the strip's wires run down the middle of the core
COL_R   = 15;                    // core column
CONE_R  = [20, 16.5];            // core base: a 45 degree cone the lid clamps down on
CONE_Z  = Z_LID[0] + CONE_R[0] - CONE_R[1];   // 160.5
CONE_FLAT = -18;                 // a flat on the cone keeps the core from turning
LID_HOLE = 16.7;                 // the core and its strip pass through the lid
PILLAR  = [19.5, 23.3, 6];       // pillars under the bank's ends: x from, x to, half width
END_W   = [23.3, 25, 13];        // end walls: x from, x to, half width
RET_Y   = [11.4, 13];            // returns: they keep the bank centred in y
WEB_Y   = 1.5;                   // webs from the end walls out to the corners: 3 mm thick
DSCREW  = [[38, 0], [-38, 0], polar(40, 120), polar(40, 300)];   // dish screws, from below
LSCREW  = [[35, 0], [-35, 0]];   // lid screws, from above
HEAD_Z  = 13;                    // dish screw heads seat here
MAG_A   = [0, 120, 240];
MAG_R   = 19.5;
MAG_Z   = [PL_Z[0] + 0.4, PL_Z[0] + 0.4 + MAG[1]];
POCKET_R = 8;                    // cord pocket
CORD_BAR = [6, 7];               // the bar across it: width (y), height
DECK    = [28, 21, 18];          // sensor deck over the cord pocket: x, y, top
WIN     = [SW_C[0] - 15, SW_C[0] + 15, 22.5, 32];   // switch window in the -y flat: x0, x1, z0, z1

// ---------------------------------------------------------------- spiral
STRIP   = [12, 0.5, 1.6];        // IP30 strip: width, board + tape + backing, LED height (12 mm wide at 144/m)
HEL_R   = COL_R - 1.5;           // channel floor = the back of the strip: 13.5
HEL_L   = 1020;                  // groove length: the 1000 mm strip and 20 mm to spare
HEL_Z   = [185, 363];            // strip centre line, start and end
HEL_A0  = 270;                   // start angle: the input end
HEL_N   = sqrt(HEL_L * HEL_L - pow(HEL_Z[1] - HEL_Z[0], 2)) / (2 * PI * (HEL_R + 0.25));
function hel(u) = [HEL_A0 + 360 * HEL_N * u, HEL_Z[0] + (HEL_Z[1] - HEL_Z[0]) * u];
U_END   = 1000 / HEL_L;          // where the strip ends
SLOT    = [13, 15];              // wire slots through the core wall: along the spiral, along z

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
CH = let(r0 = HEL_R, r1 = HEL_R + 1.1, rs = COL_R + 0.3) [
    [[r0, -5.5], [r1, -5.5], [r1, 5.5], [r0, 6.6]],                                        // channel
    [[r1 - 0.3, -5.3], [rs, -5.5 - (rs - r1)], [rs, 5.5 + (rs - r1)], [r1 - 0.3, 5.3]],    // lead-in at the surface
    [[r0, -6.2], [r0 + 0.7, -6.2], [r0 + 0.7, -5.2], [r0, -5.2]]];                         // undercut for the lower edge
module groove() for (p = CH) helix_sweep(p, -0.006, 1.006);
// a slot through the core wall at spiral position u, len mm long along the spiral
module wire_slot(u, len = SLOT[0]) let(a = hel(u)[0], z = hel(u)[1])
    rotate(a) translate([BORE_R - 1, -len / 2, z - SLOT[1] / 2]) cube([COL_R - BORE_R + 2, len, SLOT[1]]);

// ===================================================================== HILT
// Hex shell, printed upright (its bottom edge on the bed). Everything inside
// grows from the bed or from a wall at 45 degrees, so it needs no supports.
// The bank drops in from the top before the lid goes on.

// symmetric parts at the +x and -x ends of the bank
module bank_guides() for (s = [-1, 1]) {
    box(s * PILLAR[0], s * PILLAR[1], -PILLAR[2], PILLAR[2], Z_JOINT, Z_BANK[0]);       // pillar: the bank stands on it
    box(s * END_W[0], s * END_W[1], -END_W[2], END_W[2], Z_JOINT, Z_BANK[1]);           // end wall
    box(s * END_W[0], s * (HX - 1), -WEB_Y, WEB_Y, Z_JOINT, Z_BANK[1]);                 // web out to the corner
    at_xy(DSCREW[s > 0 ? 0 : 1], Z_JOINT) cylinder(d = 7.5, h = 12);                    // boss: dish screw
    at_xy(LSCREW[s > 0 ? 0 : 1], Z_LID[0] - 12) {                                       // boss: lid screw
        cylinder(d = 7.5, h = 12);
        translate([0, 0, -3.75]) cylinder(r1 = 0, r2 = 3.75, h = 3.75 + E);
    }
    for (t = [-1, 1]) hull() {                                                          // returns, 45 degree underside
        box(s * END_W[0], s * END_W[1], t * RET_Y[0], t * RET_Y[1], Z_BANK[0], Z_BANK[1]);
        box(s * (END_W[0] - 5), s * END_W[1], t * RET_Y[0], t * RET_Y[1], Z_BANK[0] + 5, Z_BANK[1]);
    }
}
// One corner seat for the board. The board's back rests on a pad, a post and
// an end block locate the corner, and wedge lips snap over the board's front.
// (u, v) = distance outwards from the board's corner along x and z.
LIP = [0.8, 1.2];                // how far a lip reaches over the board, lip thickness
function span(c, s, a, b) = [min(c + s * a, c + s * b), max(c + s * a, c + s * b)];
module board_seat(sx, sz) {
    c = [sx * BOARD[0] / 2, sz > 0 ? BZ[1] : BZ[0]];
    yl = BY[0] - LIP[1];         // front of the lips
    yw = HXI + 0.5;              // into the wall
    module uv(u0, u1, v0, v1, y0, y1) let(X = span(c[0], sx, u0, u1), Z = span(c[1], sz, v0, v1))
        box(X[0], X[1], y0, y1, Z[0], Z[1]);
    uv(-5, 2.5, -5, 2.5, BY[1], yw);                                   // back pad
    hull() {                                                           // post (45 degree gusset under a top one)
        uv(0.3, 2.5, -5, 2.5, yl, yw);
        if (sz > 0) uv(0.3, 2.5, -5 - (yw - yl), -5, yw - E, yw);
    }
    hull() {                                                           // end block (45 degree gusset under a bottom one)
        uv(-5, 2.5, 0.3, 2.5, yl, yw);
        if (sz < 0) uv(-5, 2.5, 2.5, 2.5 + yw - yl, yw - E, yw);
    }
    hull() { uv(-LIP[0], 0.3, -5, 0.3, BY[0] - 0.4, BY[0] - 0.2); uv(0.3 - E, 0.3, -5, 0.3, yl, yl + 0.2); }   // side lip
    hull() { uv(-5, 0.3, -LIP[0], 0.3, BY[0] - 0.4, BY[0] - 0.2); uv(-5, 0.3, 0.3 - E, 0.3, yl, yl + 0.2); }   // end lip
}
// cradle for the USB joint, standing on the +y wall; two zip ties go through
// tunnels behind it and round its front
module joint_cradle() difference() {
    x0 = JOINT_C[0] - JOINT[0] / 2 - 0.5;
    x1 = JOINT_C[0] + JOINT[0] / 2 + 0.5;
    yf = JOINT_C[1] - JOINT[1] / 2 - 0.5;
    yb = JOINT_C[1] + JOINT[1] / 2 + 0.5;
    union() {
        box(x0 - 2, x1 + 2, yf, HXI + 0.5, Z_JOINT, JOINT_Z);          // floor
        box(x0 - 2, x0, yf, HXI + 0.5, Z_JOINT, JOINT_Z + 42);         // side walls
        box(x1, x1 + 2, yf, HXI + 0.5, Z_JOINT, JOINT_Z + 42);
        box(x0, x1, yb, HXI + 0.5, Z_JOINT, JOINT_Z + 42);             // back block
    }
    for (z = [JOINT_Z + 9, JOINT_Z + 31]) box(x0 - 3, x1 + 3, yb + 0.8, yb + 2.8, z, z + 4);   // tie tunnels
}
// switch shelf at the bottom of the -y wall; a zip tie runs down one slot,
// through a tunnel in the shelf, up the other slot and over the box
module switch_shelf() difference() {
    box(SW_C[0] - SWBOX[0] / 2 - 4, SW_C[0] + SWBOX[0] / 2 + 4, -HXI - 0.5, SW_C[1] + SWBOX[1] / 2 + 1, Z_JOINT, SW_Z);
    for (x = [SW_C[0] - SWBOX[0] / 2 - 1.75, SW_C[0] + SWBOX[0] / 2 + 1.75])
        box(x - 1, x + 1, SW_C[1] - 1.5, SW_C[1] + 1.5, Z_JOINT + 0.8, SW_Z + 1);
    box(SW_C[0] - SWBOX[0] / 2 - 3, SW_C[0] + SWBOX[0] / 2 + 3, SW_C[1] - 1.5, SW_C[1] + 1.5, Z_JOINT + 0.8, Z_JOINT + 2.8);
}
// the charging socket's hole: round, with a short flat top so it prints
// upright (the socket's flange covers it)
module socket_hole() hull() {
    translate([0, -HX - 1, SOCK_Z]) rotate([-90, 0, 0]) cylinder(d = SOCK_D, h = WALL + 2);
    box(-3.5, 3.5, -HX - 1, -HXI + 1, SOCK_Z, SOCK_Z + SOCK_D / 2 + 1.2);
}
module hilt() difference() {
    union() {
        difference() {
            hexp(HX, Z_JOINT, Z_LID[0]);
            hexp(HXI, Z_JOINT - 1, Z_LID[0] + 1, 2.5);
        }
        intersection() {                                               // everything inside stays inside the shell
            hexp(HX - 0.5, Z_JOINT, Z_LID[0]);
            union() {
                bank_guides();
                for (sx = [-1, 1], sz = [-1, 1]) board_seat(sx, sz);
                joint_cradle();
                switch_shelf();
                for (p = [DSCREW[2], DSCREW[3]]) at_xy(p, Z_JOINT) cylinder(d = 7.5, h = 12);   // corner bosses
            }
        }
        // locating lip: the lid fits over it
        difference() { hexp(HXI + 0.5, Z_LID[0] - E, Z_LID[0] + 2, 3); hexp(HXI - 1.5, Z_LID[0] - 1, Z_LID[0] + 3, 1); }
    }
    for (p = DSCREW) at_xy(p, Z_JOINT - 1) cylinder(d = 2.7, h = 13);   // M3 pilots, from below
    for (p = LSCREW) at_xy(p, Z_LID[0] - 12) cylinder(d = 2.7, h = 13); // M3 pilots, from above
    socket_hole();
    box(WIN[0], WIN[1], -HX - 1, -HXI + 1, WIN[2], WIN[3]);            // switch window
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
module dish_inside() union() {
    hull() {
        translate([0, 0, PL_Z[1]]) cylinder(r = 28.5, h = E);
        hexp(HXI, Z_JOINT - E, Z_JOINT, 2.5);
    }
    hexp(HXI, Z_JOINT - E, Z_JOINT + 4, 2.5);
}
// locating lip inside the hilt, notched round whatever stands on the hilt's bottom edge
module dish_lip() difference() {
    hexp(HXI - 0.25, Z_JOINT - E, Z_JOINT + 3, 2.25);
    hexp(HXI - 1.75, Z_JOINT - 1, Z_JOINT + 4, 1);
    for (s = [-1, 1]) box(s * 28, s * 50, -WEB_Y - 1, WEB_Y + 1, Z_JOINT - 1, Z_JOINT + 4);          // webs
    for (p = DSCREW) at_xy(p, Z_JOINT - 1) cylinder(d = 10, h = 6);                                // screw bosses
    box(SW_C[0] - SWBOX[0] / 2 - 5, SW_C[0] + SWBOX[0] / 2 + 5, -50, -20, Z_JOINT - 1, Z_JOINT + 4);   // switch shelf
    box(JOINT_C[0] - 12, JOINT_C[0] + 12, 20, 50, Z_JOINT - 1, Z_JOINT + 4);                        // joint cradle
}
module dish() difference() {
    union() {
        difference() { dish_outside(); dish_inside(); }
        dish_lip();
        translate([0, 0, PL_Z[0]]) cylinder(r = 31, h = PL_Z[1] - PL_Z[0]);          // floor
        intersection() {                                                             // screw columns
            dish_outside();
            for (p = DSCREW) at_xy(p) cylinder(d = 10, h = Z_JOINT);
        }
        ccube([DECK[0], DECK[1], DECK[2] - PL_Z[1] + E], PL_Z[1] - E);              // sensor deck = cord pocket roof
        for (a = MAG_A) at_xy(polar(MAG_R, a), PL_Z[1] - E) cylinder(d = MAG[0] + 3, h = MAG_Z[1] - PL_Z[1] + 0.6);
    }
    // magnets: pressed in from above before anything else, 0.4 mm skin underneath
    for (a = MAG_A) at_xy(polar(MAG_R, a), MAG_Z[0]) cylinder(d = MAG[0] + 0.3, h = 10);
    // cord pocket, open underneath; the bar spans it
    difference() {
        translate([0, 0, PL_Z[0] - 1]) cylinder(r = POCKET_R, h = 16 - PL_Z[0] + 1);
        translate([-POCKET_R - 1, -CORD_BAR[0] / 2, PL_Z[0] - 2]) cube([2 * POCKET_R + 2, CORD_BAR[0], CORD_BAR[1] + 2]);
    }
    ccube([IMU[0] + 0.4, IMU[1] + 0.4, 5], IMU_Z);                                  // sensor pocket, 1 mm deep
    box(8.5, 11.5, -DECK[1], DECK[1], 12.5, 14.5);                                  // zip tie tunnel under the sensor
    rotate_extrude($fa = 1) polygon(FOOT_GROOVE);                                    // foot ring dovetail (v2)
    // screws: M3 x 10 pan head, from below
    for (p = DSCREW) at_xy(p) {
        translate([0, 0, -1]) cylinder(d = 3.4, h = Z_JOINT + 5);
        translate([0, 0, -1]) cylinder(d = 6.6, h = HEAD_Z + 1);
    }
}

// ===================================================================== LID
// Closes the top of the hilt and holds the bank down. Its 45 degree cone
// clamps the core's base. Printed upright. The collar on top carries three
// pins for the blade's twist lock.
BAY_A    = [90, 210, 330];
BAY_TURN = 25;
BAY_PIN  = [3.5, COLLAR[2] + 6];   // pin diameter, pin height (171)
BAY_W    = BAY_PIN[0] + 0.4;       // slot width
module cone(r0, r1, z0) translate([0, 0, z0]) cylinder(r1 = r0, r2 = r1, h = r0 - r1);
module lid() difference() {
    union() {
        hull() {
            hexp(HX, Z_LID[0], Z_LID[1] - 1.5);
            hexp(HX - 1.5, Z_LID[1] - 1.5, Z_LID[1], 3.5);
        }
        ring(COLLAR[0], COLLAR[1] - 1, COLLAR[2] - E, COLLAR[3]);
        ring(COLLAR[0], COLLAR[1], COLLAR[2] - E, COLLAR[3] - 1);
        translate([0, 0, COLLAR[3] - 1 - E]) difference() {                         // chamfered top edge
            cylinder(r1 = COLLAR[1], r2 = COLLAR[1] - 1, h = 1 + E);
            translate([0, 0, -1]) cylinder(r = COLLAR[0], h = 3);
        }
        for (a = BAY_A) rotate(a) translate([BLADE_R[0] + 0.2, 0, BAY_PIN[1]]) rotate([0, 90, 0])
            cylinder(d = BAY_PIN[0], h = COLLAR[0] - BLADE_R[0] + 0.3, $fn = 24);
    }
    // the hilt's lip fits up into this
    difference() { hexp(HXI + 0.7, Z_LID[0] - 1, Z_LID[0] + 2.3, 3.2); hexp(HXI - 1.7, Z_LID[0] - 2, Z_LID[0] + 3, 0.8); }
    intersection() {                                                                 // the core's base
        cone(CONE_R[0] + 0.2, CONE_R[1], Z_LID[0] - E);
        box(-30, 30, CONE_FLAT - 0.2, 30, Z_LID[0] - 1, Z_LID[1]);
    }
    translate([0, 0, Z_LID[0]]) cylinder(r = LID_HOLE, h = 20);
    for (p = LSCREW) at_xy(p) {
        translate([0, 0, Z_LID[0] - 1]) cylinder(d = 3.4, h = 20);
        translate([0, 0, Z_LID[1] - 4]) cylinder(d = 6.6, h = 5);
    }
}

// ===================================================================== CORE
// Natural PETG, printed upright on its cone. The strip's input wires go in
// through a slot at the bottom of the spiral, down the bore and out under
// the cone towards the board; the strip's far end tucks into the top slot.
module core() difference() {
    union() {
        intersection() {
            cone(CONE_R[0], CONE_R[1], Z_LID[0]);
            box(-30, 30, CONE_FLAT, 30, Z_LID[0] - 1, CONE_Z + 1);
        }
        translate([0, 0, CONE_Z - E]) cylinder(r = COL_R, h = CORE_TOP - CONE_Z + E);
    }
    translate([0, 0, Z_LID[0] - 1]) cylinder(r = BORE_R, h = CORE_TOP - Z_LID[0] + 2);
    box(-3.5, 3.5, 0, 16, Z_LID[0] - 1, Z_LID[0] + 2.5);          // wire groove under the cone, towards the board
    groove();
    wire_slot(0);                // strip input
    wire_slot(U_END, 34);        // strip output end: its connector tucks in here
}

// ===================================================================== BLADE
// Natural PETG, tube and cap in one print, cap down: 5 perimeters, so the
// wall is solid. L slots at its bottom take the collar's pins: push down,
// turn clockwise (seen from above) until it clicks. A ring under the cap
// keeps the top of the core centred.
module blade_slots() for (a = BAY_A) {
    r0 = BLADE_R[0] - 1;
    t = BLADE_R[1] - BLADE_R[0] + 2;
    z0 = BAY_PIN[1] - BAY_W / 2;
    z1 = BAY_PIN[1] + BAY_W / 2;
    rotate(a - BAY_TURN) translate([r0, -BAY_W / 2, Z_LID[1] - 1]) cube([t, BAY_W, z1 - Z_LID[1] + 1]);   // way in, from the bottom edge
    difference() {
        rotate(a - BAY_TURN - 4.5) translate([0, 0, z0]) rotate_extrude(angle = BAY_TURN + 9, $fn = 360)
            translate([r0, 0]) square([t, BAY_W]);
        // the neck: 0.35 mm bumps on both edges of the slot, just before the locked position
        rotate(a - 5.5) {
            translate([r0 - 1, -0.6, z0 - 1]) cube([t + 2, 1.2, 1.35]);
            translate([r0 - 1, -0.6, z1 - 0.35]) cube([t + 2, 1.2, 1.35]);
        }
    }
}
module blade() difference() {
    union() {
        ring(BLADE_R[0], BLADE_R[1], Z_LID[1], Z_TOP - 1);
        translate([0, 0, Z_TOP - CAP_T]) cylinder(r = BLADE_R[1], h = CAP_T - 1 + E);
        translate([0, 0, Z_TOP - 1]) cylinder(r1 = BLADE_R[1], r2 = BLADE_R[1] - 1, h = 1);
        ring(COL_R + 0.3, COL_R + 2, CORE_TOP - 3, Z_TOP - CAP_T + E);              // centres the core's top
    }
    blade_slots();
    v_mark(1);
}
module v_mark(extra = 0) translate([0, 0, Z_TOP - 0.8]) linear_extrude(0.8 + extra) scale(0.55) v_glyph();   // V engraved 0.8 mm

// ===================================================================== BOUGHT PARTS (ghosts)
module bank() ccube(BANK, Z_BANK[0]);
module plug() {
    translate([PLUG_AX, 0, 0]) ccube(PLUG_A, Z_BANK[0] - PLUG_A[2]);
    translate([PLUG_CX, 0, 0]) ccube(PLUG_C, Z_BANK[0] - PLUG_C[2]);
}
module board() {
    box(-BOARD[0] / 2, BOARD[0] / 2, BY[0], BY[1], BZ[0], BZ[1]);
    box(-BOARD[0] / 2 + 4, BOARD[0] / 2 - 4, BY[1] - BOARD_H, BY[0], BZ[0] + 4, BZ[1] - 4);   // parts, clear of the corners
}
module usb_joint() at_xy(JOINT_C) ccube(JOINT, JOINT_Z);
module imu() { ccube(IMU, IMU_Z); ccube([IMU[0] - 2, IMU[1] - 4, IMU_H - IMU[2]], IMU_Z + IMU[2]); }
module switchbox() at_xy(SW_C) ccube(SWBOX, SW_Z);
// Adafruit 4218: flange outside, nut inside, then the socket's body and its cable
module socket() translate([0, 0, SOCK_Z]) rotate([90, 0, 0]) {
    translate([0, 0, HX]) cylinder(d = 27, h = 2.5);
    translate([0, 0, HXI - 3]) cylinder(d = 29.5, h = 3, $fn = 6);
    translate([0, 0, 16]) cylinder(d = 20, h = HXI - 3 - 16);
    translate([0, 0, 10]) cylinder(d = 8, h = 6);
}
module strip() helix_sweep([[HEL_R + 0.05, -STRIP[0] / 2], [HEL_R + STRIP[1], -STRIP[0] / 2],
                             [HEL_R + STRIP[1], STRIP[0] / 2], [HEL_R + 0.05, STRIP[0] / 2]], 0, U_END);
// the 144 LEDs, 5 x 5 mm, on the strip's face (for the viewer)
module leds() for (i = [0 : 143]) let(u = (3.47 + 6.944 * i) / HEL_L, a = hel(u)[0], z = hel(u)[1])
    rotate(a) translate([HEL_R + STRIP[1], 0, z]) rotate([0, 90, 0]) ccube([5, 5, STRIP[2]], 0);
module magnets() for (a = MAG_A) at_xy(polar(MAG_R, a), MAG_Z[0]) cylinder(d = MAG[0], h = MAG[1]);
module screws() {
    for (p = DSCREW) at_xy(p) {
        translate([0, 0, HEAD_Z - 2.4]) cylinder(d = 5.6, h = 2.4);
        translate([0, 0, HEAD_Z - E]) cylinder(d = 2.9, h = 10);
    }
    for (p = LSCREW) at_xy(p) {
        translate([0, 0, Z_LID[1] - 4]) cylinder(d = 5.6, h = 2.4);
        translate([0, 0, Z_LID[1] - 14 + E]) cylinder(d = 2.9, h = 10);
    }
}

// ===================================================================== RIG KIT
// Bar coordinates, as v2: a 1.6 in bar along X at y 0, z 0. The stick hangs
// upside down: z_rig = -z_stick - RIG_DROP. The cord (3 mm paracord) loops
// round the bar, through the carabiner and round the dish's cord bar.
RIG_DROP = 135;
BAR_R = 20.32;
module cord_band(t = 3) rotate([90, 0, 90]) linear_extrude(t, center = true)
    difference() { offset(r = t) children(); children(); }
module rig_cord() {
    cord_band() hull() { circle(r = BAR_R + 0.1); translate([0, -74.6]) circle(r = 2.6); }
    bz = -(PL_Z[0] + CORD_BAR[1] / 2) - RIG_DROP;
    cord_band() hull() {
        translate([0, -114.9]) circle(r = 2.6);
        translate([0, bz]) offset(r = 0.4) square([CORD_BAR[0] + 0.2, CORD_BAR[1] + 0.2], center = true);
    }
}

// ===================================================================== print poses
module flip(ztop) translate([0, 0, ztop]) rotate([180, 0, 0]) children();
module drop(z0) translate([0, 0, -z0]) children();
module pose(z0) if (print_orient) drop(z0) children(); else children();

CLIP_Z = [240, 270];
module clip_test() intersection() { core(); translate([0, 0, CLIP_Z[0]]) cylinder(r = 30, h = CLIP_Z[1] - CLIP_Z[0]); }
// a 40 mm ring of the blade: stand it over clip_test to see the glow; three tabs centre it
module glow_test() {
    ring(BLADE_R[0], BLADE_R[1], 0, 40);
    for (a = [0, 120, 240]) rotate(a) translate([COL_R + 1.2, -2, 0]) cube([BLADE_R[0] - COL_R - 1.2 + 0.5, 4, 2]);
}
module lock_test() {   // the collar, and the bottom 20 mm of the blade: try the twist lock first
    drop(Z_LID[0]) intersection() { lid(); cylinder(r = 33, h = COLLAR[3] + 1); }
    translate([70, 0, 0]) drop(Z_LID[1]) intersection() { blade(); translate([0, 0, Z_LID[1]]) cylinder(r = 30, h = 20); }
}

module printable(p) {
    if (p == "hilt")  pose(Z_JOINT) hilt();
    if (p == "dish")  pose(PL_Z[0]) dish();
    if (p == "lid")   pose(Z_LID[0]) lid();
    if (p == "core")  pose(Z_LID[0]) core();
    if (p == "blade") { if (print_orient) flip(Z_TOP) blade(); else blade(); }
    if (p == "foot")  foot();
    if (p == "clip_test") pose(CLIP_Z[0]) clip_test();
    if (p == "glow_test") glow_test();
    if (p == "lock_test") lock_test();
}

// ===================================================================== select
if (part == "assembly") {
    hilt(); dish(); lid(); core(); blade(); foot();
    %bank(); %plug(); %board(); %usb_joint(); %imu(); %switchbox(); %socket(); %strip(); %magnets(); %screws();
}
printable(part);
if (part == "bank")       bank();
if (part == "plug")       plug();
if (part == "board")      board();
if (part == "usb_joint")  usb_joint();
if (part == "imu")        imu();
if (part == "switchbox")  switchbox();
if (part == "socket")     socket();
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
                             144 / (HEL_N * U_END), "; LED tops r ", HEL_R + STRIP[1] + STRIP[2],
                             ", blade inside r ", BLADE_R[0]));
