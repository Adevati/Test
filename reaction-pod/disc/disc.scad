// =====================================================================
//  DISC TARGETS  -  concept mock-ups, a stronger alternative to the light stick
//  Parametric OpenSCAD model. Units: millimetres. OpenSCAD 2021.01+
//
//  The same electronics as Light Stick v3 (one uncut 1 m strip of 144 LEDs,
//  INIU P50 bank, Mini Sparkle Motion, LSM6DSOX, switch cable, USB-C socket),
//  packed flat into a disc instead of a tall stick. No part is a lever.
//
//  HALO DISC  (halo_*)   200 mm across, 54 mm thick
//    The strip winds twice round a black core wall, LEDs facing out. A
//    natural-PETG rim 16 mm in front of them glows all the way round: on the
//    edge and on a ring on each face. A black front plate with the V, a black
//    back shell with the controls in its middle, a bail on top to hang it.
//  SPRING BASE  (base_*)
//    Staked to the ground. The halo disc hooks onto its hinge rod at the near
//    edge and a TPU spring loop props it up at 20 degrees, facing the kid.
//    Slap it flat onto the bumpers and it springs back up.
//  BIG HOOP  (hoop_*)   361 mm across, 42 mm thick
//    One flat turn of strip round a ring 1020 mm long; the electronics and
//    the controls sit in a hub in the middle, on three spokes.
//
//  Every part is modelled in its own frame: the disc's axis is Z, its front
//  faces +Z, z = 0 is its mid-plane, and +Y is up when it hangs. The base
//  is in ground coordinates: Z up, ground at Z = 0, the kid stands at -Y.
//  This is a mock-up: no screw holes, strip channels or print splits yet.
// =====================================================================

use <../cad/pod.scad>       // v_glyph()
use <../stick/stick.scad>   // rig_carabiner(), yz_band()

part = "halo_rim";

$fa = 2;
$fs = 0.5;
E = 0.01;

module ccube(s, z0) translate([-s[0]/2, -s[1]/2, z0]) cube(s);
module box(x0, x1, y0, y1, z0, z1) translate([min(x0, x1), min(y0, y1), min(z0, z1)])
    cube([abs(x1 - x0), abs(y1 - y0), abs(z1 - z0)]);
module ring(r1, r2, z0, z1) translate([0, 0, z0]) difference() {
    cylinder(r = r2, h = z1 - z0);
    translate([0, 0, -1]) cylinder(r = r1, h = z1 - z0 + 2);
}
function polar(r, a) = [r * cos(a), r * sin(a)];
function rev(l) = [for (i = [len(l) - 1 : -1 : 0]) l[i]];

// ---------------------------------------------------------------- bought parts (as Light Stick v3)
BANK   = [84, 53.2, 26];     // INIU P50, lying flat: length (x), width (y), thickness (z); ports on the -x end
PLUG_A = [32, 20, 11.5];     // USB-A plug of the switch cable, in the bank's USB-A port
PLUG_C = [26, 12, 7];        // USB-C plug of the charging socket's cable
BOARD  = [32.3, 19.7, 1.6];  // Mini Sparkle Motion 6314, lying flat
BOARD_H = 12.4;
IMU    = [26, 17.8, 1.6];    // LSM6DSOX 4438
IMU_H  = 4.6;
SWBOX  = [36, 12, 14];       // switch box, button up
JOINT  = [46, 9, 17];        // USB-A socket and USB-C plug, lying flat
STRIP  = [12, 0.5, 1.6];     // width, board + tape, LED height
STRIP_L = 1000;
LED_P  = 1000 / 144;         // 6.944 mm
V_SCALE = 1.5;

// ===================================================================== HALO DISC
H_WALL  = [77.5, 80];        // core wall: the strip's back sits on r 80
H_HEL_L = 1020;              // spiral length: the strip and 20 mm to spare
H_Z     = [-14, 14];         // strip centre line, start and end: 2 turns, 14 mm apart
H_A0    = 270;               // start: 6 o'clock, at the back; it winds clockwise seen from the front
H_N     = sqrt(H_HEL_L * H_HEL_L - pow(H_Z[1] - H_Z[0], 2)) / (2 * PI * (H_WALL[1] + 0.25));
function hhel(u) = [H_A0 - 360 * H_N * u, H_Z[0] + (H_Z[1] - H_Z[0]) * u];
// Rim, natural PETG, 2.2 mm (5 perimeters). Light side and outside, (r, z).
// The band is 16 mm in front of the LED tops (r 82.1); every face slopes at
// 45 degrees, so it prints in two halves, split at z = 0, with no support.
H_RIM_IN  = [[80.5, 22], [87, 22], [98, 11], [98, -11], [87, -22], [80.5, -22]];
H_RIM_OUT = [[80.5, 24.2], [87.91, 24.2], [100.2, 11.91], [100.2, -11.91], [87.91, -24.2], [80.5, -24.2]];
H_PLATE = [88, 3];           // front and back plates: radius, thickness
H_FACE  = 24.2;              // the plates sit on the rim's lips, outside them
H_BOSS  = [74.5, 8, [30 : 60 : 330]];   // screw bosses for the front plate: r, d, angles
H_DECK  = [-4, -2];          // deck the bank lies on: the controls bay is behind it
H_HOOK  = [45, -66, -35, 3.2];          // hinge hooks for the spring base: x, y, z of the rod, rod radius
H_EYE   = [117, 6];          // bail eye: centre y, hole radius
H_SOCK  = [0, -24];          // USB-C panel socket (Adafruit 4218), in the back plate
H_SW    = [0, 22];           // switch box, its button through the back plate

module halo_rim() rotate_extrude($fn = 360) polygon(concat(H_RIM_OUT, rev(H_RIM_IN)));
module plate_disc(z0, z1) translate([0, 0, z0]) hull() {
    cylinder(r = H_PLATE[0] - 1, h = z1 - z0);
    translate([0, 0, z0 < 0 ? 1 : 0]) cylinder(r = H_PLATE[0], h = z1 - z0 - 1);
}
module halo_front() plate_disc(H_FACE, H_FACE + H_PLATE[1]);
module halo_v() translate([0, 0, H_FACE + H_PLATE[1] - E]) linear_extrude(1) scale(V_SCALE) v_glyph();
module halo_back() difference() {
    union() {
        plate_disc(-H_FACE - H_PLATE[1], -H_FACE);
        ring(H_WALL[0], H_WALL[1], -H_FACE - E, H_FACE);
        for (a = H_BOSS[2]) translate(concat(polar(H_BOSS[0], a), [-H_FACE - E])) cylinder(d = H_BOSS[1], h = 2 * H_FACE);
    }
    translate([H_SOCK[0], H_SOCK[1], -40]) cylinder(d = 22.2, h = 20);                 // socket hole
    translate([H_SW[0], H_SW[1], -30]) ccube([12, 8, 10], 0);                          // switch window
    rotate(H_A0) translate([H_WALL[0] - 1, -6, H_Z[0] - 6]) cube([4, 12, 12]);         // strip's wires in
}
// hinge hooks: a C round the base's rod, open to the front (-y) so the disc lifts off.
// Two small parts, screwed to the back plate (printed on their sides).
module halo_hooks() for (s = [-1, 1]) hook(s * H_HOOK[0]);
module hook(x) translate([x, 0, 0]) difference() {
    hull() {
        translate([-5, H_HOOK[1] - 9, -H_FACE - H_PLATE[1] - 1]) cube([10, 18, 1]);
        translate([-5, H_HOOK[1], H_HOOK[2]]) rotate([0, 90, 0]) cylinder(r = 7, h = 10);
    }
    translate([-6, H_HOOK[1], H_HOOK[2]]) rotate([0, 90, 0]) cylinder(r = H_HOOK[3] + 0.3, h = 12);
    translate([-6, H_HOOK[1] - 12, H_HOOK[2] - 2.6]) cube([12, 12, 5.2]);
}
module halo_deck() difference() {
    translate([0, 0, H_DECK[0]]) cylinder(r = H_WALL[0] - 0.4, h = H_DECK[1] - H_DECK[0]);
    for (a = H_BOSS[2]) translate(concat(polar(H_BOSS[0], a), [-10])) cylinder(d = H_BOSS[1] + 0.8, h = 20);
    box(-72, -48, -26, 26, -10, 10);          // the cables pass down beside the plugs
}
// bail: a black clip over the rim at 12 o'clock, with the eye for the carabiner
module halo_bail() {
    rotate(90 - 11) rotate_extrude(angle = 22, $fn = 360) difference() {
        intersection() { offset(delta = 3) polygon(H_RIM_OUT); translate([H_PLATE[0] + 0.6, -40]) square([30, 80]); }
        offset(delta = 0.1) polygon(H_RIM_OUT);
    }
    difference() {
        hull() { box(-14, 14, 101, 104, -5, 5); translate([0, H_EYE[0], -5]) cylinder(r = 14, h = 10); }
        translate([0, H_EYE[0], -6]) cylinder(r = H_EYE[1], h = 12);
    }
}
// the strip: two turns on the core wall, LEDs facing out (for the mass and the clash check)
module halo_strip() let(n = 720) for (i = [0 : n - 1]) let(u0 = i / n * STRIP_L / H_HEL_L, u1 = (i + 1) / n * STRIP_L / H_HEL_L)
    hull() for (u = [u0, u1]) let(a = hhel(u)[0], z = hhel(u)[1])
        rotate(a) translate([H_WALL[1] + 0.05, -0.01, z - STRIP[0] / 2]) cube([STRIP[1] - 0.05, 0.02, STRIP[0]]);
// electronics: the bank in front of the deck, everything else in the bay behind it
module halo_bank() box(-24, 60, -BANK[1] / 2, BANK[1] / 2, H_DECK[1], H_DECK[1] + BANK[2]);
module halo_plug() {
    box(-24 - PLUG_A[0], -24, -18, 2, 5.25, 16.75);
    box(-24 - PLUG_C[0], -24, 6, 18, 7.5, 14.5);
}
module halo_board() {
    box(20, 20 + BOARD[0], -50, -50 + BOARD[1], -21, -21 + BOARD[2]);
    box(24, 48, -48, -32, -21, -21 + BOARD_H);
}
module halo_imu() { box(-55, -29, 28, 45.8, -H_FACE, -H_FACE + IMU[2]); box(-54, -30, 30, 43.8, -H_FACE, -H_FACE + IMU_H); }
module halo_switch() translate([H_SW[0], H_SW[1], -H_FACE]) ccube(SWBOX, 0);
module halo_joint() box(-30, 16, -56.5, -47.5, -H_FACE, -H_FACE + JOINT[1]);
module halo_socket() translate([H_SOCK[0], H_SOCK[1], 0]) {
    translate([0, 0, -H_FACE - H_PLATE[1] - 2.5]) cylinder(d = 27, h = 2.5);
    translate([0, 0, -H_FACE]) cylinder(d = 29.5, h = 3, $fn = 6);
    translate([0, 0, -H_FACE + 3]) cylinder(d = 20, h = 13);
}

// ===================================================================== SPRING BASE (ground coordinates)
B_PIVOT = [-66, 9.2];        // the rod: y, z. The disc's hooks sit on it
B_FLAT  = 44.2;              // the disc's mid-plane when it is slapped flat: its back on the 12 mm bumpers
B_TILT  = 20;                // resting tilt
B_T     = 5;                 // base plate
B_BUMP  = [[0, 60], [55, 25], [-55, 25]];
B_SPRING = [-15, 30, 3];     // spring loop: y, width (x), wall
B_STAPLE = [[90, 92], [210, 92], [330, 92]];   // angle, radius
// The disc's pose on the base: tilt t degrees about the rod
module on_base(t = B_TILT) translate([0, B_PIVOT[0], B_PIVOT[1]]) rotate([t, 0, 0])
    translate([0, -B_PIVOT[0], B_FLAT - B_PIVOT[1]]) children();
module base_plate() difference() {
    union() {
        ring(78, 100, 0, B_T);
        box(-20, 20, -96, 96, 0, B_T);                            // spine
        box(-68, 68, B_PIVOT[0] - 10, B_PIVOT[0] + 10, 0, B_T);   // hinge bar
        box(-55, 55, 15, 35, 0, B_T);                             // bumper bar
        for (s = [-1, 1]) {                                       // clevises: two each side of the hooks
            for (x = [36, 54]) translate([s * x - 3, B_PIVOT[0] - 8, 0]) cube([6, 16, B_T]);
            for (x = [36, 54]) translate([s * x - 3, B_PIVOT[0], 0]) hull() {
                translate([0, -8, 0]) cube([6, 16, 1]);
                translate([0, 0, B_PIVOT[1]]) rotate([0, 90, 0]) cylinder(r = 6.5, h = 6);
            }
        }
        translate([0, B_SPRING[0], 0]) ccube([B_SPRING[1] + 8, 52, B_T + 2], 0);   // spring seat
    }
    translate([-80, B_PIVOT[0], B_PIVOT[1]]) rotate([0, 90, 0]) cylinder(r = H_HOOK[3] + 0.2, h = 160);
    for (s = [-1, 1]) translate([s * H_HOOK[0] - 5.6, B_PIVOT[0] - 14, -1]) cube([11.2, 30, 30]);   // room for the disc's hooks
    translate([0, B_SPRING[0], B_T]) ccube([B_SPRING[1] + 0.6, 46, 5], 0);
    for (s = B_STAPLE) rotate(s[0]) translate([s[1], 0, -1]) for (y = [-1, 1]) translate([0, y * 12.7, 0]) cylinder(d = 3.6, h = 10);
}
module base_rod() translate([-66, B_PIVOT[0], B_PIVOT[1]]) rotate([0, 90, 0]) cylinder(r = H_HOOK[3], h = 132);   // M6 x 130 bolt
module base_bumpers() for (p = B_BUMP) translate([p[0], p[1], B_T]) cylinder(d = 22, h = B_FLAT - H_FACE - H_PLATE[1] - B_T);
// TPU loop, squashed from its resting height (h) to the bumpers' height when the disc is slapped flat
B_SPRING_H = 29;
module base_spring(h = B_SPRING_H) translate([-B_SPRING[1] / 2, B_SPRING[0], B_T]) rotate([0, 90, 0])
    linear_extrude(B_SPRING[1]) translate([-h / 2, 0]) difference() {
        scale([h / 2, 22]) circle(r = 1, $fn = 96);
        scale([h / 2 - B_SPRING[2], 22 - B_SPRING[2]]) circle(r = 1, $fn = 96);
    }
module base_staples() for (s = B_STAPLE) rotate(s[0]) translate([s[1], 0, 0]) {
    translate([-1.5, -14.2, B_T]) cube([3, 28.4, 3]);
    for (y = [-1, 1]) translate([0, y * 12.7, -150]) cylinder(d = 3, h = 150 + B_T + 1.5);
}

// ===================================================================== BIG HOOP
C_R     = H_HEL_L / (2 * PI) - 0.25;   // 162.1: the strip's back, on the core ring; one flat turn, a 20 mm gap
C_GAP_A = 210;               // the gap, where the wires go down the spoke
C_IN    = [[162.6, 16.5], [167, 16.5], [178.5, 5], [178.5, -5], [167, -16.5], [162.6, -16.5]];
C_OUT   = [[162.6, 18.7], [167.91, 18.7], [180.7, 5.91], [180.7, -5.91], [167.91, -18.7], [162.6, -18.7]];
C_CORE  = [159.7, 152, 170, 2.4];      // core ring: web inner r, flange inner r, flange outer r, thickness
C_HUB   = [72, 75, 18.7, 3];           // hub: inner r, outer r, half thickness, plate
C_SPOKE = [[90, 210, 330], 22, 13];    // angles, width, half thickness
C_EYE   = [197, 6];
module hoop_rim() rotate_extrude($fn = 720) polygon(concat(C_OUT, rev(C_IN)));
module hoop_core() {
    ring(C_CORE[0], C_R, -18.7, 18.7);
    for (s = [-1, 1]) ring(C_CORE[1], C_CORE[2], s > 0 ? 18.7 : -18.7 - C_CORE[3], s > 0 ? 18.7 + C_CORE[3] : -18.7);
}
module hoop_front() translate([0, 0, C_HUB[2] - C_HUB[3]]) hull() {
    cylinder(r = C_HUB[1], h = C_HUB[3] - 1);
    cylinder(r = C_HUB[1] - 1, h = C_HUB[3]);
}
module hoop_v() translate([0, 0, C_HUB[2] - E]) linear_extrude(1) scale(1.25) v_glyph();
C_SOCK = [-28, -42];
C_SW   = [0, 42];
module hoop_back() difference() {
    union() {
        translate([0, 0, -C_HUB[2]]) hull() {
            cylinder(r = C_HUB[1] - 1, h = C_HUB[3]);
            translate([0, 0, 1]) cylinder(r = C_HUB[1], h = C_HUB[3] - 1);
        }
        ring(C_HUB[0], C_HUB[1], -C_HUB[2] + 1, C_HUB[2] - C_HUB[3]);
    }
    translate([C_SOCK[0], C_SOCK[1], -30]) cylinder(d = 22.2, h = 20);
    translate([C_SW[0], C_SW[1], -30]) ccube([12, 8, 20], 0);
}
module hoop_spokes() for (a = C_SPOKE[0]) rotate(a) difference() {
    translate([C_HUB[1] - 2, -C_SPOKE[1] / 2, -C_SPOKE[2]]) cube([C_CORE[0] - C_HUB[1] + 3, C_SPOKE[1], 2 * C_SPOKE[2]]);
    translate([C_HUB[1] - 3, -C_SPOKE[1] / 2 + 2.4, -C_SPOKE[2] + 2.4]) cube([C_CORE[0] - C_HUB[1] + 5, C_SPOKE[1] - 4.8, 2 * C_SPOKE[2] - 4.8]);
}
module hoop_bail() {
    rotate(90 - 7) rotate_extrude(angle = 14, $fn = 720) difference() {
        intersection() { offset(delta = 3) polygon(C_OUT); translate([C_CORE[2] + 0.6, -40]) square([30, 80]); }
        offset(delta = 0.1) polygon(C_OUT);
    }
    difference() {
        hull() { box(-14, 14, 181, 184, -5, 5); translate([0, C_EYE[0], -5]) cylinder(r = 14, h = 10); }
        translate([0, C_EYE[0], -6]) cylinder(r = C_EYE[1], h = 12);
    }
}
module hoop_strip() let(n = 360, a0 = C_GAP_A - 10 / (C_R + 0.25) * 180 / PI)
    for (i = [0 : n - 1]) let(s0 = i / n * STRIP_L, s1 = (i + 1) / n * STRIP_L)
        hull() for (s = [s0, s1]) rotate(a0 - s / (C_R + 0.25) * 180 / PI)
            translate([C_R + 0.05, -0.01, -STRIP[0] / 2]) cube([STRIP[1] - 0.05, 0.02, STRIP[0]]);
module hoop_bank() box(-26, 58, -BANK[1] / 2, BANK[1] / 2, -C_HUB[2] + C_HUB[3], -C_HUB[2] + C_HUB[3] + BANK[2]);
module hoop_plug() let(z = -C_HUB[2] + C_HUB[3] + BANK[2] / 2) {
    box(-26 - PLUG_A[0], -26, -18, 2, z - PLUG_A[2] / 2, z + PLUG_A[2] / 2);
    box(-26 - PLUG_C[0], -26, 6, 18, z - PLUG_C[2] / 2, z + PLUG_C[2] / 2);
}
module hoop_board() let(z = -13) { box(20, 20 + BOARD[0], 28, 28 + BOARD[1], z, z + BOARD[2]); box(24, 48, 30, 46, z, z + BOARD_H); }
module hoop_imu() let(z = -C_HUB[2] + C_HUB[3]) { box(-50, -24, 28, 45.8, z, z + IMU[2]); box(-49, -25, 30, 43.8, z, z + IMU_H); }
module hoop_switch() translate([C_SW[0], C_SW[1], -C_HUB[2] + C_HUB[3]]) ccube(SWBOX, 0);
module hoop_joint() box(-8, 38, -56, -47, -C_HUB[2] + C_HUB[3], -C_HUB[2] + C_HUB[3] + JOINT[1]);
module hoop_socket() translate([C_SOCK[0], C_SOCK[1], 0]) {
    translate([0, 0, -C_HUB[2] - 2.5]) cylinder(d = 27, h = 2.5);
    translate([0, 0, -C_HUB[2] + C_HUB[3]]) cylinder(d = 29.5, h = 3, $fn = 6);
    translate([0, 0, -C_HUB[2] + C_HUB[3] + 3]) cylinder(d = 20, h = 13);
}

// ===================================================================== RIG (bar coordinates, as the v2 stick)
BAR_R = 20.32;
module rig_loop() yz_band() hull() { circle(r = BAR_R + 0.1); translate([0, -74.6]) circle(r = 2.6); }

// ===================================================================== dispatch
if (part == "halo_rim")     halo_rim();
if (part == "halo_front")   halo_front();
if (part == "halo_v")       halo_v();
if (part == "halo_back")    halo_back();
if (part == "halo_deck")    halo_deck();
if (part == "halo_bail")    halo_bail();
if (part == "halo_hooks")   halo_hooks();
if (part == "halo_strip")   halo_strip();
if (part == "halo_bank")    halo_bank();
if (part == "halo_plug")    halo_plug();
if (part == "halo_board")   halo_board();
if (part == "halo_imu")     halo_imu();
if (part == "halo_switch")  halo_switch();
if (part == "halo_joint")   halo_joint();
if (part == "halo_socket")  halo_socket();
if (part == "base_plate")   base_plate();
if (part == "base_rod")     base_rod();
if (part == "base_bumpers") base_bumpers();
if (part == "base_spring")  base_spring();
if (part == "base_staples") base_staples();
if (part == "hoop_rim")     hoop_rim();
if (part == "hoop_core")    hoop_core();
if (part == "hoop_front")   hoop_front();
if (part == "hoop_v")       hoop_v();
if (part == "hoop_back")    hoop_back();
if (part == "hoop_spokes")  hoop_spokes();
if (part == "hoop_bail")    hoop_bail();
if (part == "hoop_strip")   hoop_strip();
if (part == "hoop_bank")    hoop_bank();
if (part == "hoop_plug")    hoop_plug();
if (part == "hoop_board")   hoop_board();
if (part == "hoop_imu")     hoop_imu();
if (part == "hoop_switch")  hoop_switch();
if (part == "hoop_joint")   hoop_joint();
if (part == "hoop_socket")  hoop_socket();
if (part == "rig_loop")     rig_loop();
if (part == "rig_carabiner") rig_carabiner();
// the halo on its base, tilted, for a quick look in OpenSCAD
if (part == "pad_assembly") {
    base_plate(); base_rod(); base_bumpers(); base_spring();
    on_base() { halo_rim(); halo_front(); halo_back(); halo_bail(); halo_hooks(); }
}
if (part == "info") echo(str("halo: ", H_N, " turns; spring rest height check below"));
