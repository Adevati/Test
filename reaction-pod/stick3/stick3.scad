// =====================================================================
//  LIGHT STICK v3  -  plug-together Tron light stick, 40 cm tall
//  Parametric OpenSCAD model. Units: millimetres. OpenSCAD 2021.01+
//
//  Built like a light sabre: a black hex hilt and a glowing blade.
//  - The hilt holds the power bank (standing up, ports down), the Mini
//    Sparkle Motion board, the motion sensor, the on/off switch and a USB-C
//    charging socket.
//  - One uncut 1 m LED strip winds round a slim printed core and a short
//    crown on top of it, in a spiral channel. Its own tape holds it there.
//  - The blade is a natural-PETG tube, 64 mm (2.5 in) across and 216 mm
//    (8.5 in) long. It twists onto the lid's collar.
//  - The cap is a separate natural-PETG cup, 80 mm across, with the V on
//    top. The top turn of the spiral lights it, in a colour of its own.
//    It screws into the top of the crown.
//  - Nothing needs support material: every surface that faces down slopes
//    at 45 degrees or less, or bridges a gap between two walls.
//  - Between the blade and the cap sits a drop-in disc: a black divider
//    keeps the two colours apart, a natural open ring lets them blend.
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
//    crown     natural PETG   carries the spiral on into the cap; snaps onto the core
//    blade     natural PETG   the glowing tube
//    cap       natural PETG   the glowing cap with the V; screws into the crown
//    divider   black PETG     drop-in disc between blade and cap: two clean colours
//    ring      natural PETG   the open version of the disc: the colours blend
//    foot      TPU 95A        foot ring (the same as v2)
//    pad       black PETG     grass pad (the v2 part: ../stick/stl/print/pad.stl)
//
//  Bought parts:
//  - Adafruit Mini Sparkle Motion with terminal block (6314), an Adafruit
//    LSM6DSOX (4438) or LSM6DS3TR-C (4503) motion sensor (STEMMA QT; the
//    MPU-6050 3886 fits too), a STEMMA QT cable and a USB-C round
//    panel-mount extension (Adafruit 4218)
//  - INIU Pocket Rocket P50 power bank (10,000 mAh)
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
BANK    = [53.2, 26, 84];        // INIU Pocket Rocket P50, the largest of its listed sizes (83-84 x 51-53 x 25-26): ports on a 53 x 26 end, which faces DOWN
UP      = BANK[2] - 97;          // -13: everything above the lid sits this much lower than with the 97 mm Anker 321 the design started from
PLUG_A  = [20, 11.5, 32];        // USB-A plug of the switch extension, in the bank's USB-A port
PLUG_AX = -8;                    //   its centre (assumed). The pillars sit at the end's corners, so the plugs can be anywhere along it
PLUG_C  = [12, 7, 26];           // USB-C plug of the charging socket's cable, in the bank's USB-C port
PLUG_CX = 11;
BOARD   = [19.7, 32.3, 1.6];     // Mini Sparkle Motion with terminal block (6314), standing on the +y wall: 19.7 across (x), 32.3 tall (z)
BOARD_H = 12.4;                  // tallest part (the terminal block), from the back of the board
BZ      = [72, 72 + BOARD[1]];   // board bottom and top
SEAT_L  = 3;                     // each corner seat reaches 3 mm along the board's edges: the middle of every edge stays clear for its connectors
BY      = [33.4, 35.0];          // board front (parts side, facing the middle) and back
IMU     = [26, 17.8, 1.6];       // Adafruit LSM6DSOX (4438), LSM6DS3TR-C (4503) or MPU-6050 (3886): all 1.0 x 0.7 in, flat, chip up, long side along x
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
Z_BANK  = [60, 60 + BANK[2]];    // 60 .. 144: the bank stands on four corner pillars, ports down
Z_LID   = [Z_BANK[1], Z_BANK[1] + 8];   // 144 .. 152
COLLAR  = [32.3, 36.5, Z_LID[1], Z_LID[1] + 12];   // twist-lock collar on the lid: r0 (0.3 mm clear of the blade), r1, z0, z1
SPIGOT  = [27.5, 29.5];          // the ring inside the blade's foot: r0, r1 (0.3 mm clear of the blade)
BLADE_R = [29.8, 32];            // blade tube: 64 mm (2.5 in) outside, 2.2 mm wall (5 perimeters)
Z_BT    = 381 + UP;              // top of the blade: 216 mm (8.5 in) of tube
DISC_Z  = [380, 383, 382] + [UP, UP, UP];   // drop-in disc: bottom, top, top of its black rim (the cap's wall stops just above the rim)
DISC_R  = [16.4, 37.6, 40];      // divider hole, edge of its raised middle (centres the cap), outside
DISC_G  = [29.6, 32.2];          // groove in its underside: the blade's top edge sits in it
RING_R  = 28.6;                  // the open ring's hole
CAP_R   = 40;                    // cap: 80 mm across, as wide as the hilt
CAP_W   = 2.2;                   // cap wall and top
Z_TOP   = 417 + UP;              // top of the cap: it is 35 mm tall
CORE_TOP = 376 + UP;             // the core's top: 219 mm, the most the printer takes. The crown carries on
CROWN_TOP = Z_TOP - CAP_W - 0.05;   // the cap's top seats on the crown's top
BORE_R  = 8.5;                   // the strip's wires run down the middle of the core
COL_R   = 15;                    // core column
CONE_R  = [20, 16.5];            // core base: a 45 degree cone the lid clamps down on
CONE_Z  = Z_LID[0] + CONE_R[0] - CONE_R[1];   // 147.5
CONE_FLAT = -18;                 // a flat on the cone keeps the core from turning
LID_HOLE = 16.7;                 // the core and its strip pass through the lid
PILLAR  = [BANK[0] / 2 - 7, BANK[0] / 2 + 1, 6.5, 9.5];   // pillars under the bank's four corners: x from, x to, y from, y to.
                                 // The plugs (up to 11.5 mm thick, centred) pass between them, anywhere along the end
END_W   = [BANK[0] / 2 + 0.4, BANK[0] / 2 + 2.1, max(9.5, BANK[1] / 2 + 2)];   // end walls: x from, x to, half width (they carry the returns)
RET_Y   = [BANK[1] / 2 + 0.4, BANK[1] / 2 + 2];          // returns: they keep the bank centred in y
WEB_Y   = 1.5;                   // webs from the end walls out to the corners: 3 mm thick
DSCREW  = [[38, 0], [-38, 0], polar(40, 120), polar(40, 300)];   // dish screws, from below
LSCREW  = [[40.7, 0], [-40.7, 0]];   // lid screws, from above, in the corners outside the collar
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
HEL_Z   = [181.23, 407.69] + [UP, UP];   // strip centre line, start and end: LED 0 at z 182 + UP, LED 143 at z 402.5 + UP
HEL_A0  = 270;                   // start angle: the input end
HEL_N   = sqrt(HEL_L * HEL_L - pow(HEL_Z[1] - HEL_Z[0], 2)) / (2 * PI * (HEL_R + 0.25));
function hel(u) = [HEL_A0 + 360 * HEL_N * u, HEL_Z[0] + (HEL_Z[1] - HEL_Z[0]) * u];
U_END   = 1000 / HEL_L;          // where the strip ends
// LEDs 0-128 light the blade, 129 and 130 are at the disc and stay dark, 131-143 light the cap
function led_z(i) = hel((3.47 + 6.944 * i) / HEL_L)[1];
A_END   = hel(U_END)[0];         // angle of the strip's end
SLOT    = [13, 15];              // wire slots through the core wall: along the spiral, along z

// A polyhedron through rings of points: each ring is the same convex profile,
// counter-clockwise, placed further along a path. The ends are closed.
module sweep(rings) {
    n = len(rings) - 1;
    m = len(rings[0]);
    e = m * n;
    faces = concat(
        [for (i = [0 : n - 1], k = [0 : m - 1], t = [0 : 1]) let(a = m * i, b = m * (i + 1))   // triangles: CGAL needs flat faces
            t == 0 ? [a + k, a + (k + 1) % m, b + (k + 1) % m] : [a + k, b + (k + 1) % m, b + k]],
        [for (j = [1 : m - 2]) [0, j + 1, j]],
        [for (j = [1 : m - 2]) [e, e + j, e + j + 1]]);
    polyhedron([for (r = rings) each r], faces, convexity = 10);
}
// A convex profile swept along the spiral from u0 to u1. prof: [[r, dz], ...]
// counter-clockwise in the (r, z) plane; dz is measured from the spiral's centre line.
module helix_sweep(prof, u0 = 0, u1 = 1, seg = 72) {
    n = max(2, ceil(HEL_N * (u1 - u0) * seg));
    sweep([for (i = [0 : n]) let(u = u0 + (u1 - u0) * i / n, a = hel(u)[0], z = hel(u)[1])
           [for (p = prof) [p[0] * cos(a), p[0] * sin(a), z + p[1]]]]);
}
// The strip's channel, 1.5 mm deep. Every surface in it that faces down slopes
// at 45 degrees, so it prints without support:
//   core (printed upright): the strip's lower edge tucks into an undercut
//     behind a lip; above the strip the roof rises at 45 degrees.
//   crown (printed upside down): the same turned over, so there the undercut
//     takes the strip's upper edge.
// The strip's own tape holds it on the channel's floor: peel the backing as it
// goes in.
CH = let(r0 = HEL_R, rs = COL_R + 0.3) [
    [[r0, -5.5], [rs, -5.5], [rs, 6.4 + (rs - r0)], [r0, 6.4]],      // channel; its roof rises at 45 degrees
    [[r0 + 0.8, -5.3], [rs + 0.2, -6.5], [rs + 0.2, -5.3]],          // the lip's sloping face: 45 degrees, from r0 + 1 at the lip's top
    [[r0, -6.2], [r0 + 0.7, -6.2], [r0 + 0.7, -5.2], [r0, -5.2]]];   // undercut for the lower edge
CH_FLIP = [for (p = CH) [for (i = [len(p) - 1 : -1 : 0]) [p[i][0], -p[i][1]]]];
module groove(u1 = 1.006, flip = false) for (p = flip ? CH_FLIP : CH) helix_sweep(p, -0.006, u1);
// a slot through the core wall at spiral position u, len mm long along the spiral
module wire_slot(u, len = SLOT[0]) let(a = hel(u)[0], z = hel(u)[1])
    rotate(a) translate([BORE_R - 1, -len / 2, z - SLOT[1] / 2]) cube([COL_R - BORE_R + 2, len, SLOT[1]]);
// the same, as a wedge from the axis, w degrees wide: its floor and roof span
// between its two side walls, so they print as bridges either way up
module wire_wedge(u, w) let(a = hel(u)[0], z = hel(u)[1])
    rotate(a - w / 2) translate([0, 0, z - SLOT[1] / 2]) rotate_extrude(angle = w, $fn = 120) square([COL_R + 2, SLOT[1]]);

// ===================================================================== HILT
// Hex shell, printed upright (its bottom edge on the bed). Everything inside
// grows from the bed or from a wall at 45 degrees, so it needs no supports.
// The bank drops in from the top before the lid goes on.

// symmetric parts at the +x and -x ends of the bank
module bank_guides() for (s = [-1, 1]) {
    for (t = [-1, 1]) box(s * PILLAR[0], s * PILLAR[1], t * PILLAR[2], t * PILLAR[3], Z_JOINT, Z_BANK[0]);   // pillars: the bank stands on them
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
    uv(-SEAT_L, 2.5, -SEAT_L, 2.5, BY[1], yw);                                   // back pad
    hull() {                                                           // post (45 degree gusset under a top one)
        uv(0.3, 2.5, -SEAT_L, 2.5, yl, yw);
        if (sz > 0) uv(0.3, 2.5, -SEAT_L - (yw - yl), -SEAT_L, yw - E, yw);
    }
    hull() {                                                           // end block (45 degree gusset under a bottom one)
        uv(-SEAT_L, 2.5, 0.3, 2.5, yl, yw);
        if (sz < 0) uv(-SEAT_L, 2.5, 2.5, 2.5 + yw - yl, yw - E, yw);
    }
    hull() { uv(-LIP[0], 0.3, -SEAT_L, 0.3, BY[0] - 0.4, BY[0] - 0.2); uv(0.3 - E, 0.3, -SEAT_L, 0.3, yl, yl + 0.2); }   // side lip
    if (sz < 0)                                                        // end lip
        hull() { uv(-SEAT_L, 0.3, -LIP[0], 0.3, BY[0] - 0.4, BY[0] - 0.2); uv(-SEAT_L, 0.3, 0.3 - E, 0.3, yl, yl + 0.2); }
    else let(t = -2 * LIP[0] - 0.3)                                    // on a top seat it hangs: it tapers at 45 degrees from the side lip
        hull() { uv(-LIP[0], 0.3, -LIP[0], 0.3, BY[0] - 0.4, BY[0] - 0.2); uv(t, 0.3, 0.3 - E, 0.3, BY[0] - 0.4, BY[0] - 0.2);
                 uv(t, 0.3, 0.3 - E, 0.3, yl, yl + 0.2); }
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
    for (s = [-1, 1]) box(s * (END_W[0] - 1), s * 50, -END_W[2] - 1, END_W[2] + 1, Z_JOINT - 1, Z_JOINT + 4);   // the bank's end walls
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
        hull() for (r = [0, 8]) translate(concat(r * p / norm(p), [-1])) cylinder(d = 6.6, h = HEAD_Z + 1);   // head pocket, open to the side
    }
}

// ===================================================================== LID
// Closes the top of the hilt and holds the bank down. Its 45 degree cone
// clamps the core's base. Printed upright. The blade's foot drops into the
// gap between the collar round it and the spigot inside it. Three bars
// bridge that gap: they are the twist lock's pins, and held at both ends
// they print as bridges, without support.
BAY_A    = [90, 210, 330];
BAY_TURN = 25;
LOCK_C   = 0.4;                    // clearance all round a lock bar in its slot
BAY_PIN  = [4, 3, COLLAR[2] + 6];  // lock bar: width (along the turn), height, centre height (158)
// a bar along +x from r0 to r1, w wide and h tall, centred on y = 0 and z = 0, its long edges rounded
module bar(w, h, r0, r1) translate([r0, 0, 0]) rotate([0, 90, 0])
    linear_extrude(r1 - r0) offset(r = 0.8) square([h - 1.6, w - 1.6], center = true);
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
        ring(SPIGOT[0], SPIGOT[1], COLLAR[2] - E, COLLAR[3] - 0.8);                  // spigot
        translate([0, 0, COLLAR[3] - 0.8 - E]) difference() {                       // its top edge chamfered: the blade finds its way in
            cylinder(r1 = SPIGOT[1], r2 = SPIGOT[1] - 0.8, h = 0.8 + E);
            translate([0, 0, -1]) cylinder(r = SPIGOT[0], h = 3);
        }
        for (a = BAY_A) rotate(a) translate([0, 0, BAY_PIN[2]]) bar(BAY_PIN[0], BAY_PIN[1], SPIGOT[1] - 0.5, COLLAR[0] + 0.5);
    }
    translate([0, 0, COLLAR[3] - 0.8]) cylinder(r1 = COLLAR[0], r2 = COLLAR[0] + 0.8 + E, h = 0.8 + E);   // the collar's inner top edge chamfered
    // the hilt's lip fits up into this
    difference() { hexp(HXI + 0.7, Z_LID[0] - 1, Z_LID[0] + 2.3, 3.2); hexp(HXI - 1.7, Z_LID[0] - 2, Z_LID[0] + 3, 0.8); }
    intersection() {                                                                 // the core's base
        cone(CONE_R[0] + 0.2, CONE_R[1], Z_LID[0] - E);
        box(-30, 30, CONE_FLAT - 0.2, 30, Z_LID[0] - 1, Z_LID[1]);
    }
    translate([0, 0, Z_LID[0]]) cylinder(r = LID_HOLE, h = 20);
    for (p = LSCREW) at_xy(p) {
        translate([0, 0, Z_LID[0] - 1]) cylinder(d = 3.4, h = 20);
        translate([0, 0, Z_LID[1] - 4]) cylinder(d = 6.4, h = 5);
    }
}

// ===================================================================== CORE
// Natural PETG, printed upright on its cone. The strip's input wires go in
// through a slot at the bottom of the spiral, down the bore and out under
// the cone towards the board. At the top, a groove and a key inside the bore
// take the crown's snap.
SNAP    = [CORE_TOP - 12, CORE_TOP - 9.8, 9.3];   // snap groove in the bore: bottom, top, radius
KEY_A   = 90;                    // the key: a rib in the bore that fits the crown's wide slot
KEY_W   = [2.6, 3.2];            // rib width, slot width
module core() difference() {
    union() {
        difference() {
            union() {
                intersection() {
                    cone(CONE_R[0], CONE_R[1], Z_LID[0]);
                    box(-30, 30, CONE_FLAT, 30, Z_LID[0] - 1, CONE_Z + 1);
                }
                translate([0, 0, CONE_Z - E]) cylinder(r = COL_R, h = CORE_TOP - CONE_Z + E);
            }
            translate([0, 0, Z_LID[0] - 1]) cylinder(r = BORE_R, h = CORE_TOP - Z_LID[0] + 2);
        }
        rotate(KEY_A) hull() {                                    // key rib, its bottom at 45 degrees
            translate([BORE_R - 1.3, -KEY_W[0] / 2, CORE_TOP - 14]) cube([1.4, KEY_W[0], 14]);
            translate([BORE_R - 0.1, -KEY_W[0] / 2, CORE_TOP - 15.3]) cube([0.2, KEY_W[0], 15.3]);
        }
    }
    translate([0, 0, SNAP[0]]) cylinder(r = SNAP[2], h = SNAP[1] - SNAP[0]);          // snap groove
    translate([0, 0, SNAP[1] - E]) cylinder(r1 = SNAP[2], r2 = BORE_R - 1.4, h = SNAP[2] - BORE_R + 1.4);   // 45 degree roof, on in under the key
    box(-3.5, 3.5, 0, 16, Z_LID[0] - 1, Z_LID[0] + 2.5);          // wire groove under the cone, towards the board
    groove();
    wire_slot(0);                // strip input
}

// ===================================================================== CROWN
// Natural PETG, printed upside down (its top on the bed). It carries the
// spiral on from the core's top into the cap. Three fingers snap into the
// core's bore, and the wide slot between two of them fits the core's key, so
// the channel lines up. The strip's far end and its plug tuck into the bore
// through the slot at the end of the spiral. The top of its bore is threaded
// for the cap.
FING    = [6.6, 8.3, 0.7];       // snap fingers: inner and outer radius, barb
module crown() difference() {
    union() {
        translate([0, 0, CORE_TOP]) cylinder(r = COL_R, h = CROWN_TOP - CORE_TOP);
        translate([0, 0, SNAP[0] - 0.2]) difference() {           // fingers
            union() {
                cylinder(r = FING[1], h = CORE_TOP - SNAP[0] + 0.2 + E);
                cylinder(r1 = FING[1], r2 = FING[1] + FING[2], h = 0.7 + E);                            // lead-in
                translate([0, 0, 0.7]) cylinder(r = FING[1] + FING[2], h = 1 + E);                      // barbs
                translate([0, 0, 1.7]) cylinder(r1 = FING[1] + FING[2], r2 = FING[1], h = FING[2]);     // their tops at 45 degrees, as the groove's roof
            }
            translate([0, 0, -1]) cylinder(r = FING[0], h = 20);
            for (i = [0 : 2]) rotate(KEY_A + i * 120) translate([0, -(i ? 2 : KEY_W[1]) / 2, -1])
                cube([12, i ? 2 : KEY_W[1], CORE_TOP - SNAP[0] + 1.2]);   // three slots, the key slot wider
        }
    }
    translate([0, 0, SNAP[0] - 1]) cylinder(r = FING[0], h = CORE_TOP + 4 - SNAP[0] + 1);   // bore: narrow at the bottom,
    translate([0, 0, CORE_TOP + 4 - E]) cylinder(r1 = FING[0], r2 = BORE_R, h = BORE_R - FING[0]);   // 45 degrees out,
    translate([0, 0, CORE_TOP + 4 + BORE_R - FING[0] - E]) cylinder(r = BORE_R, h = 40);             // then full width
    groove(U_END + 10 / HEL_L, flip = true);
    wire_wedge(U_END, 90);       // strip output end: its plug tucks in here (21 mm across at the surface)
    thread(th_prof(TH_R[0] - 0.2, TH_R[1], 0.3), TH_Z[0], CROWN_TOP + TH_P);                        // the cap's thread
    translate([0, 0, CROWN_TOP - 0.8]) cylinder(r1 = BORE_R, r2 = BORE_R + 0.8 + E, h = 0.8 + E);    // its mouth chamfered
}

// ===================================================================== CAP THREAD
// The cap screws into the top of the crown's bore: a right-hand thread with
// 45 degree flanks, so it prints without support either way up. 3.5 mm pitch:
// about two and a half turns. The cap's top seats on the crown's top, so the
// cap sits at the same height whatever the blade and the disc measure.
TH_P    = 3.5;                   // pitch
TH_R    = [BORE_R, BORE_R + 1.3];   // the crown's thread: crest (the bore, 8.5) and root
TH_C    = 0.3;                   // clearance at crest and root, and on each flank along the axis
TH_Z    = [CROWN_TOP - 9, CROWN_TOP];   // the crown's threaded length
TH_REF  = CROWN_TOP;             // where the thread's helix is at 0 degrees
PLUG    = [6.2, TH_R[0] - TH_C, CROWN_TOP - 7.8];   // the cap's threaded plug: bore, outside radius, bottom
// 45 degree flanks, w1 wide (along the axis) at r1, wider towards r0. Counter-clockwise in (r, dz).
function th_prof(r0, r1, w1) = [[r0, -w1 / 2 - (r1 - r0)], [r1, -w1 / 2], [r1, w1 / 2], [r0, w1 / 2 + (r1 - r0)]];
module thread(prof, z0, z1, seg = 60) {
    n = max(2, ceil((z1 - z0) / TH_P * seg));
    sweep([for (i = [0 : n]) let(z = z0 + (z1 - z0) * i / n, a = 360 * (z - TH_REF) / TH_P)
           [for (p = prof) [p[0] * cos(a), p[0] * sin(a), z + p[1]]]]);
}

// ===================================================================== BLADE
// Natural PETG, printed upright (its foot on the bed), 5 perimeters, so the
// wall is solid. L slots at its foot take the lid's lock bars: push down,
// turn clockwise (seen from above) to the end of the slot. The cap holds the
// blade down too, so the lock has no click.
// L slots for a twist lock. pin: [width along the turn, height, centre height].
// The slot clears the pin by LOCK_C all round; its way in starts below z_edge.
module bay_slots(angles, r0, t, pin, z_edge, turn) for (a = angles) {
    w = pin[0] + 2 * LOCK_C;
    h = pin[1] + 2 * LOCK_C;
    m = asin(w / 2 / r0);                     // half the slot's width in degrees, at its inner radius
    rotate(a - turn) translate([r0, -w / 2, z_edge]) cube([t, w, pin[2] + h / 2 - z_edge]);   // way in
    rotate(a - turn - m) translate([0, 0, pin[2] - h / 2]) rotate_extrude(angle = turn + 2 * m, $fn = 360)
        translate([r0, 0]) square([t, h]);   // across
}
module blade_slots() bay_slots(BAY_A, BLADE_R[0] - 1, BLADE_R[1] - BLADE_R[0] + 2, BAY_PIN, Z_LID[1] - 1, BAY_TURN);
module blade() difference() {
    ring(BLADE_R[0], BLADE_R[1], Z_LID[1], Z_BT);
    blade_slots();
    // 0.5 mm chamfers round the foot: they take up the first layer's squash and lead the foot into its gap
    translate([0, 0, Z_LID[1] - E]) difference() {
        cylinder(r = BLADE_R[1] + 1, h = 0.5 + E);
        translate([0, 0, -E]) cylinder(r1 = BLADE_R[1] - 0.5, r2 = BLADE_R[1] + E, h = 0.5 + 3 * E);
    }
    translate([0, 0, Z_LID[1] - E]) cylinder(r1 = BLADE_R[0] + 0.5, r2 = BLADE_R[0] - E, h = 0.5 + 2 * E);
}

// ===================================================================== DISC
// Drops in between the blade and the cap. Its underside has a groove that
// the blade's top edge sits in; the cap's wall stops just above its rim,
// round the raised middle. Printed bottom down.
//   divider: black PETG, closed round the crown: the blade and the cap each
//            keep their own colour.
//   ring:    natural PETG, open in the middle: the colours blend.
module disc(open = false) difference() {
    union() {
        ring(open ? RING_R : DISC_R[0], DISC_R[2], DISC_Z[0], DISC_Z[2]);
        ring(open ? RING_R : DISC_R[0], DISC_R[1], DISC_Z[0], DISC_Z[1]);
    }
    ring(DISC_G[0], DISC_G[1], DISC_Z[0] - 1, Z_BT);                                   // groove for the blade
}
module divider() disc(false);
module open_ring() disc(true);

// ===================================================================== CAP
// Natural PETG, printed upside down (top on the bed), 5 perimeters, solid.
// A threaded plug under its top screws into the crown: turn it clockwise
// until its top meets the crown's, hand tight. Its wall stops CAP_GAP above
// the disc's rim, so the blade and the disc can't hold it off the crown.
CAP_GAP = 0.5;
module cap() difference() {
    union() {
        ring(CAP_R - CAP_W, CAP_R, DISC_Z[2] + CAP_GAP, Z_TOP - 1);
        translate([0, 0, Z_TOP - CAP_W]) cylinder(r = CAP_R, h = CAP_W - 1 + E);
        translate([0, 0, Z_TOP - 1]) cylinder(r1 = CAP_R, r2 = CAP_R - 1, h = 1);   // chamfered top edge
        ring(PLUG[0], PLUG[1], PLUG[2], Z_TOP - CAP_W + E);                         // threaded plug
        intersection() {                                                            // its thread, which starts at 45 degrees
            thread(th_prof(PLUG[1] - 0.2, TH_R[1] - TH_C, 0.3), PLUG[2] - TH_P, Z_TOP - CAP_W);
            translate([0, 0, PLUG[2]]) cylinder(r1 = PLUG[1], r2 = PLUG[1] + 20, h = 20);
        }
    }
    v_mark(1);
    translate([0, 0, DISC_Z[2] + CAP_GAP - E]) difference() {                       // small chamfer at the bottom edge
        cylinder(r = CAP_R + 1, h = 0.5);
        translate([0, 0, -E]) cylinder(r1 = CAP_R - 0.5, r2 = CAP_R, h = 0.5 + 2 * E);
    }
    translate([0, 0, PLUG[2] - E]) difference() {                                   // the plug's bottom edge chamfered
        cylinder(r = PLUG[1] + 1, h = 0.6);
        translate([0, 0, -E]) cylinder(r1 = PLUG[1] - 0.6, r2 = PLUG[1], h = 0.6 + 2 * E);
    }
}
V_SCALE = 0.85;
module v_mark(extra = 0) translate([0, 0, Z_TOP - 0.8]) linear_extrude(0.8 + extra) scale(V_SCALE) v_glyph();   // V engraved 0.8 mm

// ===================================================================== BOUGHT PARTS (ghosts)
module bank() ccube(BANK, Z_BANK[0]);
module plug() {
    translate([PLUG_AX, 0, 0]) ccube(PLUG_A, Z_BANK[0] - PLUG_A[2]);
    translate([PLUG_CX, 0, 0]) ccube(PLUG_C, Z_BANK[0] - PLUG_C[2]);
}
module board() {
    box(-BOARD[0] / 2, BOARD[0] / 2, BY[0], BY[1], BZ[0], BZ[1]);
    box(-BOARD[0] / 2 + SEAT_L + 0.5, BOARD[0] / 2 - SEAT_L - 0.5, BY[1] - BOARD_H, BY[0], BZ[0] + SEAT_L + 0.5, BZ[1] - SEAT_L - 0.5);   // parts, clear of the corners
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

CHAN_Z = [240, 270] + [UP, UP];
module channel_test() intersection() { core(); translate([0, 0, CHAN_Z[0]]) cylinder(r = 30, h = CHAN_Z[1] - CHAN_Z[0]); }   // 30 mm of the core: the channel
// a 40 mm ring of the blade: stand it over channel_test to see the glow; three tabs centre it
module glow_test() {
    ring(BLADE_R[0], BLADE_R[1], 0, 40);
    for (a = [0, 120, 240]) rotate(a) translate([COL_R + 1.2, -2, 0]) cube([BLADE_R[0] - COL_R - 1.2 + 0.5, 4, 2]);
}
module lock_test() {   // the collar, and the bottom 20 mm of the blade: try the twist lock first
    drop(Z_LID[0]) intersection() { lid(); cylinder(r = COLLAR[1] + 0.5, h = COLLAR[3] + 1); }
    translate([85, 0, 0]) drop(Z_LID[1]) intersection() { blade(); translate([0, 0, Z_LID[1]]) cylinder(r = 34, h = 20); }
}
module cap_test() {    // the top 12 mm of the crown, and the middle of the cap: try the thread
    flip(CROWN_TOP) intersection() { crown(); translate([0, 0, CROWN_TOP - 12]) cylinder(r = 20, h = 13); }
    translate([45, 0, 0]) flip(Z_TOP) intersection() { cap(); cylinder(r = 17, h = 1000); }
}

module printable(p) {
    if (p == "hilt")  pose(Z_JOINT) hilt();
    if (p == "dish")  pose(PL_Z[0]) dish();
    if (p == "lid")   pose(Z_LID[0]) lid();
    if (p == "core")  pose(Z_LID[0]) core();
    if (p == "crown") { if (print_orient) flip(CROWN_TOP) crown(); else crown(); }
    if (p == "blade") pose(Z_LID[1]) blade();
    if (p == "cap")   { if (print_orient) flip(Z_TOP) cap(); else cap(); }
    if (p == "divider") pose(DISC_Z[0]) divider();
    if (p == "ring")  pose(DISC_Z[0]) open_ring();
    if (p == "foot")  foot();
    if (p == "channel_test") pose(CHAN_Z[0]) channel_test();
    if (p == "glow_test") glow_test();
    if (p == "lock_test") lock_test();
    if (p == "cap_test")  cap_test();
}

// ===================================================================== select
if (part == "assembly") {
    hilt(); dish(); lid(); core(); crown(); blade(); divider(); cap(); foot();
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
if (part == "info") echo(str("spiral: ", HEL_N, " turns; pitch ", (HEL_Z[1] - HEL_Z[0]) / HEL_N, " mm; LEDs per turn ",
                             144 / (HEL_N * U_END), "; strip ends at ", A_END % 360, " deg, z ", hel(U_END)[1],
                             "; LED 0 z ", led_z(0), ", LED 128 z ", led_z(128), ", LEDs 129/130 z ", led_z(129), "/", led_z(130),
                             ", LED 131 z ", led_z(131), ", LED 143 z ", led_z(143), "; LED tops r ", HEL_R + STRIP[1] + STRIP[2],
                             ", blade inside r ", BLADE_R[0], "; crown top ", CROWN_TOP, "; cap thread ", TH_Z));
