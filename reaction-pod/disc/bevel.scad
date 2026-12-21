// =====================================================================
//  BEVEL HALO  -  an 8.5 in black striker with a glowing halo round it. Build version.
//  Parametric OpenSCAD model. Units: millimetres. OpenSCAD 2021.01+
//
//  Printed parts for one ring (nothing glued, no paper, nothing to cut):
//    - the base (black): one print, back down. The carrier wall in the middle carries the strip (two level
//      turns, LEDs facing out) and, at its top, a 45 degree seat that the bevel's hidden inner edge rests on.
//      The bay inside it holds the bank, the board and the sensor (both snap in, sized from Adafruit's own
//      PCB files), the switch box and the USB-C charging socket. 12 cross-shaped tie anchors on the floor let
//      every cable be zip-tied near its plug. 4 holes in the back take the feet.
//    - the diffuser, either one: natural PETG (3 lugs, drop on and twist 30 degrees, like a jar lid) or
//      translucent TPU (a lip all round that snaps over the base's rim). One piece each, so no seams in the light.
//    - the striker (black): 173 mm across, ribbed underneath so it doesn't flex, 4 M3 x 10 screws.
//      Its 2 keys sit in notches in the diffuser's hidden edge, so a PETG diffuser can't untwist.
//    - 4 feet (TPU): squashy pads that push into the back, so a slap moves the ring a few mm even on a
//      hard floor. That movement is what the motion sensor feels.
//    - the switch clamp (any colour): a small bar and 2 M3 x 10 screws that hold the switch box face down
//      over a hole in the floor. Reprint it to suit your switch box; the base doesn't change.
//  The light goes straight from the LEDs to the diffuser: no light box, no reflector. The strip's two turns
//  are level, not a spiral: at 12 o'clock it climbs one row. The bevel has a raised band (2.4 mm, the
//  rest 1.2 mm) that evens the glow across its width (light model: within about +-9 %).
//
//  bv_*   in the ring's frame: axis Z, face along +Z, z = 0 the base's top round the carrier,
//         +Y is 12 o'clock (the hanging eye). The back is at z = -20, the feet below it.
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
module rbox(w, h, r, z0, z1) translate([0, 0, z0]) linear_extrude(z1 - z0)     // a rounded rectangle, centred
    offset(r = r) square([w - 2 * r, h - 2 * r], center = true);
function polar(r, a) = [r * cos(a), r * sin(a)];

// ---------------------------------------------------------------- bought parts
BANK   = [84, 53.2, 26];     // INIU P50, lying flat; its ports on the -x end
PLUG_A = [32, 20, 11.5];     // the switch cable's USB-A plug, in the bank
PLUG_C = [26, 12, 7];        // the charging socket's USB-C plug, in the bank (30 mm long, 4 mm of it in the port)
SWBOX  = [51, 19, 17];       // the switch box: length, width, and its height lying button down (17, measured). Its button faces the back.
SW_HOLE = [30, 12];          // the hole in the floor that you press the button through
STRIP_W = 12;
LED_PITCH = 1000 / 144;
// Adafruit Mini Sparkle Motion (6314 = 6160 with its terminal block), from Adafruit's PCB file:
// 30.48 x 19.75, 2.54 corners, 2.5 mm holes; the ESP32 module on the underside (2.4 thick)
MSM    = [30.48, 19.7485, 1.6];
MSM_H  = [[2.54, 2.54], [27.94, 2.667], [2.54, 17.145], [27.94, 17.0815]];
// Adafruit LSM6DSOX (4438): 25.4 x 17.78, 2.54 corners, 2 holes along one long edge, a STEMMA QT socket each end
IMU    = [25.4, 17.78, 1.6];
IMU_H  = [[2.54, 15.24], [22.86, 15.24]];

// ---------------------------------------------------------------- the halo
R_OUT  = 107.5;              // the diffuser's outside: 215 mm across (8.5 in)
R_WI   = 105.9;              // its vertical wall's inside (1.6 mm)
Z_DB   = -6;                 // its bottom edge, on the base's ledge
Z_KN   = 12;                 // the wall's top outside: the bevel starts here
C_OUT  = R_OUT + Z_KN;       // the bevel's outside: r + z = 119.5 (45 degrees)...
C_BAND = C_OUT + 1.2 * sqrt(2);   // ...raised 1.2 mm between these radii...
BAND   = [89, 99];
C_IN   = C_OUT - 1.2 * sqrt(2);   // ...and its inside: r + z = 117.8
R_BI   = 83;                 // the bevel's inner edge, hidden under the striker; it rests on the carrier's seat
R_CS   = 81.45;              // the carrier's outside: the strip's back. 2 turns of 513 mm
R_CI   = 79.05;              // the carrier's inside
ROWS   = [3, 16];            // the strip's two turns: their bottom edges
JOG    = [74, 98];           // the climb from the bottom turn to the top one (12 o'clock); the strip starts at 98
TAIL_A = 79;                 // the slot for the strip's far end, just past where the top turn ends (74)
LEDGE  = 1.2;                // the ledge under the bottom turn: how far it sticks out
// the slots the strip's plugs go through, into the bay: 12 wide and 11.6 / 12 tall (8 tall was too small for the JST
// SM plugs). The input's sits on the ledge, under the climb. The far end's sits above the climb, where the top
// turn has ended, and notches the seat's underside locally: the face the bevel rests on stays whole
SLOT_W = 12;
SLOT_IN   = [ROWS[0] - 0.2, ROWS[0] - 0.2 + 11.6];
TAIL_Z0   = ROWS[0] + STRIP_W + (TAIL_A + SLOT_W / 2 / R_CI * 180 / PI - JOG[0]) / (JOG[1] - JOG[0]) * (ROWS[1] - ROWS[0]) + 0.4;
SLOT_TAIL = [TAIL_Z0, TAIL_Z0 + 12];
Z_CT   = C_OUT - R_BI + 0.3; // the carrier's top = the striker's underside: 36.8
SEAT   = [ROWS[1] + STRIP_W + 0.4, 0.2];  // the seat: its underside starts just above the strip; its gap under the bevel
R_ST   = 86.5;               // the striker: 173 mm across; it covers the bevel's inner 3.5 mm
ST_T   = 5;
RIB    = [12, 1.8];          // the striker's ribs: depth, thickness
BOSS   = [75.5, 8, [45 : 90 : 315]];   // the striker's 4 screws (M3 x 10): r, boss diameter, angles
KEY    = [0, 180];           // the striker's keys, in notches in the diffuser's inner edge
// the base: a black cup under the halo; the diffuser fits on its rim
Z_BK   = -20;                // its back
R_BK   = 95.5;               // the back's edge; the side runs up at 45 degrees to the ledge
Z_FL   = -17.6;              // the bay's floor, inside the carrier (2.4 mm thick)
R_RIM  = 105.6;              // the rim inside the diffuser's wall, with the groove under it
RIM_CH = 0.8;                // its top outer edge, chamfered so the TPU lip rides over
LUG    = [103.3, 14, [30, 150, 270]];  // the PETG diffuser's lugs: tip r, width (deg), angles once twisted shut
LIP_R  = 104;                // the TPU diffuser's lip: its inside (1.6 mm smaller than the rim)
TWIST  = 30;
EYE    = [121, 6.5];         // the hanging eye at 12 o'clock: centre y, hole radius
Z_EYE  = -13;                // top of the eye tab: 7 mm thick, to fit inside a carabiner
// the feet: TPU pads that push into holes in the back
FOOT   = [88, [45 : 90 : 315]];   // r, angles
FOOT_D = 26;                 // the pad: diameter...
FOOT_H = 12;                 // ...and height (squashy: print it with 15 % gyroid infill)
FOOT_STEM = 3.5;             // its stem's radius: 7 mm in the 8 mm neck, room for a hole that prints small
FOOT_BARB = 4.8;             // the barb's radius: 9.6 mm, so 0.8 mm of it holds behind the neck
FOOT_BORE = 2;               // the hollow core's radius, so the prongs can fold in...
FOOT_SLOT = 2;               // ...and the cross slot that cuts the barb into 4 prongs: squeezed shut, they're 7.4 mm
// the bay
BANK_P = [-26, -6];          // the bank's -x, -y corner (its ports face -x)
MSM_P  = [-27.5, -10.25];    // the board, turned 180: its USB-C faces +x, its terminal block -x (toward the strip's wires)
IMU_P  = [-10, 52];          // the sensor, at 12 o'clock above the bank
C_SW   = [-4, -47];          // the switch box's centre, face down on the floor
C_CLAMP = [[-4, -67], [-4, -27]];   // the switch clamp's 2 screws
CLAMP_B = 8;                 // the clamp's bosses: height above the floor
CLAMP_SQ = 0.3;              // the clamp's bar is drawn this much lower than the box's top, so it grips it
// the USB-C charging socket: a panel socket with an M11 x 1.0 thread, an 18 mm flange, a 14 mm nut 3 mm thick and
// a 15 cm cable to a USB-C plug. Beside the bank's ports, so that short cable reaches the bank with slack to spare.
C_SOCK = [-66, 12];
SOCK   = [11.4, 24, 3, 4];   // its hole; the pocket in the back its flange sits in (diameter, depth); the panel there
SOCK_Z = Z_BK + SOCK[2] + SOCK[3];   // the top of the socket's boss, where the nut sits: z -13
// a hole that starts in the roof of a pocket printed upside down has its edge printed in mid-air, so the
// pocket's roof is printed whole, as a thin skin you cut out after printing: the socket's hole and the clamp's
SKIN   = 0.4;
STRAP  = [40, [-9.6, 50.8]]; // the bank strap's two anchors: x, ys
// cross-shaped tie anchors on the floor, so every cable can be tied down a few cm from its plug: a tug pulls
// on the base, not the plug or the screw terminals. More than you need; pick the ones that suit your cables.
TIES   = [[-41, -2],         // the STEMMA QT cable, where it leaves the board
          [-6, -13], [20, -14], [-18, -31],   // the short USB cable from the board's USB-C to the joint
          [-48, -42], [40, -28],              // the switch box's two cords
          [-68, -14],        // the strip's pigtail, where it leaves the board's terminals
          [-64, 32],         // the switch cable's USB-A plug in the bank, and the pigtail on its way past
          [-45, 45],         // the pigtail, and the socket's spare cable
          [-30, 62],         // the pigtail's JST SM plug, near the strip's input slot
          [33, 62],          // the STEMMA QT cable at the sensor, and the strip's far-end wires
          [68, 20]];         // spare cable coiled past the bank's far end
MSM_SO = 5;                  // the board's standoffs (its ESP32 module hangs under it)
IMU_SO = 4;                  // the sensor's standoffs

function bevel_out(r) = (r >= BAND[0] && r <= BAND[1]) ? C_BAND - r : C_OUT - r;
function seat_apex() = (C_IN - SEAT[1] + R_CS - SEAT[0]) / 2;

// ===================================================================== small fittings
// a bridge a zip tie threads under: the tunnel runs along the local x axis
module tie_anchor(p, a = 0) translate([p[0], p[1], Z_FL - E]) rotate(a) difference() {
    hull() { ccube([5, 8.5, 2.4 + E], 0); ccube([5, 5, 4.2], 0); }
    translate([-3, -2.1, 0]) cube([6, 4.2, 2.4]);
}
// a cross-shaped one: two tunnels at right angles, so the tie can go either way (9 x 9, 4.4 tall).
// g grows it a little, only for the guide's picture of them
module tie_cross(p, g = 0) translate([p[0], p[1], Z_FL - E]) difference() {
    hull() { ccube([9 + 2 * g, 9 + 2 * g, 3.4 + g], 0); ccube([7 + 2 * g, 7 + 2 * g, 4.4 + g], 0); }
    for (a = [0, 90]) rotate(a) translate([-5 - g, -2.1 + g, 0]) cube([10 + 2 * g, 4.2 - 2 * g, 2.4 - g]);
}
module bv_ties() for (p = TIES) tie_cross(p, 0.15);    // (for the guide and viewer: the anchors on their own)
// a board on standoffs. Local u, v from the board's corner. holes: [u, v, pin?]. Fixed hooks on one long edge,
// snap latches on the other; tilt the board in under the hooks, press the latch edge down onto the pins.
module pcb_post(p, so) translate([p[0], p[1], 0]) {
    translate([0, 0, Z_FL - E]) cylinder(d = 4, h = so + E);
    if (p[2]) translate([0, 0, Z_FL + so - E]) cylinder(d = 2.2, h = 1.4 + E, $fn = 24);
}
module pcb_hook(u0, u1, v, dir, so, t, shelf) {      // dir: +1 if the board lies toward -v (hook on the +v edge)
    zb = Z_FL + so; zt = zb + t;
    translate([u0, 0, 0]) rotate([90, 0, 90]) linear_extrude(u1 - u0) polygon(dir > 0 ?
        [[v + 0.15, Z_FL - E], [v + 1.85, Z_FL - E], [v + 1.85, zt + 1.4], [v - 0.55, zt + 1.4], [v - 0.55, zt + 0.2],
         [v + 0.15, zt + 0.2], [v + 0.15, zb], [v - shelf, zb], [v - shelf, Z_FL - E]] :
        [[v - 0.15, Z_FL - E], [v - 1.85, Z_FL - E], [v - 1.85, zt + 1.4], [v + 0.55, zt + 1.4], [v + 0.55, zt + 0.2],
         [v - 0.15, zt + 0.2], [v - 0.15, zb], [v + shelf, zb], [v + shelf, Z_FL - E]]);
}
module pcb_latch(u0, u1, v, dir, so, t) {            // a 1 mm springy beam from the floor, a 0.5 mm lip, a 45 degree lead-in
    zt = Z_FL + so + t;
    translate([u0, 0, 0]) rotate([90, 0, 90]) linear_extrude(u1 - u0) polygon(dir > 0 ?
        [[v + 0.1, Z_FL - E], [v + 1.1, Z_FL - E], [v + 1.1, zt + 1.6], [v + 0.6, zt + 1.6], [v - 0.5, zt + 0.5],
         [v - 0.5, zt + 0.1], [v + 0.1, zt + 0.1]] :
        [[v - 0.1, Z_FL - E], [v - 1.1, Z_FL - E], [v - 1.1, zt + 1.6], [v - 0.6, zt + 1.6], [v + 0.5, zt + 0.5],
         [v + 0.5, zt + 0.1], [v - 0.1, zt + 0.1]]);
}
// the board's mount, in its own frame (u along its 30.48 edge). Pins in the two holes on the v = 0 edge.
// Hooks on the v = 19.75 edge where nothing is mounted (u 10.5 to 20.5), latches at the v = 0 corners clear of the LEDs.
module msm_mount() {
    for (h = MSM_H) pcb_post([h[0], h[1], h[1] < 5], MSM_SO);
    for (u = [[10.5, 13.5], [17.5, 20.5]]) pcb_hook(u[0], u[1], MSM[1], 1, MSM_SO, MSM[2], 0);
    for (u = [[2.5, 4.9], [25.7, 28.0]]) pcb_latch(u[0], u[1], 0, -1, MSM_SO, MSM[2]);
}
module imu_mount() {
    for (h = IMU_H) pcb_post([h[0], h[1], true], IMU_SO);
    for (u = [[6, 9], [16.4, 19.4]]) pcb_hook(u[0], u[1], 0, -1, IMU_SO, IMU[2], 1.2);
    for (u = [[5, 8], [17.4, 20.4]]) pcb_latch(u[0], u[1], IMU[1], 1, IMU_SO, IMU[2]);
}
module at_msm() translate([MSM_P[0], MSM_P[1], 0]) rotate(180) children();
module at_imu() translate([IMU_P[0], IMU_P[1], 0]) children();
// the bank's corral: 4 L-shaped posts at its corners, 20 mm tall; the striker's ribs stop it lifting out
module corral() for (sx = [0, 1], sy = [0, 1]) let(x = BANK_P[0] + sx * BANK[0], y = BANK_P[1] + sy * BANK[1],
        dx = sx ? 1 : -1, dy = sy ? 1 : -1) {
    box(x + dx * 0.5, x + dx * 2.5, y + dy * 2.5, y - dy * 8, Z_FL - E, Z_FL + 20);
    box(x + dx * 2.5, x - dx * 8, y + dy * 0.5, y + dy * 2.5, Z_FL - E, Z_FL + 20);
}

// ===================================================================== the parts
// the base: one black print, back down. Solid (sparse infill) under the halo, the bay inside the carrier.
module bv_base() difference() {
    union() {
        rotate_extrude($fn = 720) polygon([[0, Z_BK], [R_BK, Z_BK], [R_OUT, Z_BK + R_OUT - R_BK], [R_OUT, Z_DB],
            [R_RIM, Z_DB], [R_RIM, -RIM_CH], [R_RIM - RIM_CH, 0], [R_CS, 0], [R_CS, Z_CT], [R_CI, Z_CT], [R_CI, Z_FL], [0, Z_FL]]);
        // the seat: the bevel's inner edge rests on it, 0.2 mm above, so a slap on the bevel can't bend it
        rotate_extrude($fn = 720) polygon([[R_CS - E, SEAT[0]], [seat_apex(), C_IN - SEAT[1] - seat_apex()],
            [R_BI - 0.4, C_IN - SEAT[1] - R_BI + 0.4], [R_BI - 0.4, Z_CT], [R_CS - E, Z_CT]]);
        for (a = BOSS[2]) translate(concat(polar(BOSS[0], a), [Z_FL - E])) cylinder(d = BOSS[1], h = Z_CT - Z_FL + E);
        // the ledge the strip's bottom turn rests on, so it winds level
        rotate_extrude($fn = 720) polygon([[R_CS - E, -E], [R_CS + LEDGE, -E], [R_CS + LEDGE, ROWS[0] - 0.2], [R_CS - E, ROWS[0] - 0.2]]);
        translate(concat(C_SOCK, [Z_FL - E])) cylinder(d = SOCK[1] + 4, h = SOCK_Z - Z_FL + E);   // the socket's boss, over its pocket
        for (p = C_CLAMP) translate(concat(p, [Z_FL - E])) cylinder(d = 9, h = CLAMP_B + E);
        bv_eye_tab();
        corral();
        for (y = STRAP[1]) tie_anchor([STRAP[0], y], 90);
        for (p = TIES) tie_cross(p);
        at_msm() msm_mount();
        at_imu() imu_mount();
    }
    // the groove under the rim, all the way round (the TPU lip snaps into it; the PETG lugs twist along it)...
    rotate_extrude($fn = 720) polygon([[LUG[0] - 0.3, Z_DB - E], [R_OUT + 1, Z_DB - E],
        [R_OUT + 1, -3.7 + R_OUT + 1.3 - LUG[0]], [LUG[0] - 0.3, -3.7]]);
    // ...and 3 gaps in the rim where the PETG lugs drop in (shut = clockwise, from the front)
    for (a = LUG[2]) rotate(a + TWIST - LUG[1] / 2 - 2.13) rotate_extrude(angle = LUG[1] + 4.03, $fn = 720)
        translate([LUG[0] - 0.3, Z_DB - E]) square([5, -Z_DB + 1]);
    for (a = BOSS[2]) translate(concat(polar(BOSS[0], a), [Z_CT - 14])) cylinder(d = 2.5, h = 15);
    // the charging socket: its flange in a pocket in the back, flush; the thread through a 4 mm panel.
    // The hole starts above a 0.4 mm skin, so the pocket's roof bridges cleanly: cut the skin out after printing.
    translate(concat(C_SOCK, [Z_BK - 1])) cylinder(d = SOCK[1], h = SOCK[2] + 1);
    translate(concat(C_SOCK, [Z_BK + SOCK[2] + SKIN])) cylinder(d = SOCK[0], h = 30);
    // the switch: you press its button through this hole; the box lies face down over it
    translate(concat(C_SW, [0])) rbox(SW_HOLE[0], SW_HOLE[1], 3, Z_BK - 1, Z_FL + 1);
    for (p = C_CLAMP) translate(concat(p, [Z_FL])) cylinder(d = 2.5, h = CLAMP_B + 1);
    wire_slot(JOG[1], SLOT_IN);                  // the strip's input plug and wires, at its start
    wire_slot(TAIL_A, SLOT_TAIL);                // its far end's plug and spare wires
    translate([0, EYE[0], Z_BK - 1]) cylinder(r = EYE[1], h = 20);
    for (a = FOOT[1]) translate(concat(polar(FOOT[0], a), [0])) bv_foot_hole();
}
// a slot through the carrier wall (and the seat's underside), big enough for the strip's plug (JST SM)
module wire_slot(a, z) rotate(a) translate([R_CI - 1, 0, (z[0] + z[1]) / 2]) rotate([0, 90, 0])
    linear_extrude(R_BI + 0.5 - (R_CI - 1)) offset(r = 2) square([z[1] - z[0] - 4, SLOT_W - 4], center = true);
module bv_eye_tab() hull() {
    box(-9, 9, 88, 96, Z_BK, Z_EYE);
    translate([0, EYE[0], Z_BK]) cylinder(r = 13, h = Z_EYE - Z_BK);
}
// the foot's hole: an 8 mm neck, then a wider pocket the foot's barb springs out into (no overhangs: back down)
module bv_foot_hole() rotate_extrude($fn = 64) polygon([[0, Z_BK - 1], [4, Z_BK - 1], [4, Z_BK + 3], [5.5, Z_BK + 4.5],
    [5.5, Z_BK + 7], [0, Z_BK + 12.5]]);
// a foot: TPU. The pad, a stem, then a hollow barb cut into 4 prongs by a cross slot. Pushed in, the prongs fold
// together to pass the neck, then spring out in the pocket; the barb's 45 degree shoulder sits on the neck's
// chamfer. (The first foot had one 1.2 mm slit: squeezed shut it was still 10.5 mm across, so it never went in.)
// The slots and the core run 1 mm down into the pad, so the prongs bend from there. Print it pad down.
module bv_foot() difference() {
    rotate_extrude($fn = 96) polygon([[0, Z_BK - FOOT_H], [FOOT_D / 2 - 2, Z_BK - FOOT_H], [FOOT_D / 2, Z_BK - FOOT_H + 2],
        [FOOT_D / 2, Z_BK], [FOOT_STEM, Z_BK], [FOOT_STEM, Z_BK + 2.7], [FOOT_BARB, Z_BK + 2.7 + FOOT_BARB - FOOT_STEM],
        [FOOT_BARB, Z_BK + 3.3 + FOOT_BARB - FOOT_STEM], [3, Z_BK + 7.4], [0, Z_BK + 7.4]]);
    translate([0, 0, Z_BK - 1]) cylinder(r = FOOT_BORE, h = 10, $fn = 48);
    for (a = [0, 90]) rotate(a) translate([-FOOT_SLOT / 2, -8, Z_BK - 1]) cube([FOOT_SLOT, 16, 10]);
}
module bv_feet() for (a = FOOT[1]) translate(concat(polar(FOOT[0], a), [0])) bv_foot();

// the diffuser's section: the wall, then the bevel growing inward at 45 degrees to its hidden inner edge
module bv_profile() polygon([[R_OUT, Z_DB], [R_OUT, Z_KN], [BAND[1], C_OUT - BAND[1]], [BAND[1], C_BAND - BAND[1]],
    [BAND[0], C_BAND - BAND[0]], [BAND[0], C_OUT - BAND[0]], [R_BI, C_OUT - R_BI], [R_BI, C_IN - R_BI],
    [R_WI, C_IN - R_WI], [R_WI, Z_DB]]);
module bv_key_notches() for (a = KEY) rotate(a - 3.5) rotate_extrude(angle = 7, $fn = 720)
    translate([R_BI - 1, 33]) square([85.6 - R_BI + 1, 8]);
// natural PETG, one print, bottom edge down: 3 lugs inside its foot
module bv_diffuser() difference() {
  union() {
    rotate_extrude($fn = 720) bv_profile();
    for (a = LUG[2]) rotate(a - LUG[1] / 2) rotate_extrude(angle = LUG[1], $fn = 360)
        polygon([[LUG[0], Z_DB], [R_WI + E, Z_DB], [R_WI + E, -4 + R_WI - LUG[0]], [LUG[0], -4]]);
  }
    bv_key_notches();
}
module bv_diffuser_in() rotate(TWIST) bv_diffuser();      // as it drops on, before the twist
// translucent TPU, one print, bottom edge down: a lip all round, chamfered underneath so it rides over the rim
module bv_diffuser_tpu() difference() {
  union() {
    rotate_extrude($fn = 720) bv_profile();
    rotate_extrude($fn = 720) polygon([[LIP_R, Z_DB + 1], [LIP_R + 1, Z_DB], [R_WI + E, Z_DB],
        [R_WI + E, -4 + R_WI - LUG[0]], [LIP_R, -4 + LIP_R - LUG[0]]]);
  }
    bv_key_notches();
}
// the striker: black, face down on the bed. A plate, a skirt over the bevel's hidden edge, ribs, 4 countersunk screws.
module bv_striker() difference() {
    union() {
        translate([0, 0, Z_CT]) hull() { cylinder(r = R_ST, h = ST_T - 1.5); cylinder(r = R_ST - 1.5, h = ST_T); }
        rotate_extrude($fn = 720) polygon([[R_BI + 0.3, Z_CT + E], [R_ST, C_OUT + 0.3 - R_ST], [R_ST, Z_CT + E]]);
        translate([0, 0, Z_CT - 3]) difference() { cylinder(r = R_CI - 0.3, h = 3 + E); translate([0, 0, -1]) cylinder(r = R_CI - 2.5, h = 5); }
        for (a = KEY) rotate(a - 3) rotate_extrude(angle = 6, $fn = 720)
            translate([R_BI + 0.3, C_IN - R_BI + 0.1]) square([R_ST - 0.4 - R_BI - 0.3, Z_CT - C_IN + R_BI - 0.1 + E]);
        bv_ribs();
    }
    for (a = BOSS[2]) translate(concat(polar(BOSS[0], a), [0])) {
        translate([0, 0, Z_CT - 5]) cylinder(d = 3.4, h = 12);
        translate([0, 0, Z_CT + ST_T - 1.7]) cylinder(d1 = 3.4, d2 = 6.8, h = 1.7 + E);
    }
    for (a = BOSS[2]) translate(concat(polar(BOSS[0], a), [Z_CT - RIB[0] - 1])) cylinder(d = BOSS[1] + 0.6, h = RIB[0] + 1 + E);
    translate([0, 0, Z_CT + ST_T - 0.6]) linear_extrude(1) scale(1.6) v_glyph();     // the V, 0.6 mm deep
}
// 8 spokes and 2 rings under the striker, 12 mm deep: about 9 times stiffer than the plate alone
module bv_ribs() translate([0, 0, Z_CT - RIB[0]]) linear_extrude(RIB[0] + E) {
    for (a = [0 : 45 : 315]) rotate(a) translate([6, -RIB[1] / 2]) square([(a % 90 == 45 ? 70 : R_CI - 2.5) - 6, RIB[1]]);
    for (r = [6, 30, 54]) difference() { circle(r = r + RIB[1] / 2); circle(r = r - RIB[1] / 2); }
}
module bv_striker_print() translate([0, 0, Z_CT + ST_T]) rotate([180, 0, 0]) bv_striker();
module bv_v() translate([0, 0, Z_CT + ST_T - 0.6]) linear_extrude(0.6 - E) scale(1.6) v_glyph();   // (the recess, for the viewer)
// the switch clamp: a bar over the box, 2 screws into the bosses. Print it upside down (bar on the bed).
module bv_clamp() let(z = Z_FL + SWBOX[2] - CLAMP_SQ, L = C_CLAMP[1][1] - C_CLAMP[0][1]) difference() {
    union() {
        translate([C_SW[0], (C_CLAMP[0][1] + C_CLAMP[1][1]) / 2, 0]) rbox(10, L + 11, 3, z, z + 3);
        for (p = C_CLAMP) translate(concat(p, [Z_FL + CLAMP_B + 0.1])) cylinder(d = 10, h = z + 3 - Z_FL - CLAMP_B - 0.1);
    }
    for (p = C_CLAMP) translate(concat(p, [0])) {
        translate([0, 0, Z_FL]) cylinder(d = 3.4, h = CLAMP_B + 2.1 - SKIN);   // stops under a skin: poke it through
        translate([0, 0, Z_FL + CLAMP_B + 2.1]) cylinder(d = 6.4, h = 40);    // the screw head sits 2 mm above the boss
    }
}
module bv_clamp_print() translate([0, 0, Z_FL + SWBOX[2] - CLAMP_SQ + 3]) rotate([180, 0, 0]) bv_clamp();
// the strip: the bottom turn from 98 deg round to 74, the climb, the top turn from 98 round to 74
function strip_at(u) =    // u along the strip, 0..1: [angle, bottom edge]
    let(L = 1000, l1 = (360 - (JOG[1] - JOG[0])) / 360, rs = R_CS + 0.25, len1 = l1 * 2 * PI * rs, lj = L - 2 * len1, s = u * L)
    s < len1 ? [JOG[1] + s / rs * 180 / PI, ROWS[0]] :
    s < len1 + lj ? let(f = (s - len1) / lj) [JOG[0] + 360 + f * (JOG[1] - JOG[0]), ROWS[0] + f * (ROWS[1] - ROWS[0])] :
    [JOG[1] + (s - len1 - lj) / rs * 180 / PI, ROWS[1]];
module bv_strip() let(k = 600) for (i = [0 : k - 1]) let(p0 = strip_at(i / k), p1 = strip_at((i + 1) / k))
    hull() for (p = [p0, p1]) rotate(p[0]) translate([R_CS + 0.1, -0.01, p[1]]) cube([0.5, 0.02, STRIP_W]);

// ===================================================================== electronics (to check the fit)
module bv_bank() box(BANK_P[0], BANK_P[0] + BANK[0], BANK_P[1], BANK_P[1] + BANK[1], Z_FL, Z_FL + BANK[2]);
module bv_plug() let(z = Z_FL + BANK[2] / 2, x = BANK_P[0], yc = BANK_P[1] + BANK[1] / 2) {
    box(x - PLUG_A[0], x, yc - 2, yc + 18, z - PLUG_A[2] / 2, z + PLUG_A[2] / 2);
    box(x - PLUG_C[0], x, yc - 16, yc - 4, z - PLUG_C[2] / 2, z + PLUG_C[2] / 2);
}
module bv_joint() box(STRAP[0] - 4.5, STRAP[0] + 4.5, BANK_P[1] + 4, BANK_P[1] + 50, Z_FL + BANK[2], Z_FL + BANK[2] + 9);
module bv_board() at_msm() translate([0, 0, Z_FL + MSM_SO]) {
    difference() {
        linear_extrude(MSM[2]) offset(r = 2.54) translate([2.54, 2.54]) square([MSM[0] - 5.08, MSM[1] - 5.08]);
        for (h = MSM_H) translate([h[0], h[1], -1]) cylinder(d = 2.5, h = 4, $fn = 24);
    }
    box(7.49, 20.95, 0.22, 19.48, -2.4, 0);                // the ESP32 module, underneath
    box(-1.08, 6.85, 5.22, 14.46, MSM[2], MSM[2] + 3.3);    // USB-C
    box(25.0, 31.0, 4.75, 14.91, MSM[2], MSM[2] + 8);       // the terminal block (the strip's 3 wires)
    box(10.08, 17.48, 0.46, 5.36, MSM[2], MSM[2] + 2.9);    // STEMMA QT
    box(17.18, 23.58, 0.46, 5.36, MSM[2], MSM[2] + 2.9);    // the analog JST socket
    box(-14.5, -1.08, 5.6, 14.1, MSM[2] - 2, MSM[2] + 5.3); // the right-angle USB-C plug
}
module bv_imu() at_imu() translate([0, 0, Z_FL + IMU_SO]) {
    difference() {
        linear_extrude(IMU[2]) offset(r = 2.54) translate([2.54, 2.54]) square([IMU[0] - 5.08, IMU[1] - 5.08]);
        for (h = IMU_H) translate([h[0], h[1], -1]) cylinder(d = 2.5, h = 4, $fn = 24);
    }
    box(0.45, 5.35, 5.19, 12.59, IMU[2], IMU[2] + 2.9);     // STEMMA QT, both ends
    box(20.05, 24.95, 5.19, 12.59, IMU[2], IMU[2] + 2.9);
    box(11.05, 14.35, 7.49, 10.29, IMU[2], IMU[2] + 0.9);   // the LSM6DSOX
    box(25.4, 36, 6, 11.8, IMU[2] - 0.5, IMU[2] + 4.5);     // the cable's plug
}
module bv_switch() translate(concat(C_SW, [0])) {
    rbox(SWBOX[0], SWBOX[1], 2, Z_FL, Z_FL + SWBOX[2]);
    for (s = [-1, 1]) translate([s * (SWBOX[0] / 2 + 6), 0, Z_FL + SWBOX[2] / 2]) rotate([0, 90, 0]) cylinder(d = 4, h = 12, center = true);
}
module bv_socket() translate(concat(C_SOCK, [0])) {
    translate([0, 0, Z_BK]) cylinder(d = 18, h = SOCK[2]);                  // the flange, in its pocket
    translate([0, 0, Z_BK + SOCK[2]]) cylinder(d = 11, h = 12);             // the thread
    translate([0, 0, SOCK_Z]) cylinder(d = 14 / cos(30), h = 3, $fn = 6);  // the nut
}

// ===================================================================== dispatch
if (part == "bv_base")          bv_base();
if (part == "bv_diffuser")      bv_diffuser();
if (part == "bv_diffuser_in")   bv_diffuser_in();
if (part == "bv_diffuser_tpu")  bv_diffuser_tpu();
if (part == "bv_striker")       bv_striker();
if (part == "bv_striker_print") bv_striker_print();
if (part == "bv_v")             bv_v();
if (part == "bv_foot")          bv_foot();
if (part == "bv_feet")          bv_feet();
if (part == "bv_clamp")         bv_clamp();
if (part == "bv_clamp_print")   bv_clamp_print();
if (part == "bv_strip")         bv_strip();
if (part == "bv_bank")          bv_bank();
if (part == "bv_plug")          bv_plug();
if (part == "bv_joint")         bv_joint();
if (part == "bv_board")         bv_board();
if (part == "bv_imu")           bv_imu();
if (part == "bv_switch")        bv_switch();
if (part == "bv_socket")        bv_socket();
if (part == "bv_ties")          bv_ties();
if (part == "rig_loop")         rig_loop();
if (part == "rig_carabiner")    rig_carabiner();
if (part == "info") echo(carrier_top = Z_CT, turn = 2 * PI * (R_CS + 0.25), seat_apex = seat_apex(),
    strip_end = strip_at(1), jog_start = strip_at(0.479), height = Z_CT + ST_T - (Z_BK - FOOT_H));
if (part == "assembly") { bv_base(); bv_diffuser(); bv_striker(); bv_feet(); bv_clamp(); }
