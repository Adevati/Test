// =====================================================================
//  FINISH GATE  -  one-post finish timer: LiDAR beam + 32 x 16 LED board
//  Parametric OpenSCAD model. Units: millimetres. OpenSCAD 2021.01+
//
//  Assembled coordinates: X across the board (seam at X = 0, the viewer's
//  left is -X), Y away from the viewer (the board's front face at Y = 0),
//  Z up, ground at Z = 0. The pole is vertical, behind the seam.
//  Set print_orient = true to export a part in its print orientation.
//
//  Printed parts:
//    grid x2    black PETG   louver grid + bezel: one cell per LED, in front of a
//                            16 x 16 panel. Shades the LEDs and keeps the digits crisp
//    back x2    black PETG   back plate, screwed to the grid with the panel between.
//                            Its two ears meet the other back's ears around the pole
//    box        white PETG   electronics box: TF-Luna window and hood, pole sleeve
//    lid        white PETG   box lid with the 30 mm arcade button
//    grid_test  black PETG   a 4 x 4 corner of the grid, to check against a panel first
//  The right-hand grid and back are the same parts as the left, turned upside down.
//
//  Bought parts: 2 x WS2812B 16 x 16 flexible panels (160 x 160, 10 mm pitch),
//  TF-Luna, XIAO ESP32-C3, Sanwa OBSF-30 button, 2 x Wago 221-415,
//  3/4 in Sch 40 PVC pole on a 1/2 in rebar stake.
//  Screws (all M3 Phillips pan head): 6 x M3 x 35 + 6 nuts (pole clamps),
//  12 x M3 x 10 (8 hold the grids to the backs, 4 hold the lid). They cut their own thread.
// =====================================================================

/* [View] */
part = "assembly";
print_orient = false;

/* [Resolution] */
$fa = 2;
$fs = 0.5;
E = 0.01;

// ---------------------------------------------------------------- key sizes
PVC_R   = 13.35;           // 3/4 in Schedule 40: 26.7 OD, 20.9 ID
CLAMP_R = 13.45;           // clamp bore: closes onto the pipe as the bolts tighten
PANEL   = 160;             // 16 x 16 LEDs at 10 mm pitch
PITCH   = 10;
POCKET  = 161;             // panel pocket: 0.5 mm clearance each side
PCB_GAP = 1.0;             // flexible PCB (0.3) + room for the wire pads behind it
GRID_D  = 8;               // louver depth: LED hidden beyond about 47 degrees off-axis
LOUVER  = 1.2;             // louver wall (3 lines with a 0.4 nozzle)
BEZEL   = 7;               // bezel width, top, bottom and outer side
SEAM    = 1.2;             // bezel at the seam, kept thin so the two panels read as one
SEAM_GAP = 0.8;            // between the two halves: the clamp closes it
BACK_T  = 2.4;             // back plate
GRID_Y1 = GRID_D + PCB_GAP;    // the grid's back face = the back plate's front face (9)
BACK_Y1 = GRID_Y1 + BACK_T;    // the back plate's back face (11.4)

// one half (grid or back), local: panel centre at the origin, seam side at +X
HX0 = -(POCKET / 2 + BEZEL);   // outer edge
HX1 = POCKET / 2 + SEAM;       // seam edge
HZ  = POCKET / 2 + BEZEL;      // top / bottom edges at +-HZ
HALF_X = HX1 + SEAM_GAP / 2;   // assembled: each half's panel centre sits this far from the seam

// pole clamp ears on the backs
EAR_W   = 18;              // two ears + the gap = 36.8: an M3 x 35 with its nut
EAR_H   = 16;
EAR_ZC  = 50;              // ears at Z = +-50 from the board's centre
POLE_Y  = BACK_Y1 + 22;    // pole axis behind the board's face
BOLT_DY = PVC_R + 4.6;     // the two bolts of an ear pass in front of and behind the pipe
EAR_Y1  = POLE_Y + BOLT_DY + 5;

// grid screws: through the back plate into the bezel, 2 top + 2 bottom
SCREW_X = [-60, 40];
SCREW_Z = POCKET / 2 + BEZEL / 2;

// heights on the pole
BOARD_Z = 1250;            // centre of the board, 1.25 m
BOX_Z   = 885;             // bottom of the box: the beam is 0.9 m up
STAKE   = [-300, 300];     // rebar: 300 mm in the ground, 300 mm up inside the pipe
POLE_Z  = [0, BOARD_Z + EAR_ZC + EAR_H / 2];

// box (local: front wall = sensor side at Y = 0, floor at Z = 0)
BOX_IN  = [66, 50, 70];
WALL    = 2.4;
FLOOR   = 2.4;
LID_T   = 3.0;             // OBSF-30 snaps into 2-4 mm panels
BOX_OUT = [BOX_IN[0] + 2 * WALL, BOX_IN[1] + 2 * WALL, BOX_IN[2] + FLOOR];
LUNA    = [35.2, 13.9, 21.6];  // TF-Luna 35 x 21.25 x 13.5, plus clearance: [x, y deep, z tall]
WIN     = [30, 15];            // sensor window, x by z
WIN_Z   = FLOOR + LUNA[2] / 2; // beam height above the box bottom
BTN_D   = 30.2;                // OBSF-30 hole
BTN_Y   = WALL + 30;           // button centre, from the front
SLEEVE_Y = BOX_OUT[1] / 2 + CLAMP_R + 1.5;   // pole axis, from the box centre
SLEEVE_T = 3.5;
BOX_BOLT_Z = [8, BOX_OUT[2] - 8];       // the box's two pinch bolts

// ---------------------------------------------------------------- helpers
module ccube(s, z0 = 0) translate([-s[0] / 2, -s[1] / 2, z0]) cube(s);
module along_x(r, x0, x1, y, z, fn = 0) translate([x0, y, z]) rotate([0, 90, 0]) cylinder(r = r, h = x1 - x0, $fn = fn);
module hexnut_x(x0, x1, y, z) translate([x0, y, z]) rotate([0, 90, 0]) rotate(30) cylinder(r = 6.0 / sqrt(3), h = x1 - x0, $fn = 6);

// ---------------------------------------------------------------- grid (one half)
// Face at Y = 0, back face at Y = GRID_Y1. Printed face down.
module grid_half() difference() {
    union() {
        // bezel: solid outside the pocket
        difference() {
            translate([HX0, 0, -HZ]) cube([HX1 - HX0, GRID_Y1, 2 * HZ]);
            translate([-POCKET / 2, -1, -POCKET / 2]) cube([POCKET, GRID_Y1 + 2, POCKET]);
        }
        // louvers: between the LEDs, on lines 10 mm apart
        intersection() {
            translate([-POCKET / 2, 0, -POCKET / 2]) cube([POCKET, GRID_D, POCKET]);
            for (i = [0 : 16]) {
                translate([-PANEL / 2 + i * PITCH - LOUVER / 2, 0, -POCKET / 2]) cube([LOUVER, GRID_D, POCKET]);
                translate([-POCKET / 2, 0, -PANEL / 2 + i * PITCH - LOUVER / 2]) cube([POCKET, GRID_D, LOUVER]);
            }
        }
    }
    // pilot holes for the M3 x 10 screws, from the back
    for (x = SCREW_X, s = [-1, 1]) translate([x, GRID_Y1 + E, s * SCREW_Z]) rotate([90, 0, 0]) cylinder(d = 2.6, h = 8);
}

// ---------------------------------------------------------------- back (one half)
module back_half() difference() {
    union() {
        translate([HX0, GRID_Y1, -HZ]) cube([HX1 - HX0, BACK_T, 2 * HZ]);
        for (s = [-1, 1]) translate([0, 0, s * EAR_ZC]) ear();
    }
    // wire slots at all four corners: the panels' leads come off a corner
    for (sx = [-1, 1], sz = [-1, 1])
        translate([sx * (PANEL / 2 - 15) - 11, GRID_Y1 - 1, sz * (PANEL / 2 - 8) - 4.5]) cube([22, BACK_T + 2, 9]);
    // screw holes: clearance + countersink-free head seat
    for (x = SCREW_X, s = [-1, 1]) translate([x, GRID_Y1 - 1, s * SCREW_Z]) rotate([-90, 0, 0]) cylinder(d = 3.4, h = BACK_T + 2);
    // pole bore, the same for both ears
    pole_bore();
}

// An ear: a block behind the plate at the seam edge. Top ear (s = +1): bolt heads.
// Bottom ear: nuts. Turned upside down for the right half, they pair up head-to-nut.
module ear() {
    translate([HX1 - EAR_W, BACK_Y1 - E, -EAR_H / 2]) cube([EAR_W, EAR_Y1 - BACK_Y1, EAR_H]);
    // 45 degree gussets above and below, along the plate
    for (sz = [-1, 1]) translate([HX1 - EAR_W, BACK_Y1 - E, sz * (EAR_H / 2 - E)])
        rotate([90, 0, 90]) linear_extrude(EAR_W) polygon([[0, 0], [12, 0], [0, sz * 12]]);
}

// a teardrop, pointing away from the board: the ears print plate-down, so its roof is 45 degrees
module pole_bore() translate([HX1 + SEAM_GAP / 2, POLE_Y, -HZ - 1]) linear_extrude(2 * HZ + 2)
    hull() { circle(r = CLAMP_R); translate([0, CLAMP_R * sqrt(2) - 0.5]) circle(r = 0.5, $fn = 8); }

// bolt holes, heads (top ear) and nut traps (bottom ear), in one half's local frame
module ear_bolts() for (s = [-1, 1], dy = [-BOLT_DY, BOLT_DY]) {
    y = POLE_Y + dy;
    z = s * EAR_ZC;
    along_x(1.7, HX1 - EAR_W - 1, HX1 + 1, y, z);
    if (s > 0) along_x(3.3, HX1 - EAR_W - 1, HX1 - EAR_W + 2.6, y, z);   // pan head, 6.6 counterbore
    else hexnut_x(HX1 - EAR_W - 1, HX1 - EAR_W + 3.0, y, z);              // nut trap, 6.0 across flats
}

module back() difference() { back_half(); ear_bolts(); }
module grid() grid_half();

// the 4 x 4 corner test piece: outer bezel corner + 16 cells
module grid_test() intersection() {
    grid_half();
    translate([HX0 - 1, -1, PANEL / 2 - 4 * PITCH - LOUVER / 2]) cube([-PANEL / 2 + 4 * PITCH + LOUVER / 2 - HX0 + 1, GRID_Y1 + 2, HZ - PANEL / 2 + 4 * PITCH + LOUVER / 2 + 1]);
}

// ---------------------------------------------------------------- box
module box_body() difference() {
    union() {
        ccube([BOX_OUT[0], BOX_OUT[1], BOX_OUT[2]]) ;
        // pole sleeve, full height, split at the back
        translate([0, SLEEVE_Y, 0]) cylinder(r = CLAMP_R + SLEEVE_T, h = BOX_OUT[2]);
        translate([-CLAMP_R - SLEEVE_T, BOX_OUT[1] / 2 - 1, 0]) cube([2 * (CLAMP_R + SLEEVE_T), SLEEVE_Y - BOX_OUT[1] / 2 + 1, BOX_OUT[2]]);
        // pinch ears behind the sleeve: the bottom one sits on the bed, the top one has a 45 degree underside
        translate([-EAR_W - SEAM_GAP / 2, SLEEVE_Y + CLAMP_R - 1, 0]) cube([2 * EAR_W + SEAM_GAP, 11, 16]);
        translate([-EAR_W - SEAM_GAP / 2, SLEEVE_Y + CLAMP_R - 1, BOX_OUT[2]]) rotate([90, 0, 90]) linear_extrude(2 * EAR_W + SEAM_GAP)
            polygon([[0, 0], [11, 0], [11, -16], [0, -27]]);
        // rain hood over the window, with a 45 degree underside
        translate([0, -BOX_OUT[1] / 2, 0]) hood();
    }
    translate([0, 0, FLOOR]) ccube([BOX_IN[0], BOX_IN[1], BOX_IN[2] + 1]);   // inside
}

module box_part() difference() {
    union() {
        box_body();
        intersection() {
            box_inner();
            translate([0, 0, FLOOR - E]) ccube([BOX_IN[0] + 2 * E, BOX_IN[1] + 2 * E, BOX_IN[2] + 2 * E]);
        }
    }
    // pole bore and the split behind it
    translate([0, SLEEVE_Y, -1]) cylinder(r = CLAMP_R, h = BOX_OUT[2] + 2);
    translate([-SEAM_GAP / 2, SLEEVE_Y, -1]) cube([SEAM_GAP, CLAMP_R + 13, BOX_OUT[2] + 2]);
    // pinch bolts: head on the left, nut on the right
    for (z = BOX_BOLT_Z) {
        y = SLEEVE_Y + CLAMP_R + 4.5;
        along_x(1.7, -EAR_W - 2, EAR_W + 2, y, z);
        along_x(3.3, -EAR_W - 2, -EAR_W + 2.6 - SEAM_GAP / 2, y, z);
        hexnut_x(EAR_W - 3.0 + SEAM_GAP / 2, EAR_W + 2, y, z);
    }
    // sensor window, chamfered outward so the wall never clips the beam
    translate([0, -BOX_OUT[1] / 2 - E, WIN_Z]) rotate([-90, 0, 0])
        linear_extrude(WALL + 2 * E, scale = [WIN[0] / (WIN[0] + 4), WIN[1] / (WIN[1] + 4)])
            square([WIN[0] + 4, WIN[1] + 4], center = true);
    // cable holes: USB power through the floor (front left, beside the TF-Luna), panel wires out of the right wall (high, at the back)
    translate([-25, -14, -1]) cylinder(d = 7, h = FLOOR + 2);
    translate([BOX_OUT[0] / 2 - WALL - 1, BOX_IN[1] / 2 - 8, BOX_OUT[2] - 14]) rotate([0, 90, 0]) cylinder(d = 9, h = WALL + 2);
    // lid screw pilots in the corner posts
    for (p = lid_screws()) translate([p[0], p[1], BOX_OUT[2] - 12]) cylinder(d = 2.6, h = 13);
}
// corner posts for the lid screws and the TF-Luna slot (added inside)
module box_inner() {
    for (p = lid_screws()) translate([p[0], p[1], 0]) cylinder(r = 3.6, h = BOX_OUT[2]);
    // TF-Luna slot: side guides and two back posts, open in the middle for its cable
    y0 = -BOX_OUT[1] / 2 + WALL;
    for (sx = [-1, 1]) {
        translate([sx * (LUNA[0] / 2 + 1) - 1, y0, 0]) cube([2, LUNA[1], FLOOR + LUNA[2]]);
        translate([sx * (LUNA[0] / 2 - 2.5) - 3.5, y0 + LUNA[1], 0]) cube([7, 2.4, FLOOR + LUNA[2]]);
    }
}
function lid_screws() = [for (sx = [-1, 1], sy = [-1, 1]) [sx * (BOX_IN[0] / 2 - 2.5), sy * (BOX_IN[1] / 2 - 2.5)]];

module hood() {
    w = WIN[0] + 14;
    z = WIN_Z + WIN[1] / 2 + 3;
    // a shelf 10 mm out from the face, its underside at 45 degrees
    translate([-w / 2, 0, z]) rotate([90, 0, 90]) linear_extrude(w) polygon([[0, 0], [0, 12], [-10, 12], [-10, 10]]);
}


// ---------------------------------------------------------------- lid
module lid() difference() {
    union() {
        ccube([BOX_OUT[0], BOX_OUT[1], LID_T]);
        // locating lip inside the box walls, clear of the corner posts
        translate([0, 0, -2]) difference() {
            ccube([BOX_IN[0] - 0.6, BOX_IN[1] - 0.6, 2 + E]);
            ccube([BOX_IN[0] - 4.6, BOX_IN[1] - 4.6, 5], -1);
            for (p = lid_screws()) translate([p[0], p[1], -1]) cylinder(r = 4.4, h = 5);
        }
    }
    translate([0, -BOX_OUT[1] / 2 + BTN_Y, -3]) cylinder(d = BTN_D, h = LID_T + 6);
    for (p = lid_screws()) translate([p[0], p[1], -3]) cylinder(d = 3.4, h = LID_T + 6);
}

// ---------------------------------------------------------------- bought parts, for the views
module panel_half() {
    color("dimgray") translate([-PANEL / 2, GRID_D, -PANEL / 2]) cube([PANEL, 0.3, PANEL]);
    for (i = [0 : 15], j = [0 : 15])
        translate([-PANEL / 2 + 5 + i * PITCH - 2.5, GRID_D - 1.6, -PANEL / 2 + 5 + j * PITCH - 2.5]) cube([5, 1.6, 5]);
}
// LEDs lit with a finish time (from board_lit.scad), for the assembly picture: x 0-31, y 0-15 from the top
include <board_lit.scad>
module lit_leds() for (l = LIT) {
    x = l[0]; y = l[1];
    cx = (x < 16 ? -HALF_X : HALF_X) - PANEL / 2 + 5 + (x % 16) * PITCH;
    color(l[2]) translate([cx - 4.3, 0.3, BOARD_Z + PANEL / 2 - 5 - y * PITCH - 4.3]) cube([8.6, 0.6, 8.6]);   // a lit cell
}
module pvc() translate([0, POLE_Y, POLE_Z[0]]) difference() {
    cylinder(r = PVC_R, h = POLE_Z[1] - POLE_Z[0]);
    translate([0, 0, -1]) cylinder(r = 10.45, h = POLE_Z[1] - POLE_Z[0] + 2);
}
module stake() translate([0, POLE_Y, STAKE[0]]) cylinder(d = 12.7, h = STAKE[1] - STAKE[0]);
module luna() translate([0, -BOX_OUT[1] / 2 + WALL + 0.2, FLOOR]) translate([-17.5, 0, 0]) cube([35, 13.5, 21.25]);
module button() translate([0, -BOX_OUT[1] / 2 + BTN_Y, BOX_OUT[2]]) {
    translate([0, 0, LID_T + 2 * E]) cylinder(d = 33, h = 3);
    translate([0, 0, LID_T + 3]) cylinder(d = 24, h = 4);
    translate([0, 0, -27]) cylinder(d = 24, h = 27);
}
module xiao() translate([-BOX_IN[0] / 2, -5, FLOOR + 28]) cube([1.6 + 3, 17.8, 21]);   // taped to the left wall
module wagos() for (sx = [-1, 1]) translate([sx * 15.5 - 14.7, 0, FLOOR]) cube([29.4, 18.3, 8.5]);   // 221-415, levers up
// the six M3 x 35 clamp bolts: 4 through the display ears, 2 through the box's pinch ears
module bolts() {
    for (s = [-1, 1], dy = [-BOLT_DY, BOLT_DY]) {
        x0 = s > 0 ? -HALF_X + HX1 - EAR_W + 2.6 : HALF_X - HX1 + EAR_W - 2.6 - 35;
        along_x(1.45, x0, x0 + 35, POLE_Y + dy, BOARD_Z + s * EAR_ZC);
    }
    at_box() for (z = BOX_BOLT_Z) along_x(1.45, -EAR_W - SEAM_GAP / 2 + 2.6, -EAR_W - SEAM_GAP / 2 + 2.6 + 35, SLEEVE_Y + CLAMP_R + 4.5, z);
}

// ---------------------------------------------------------------- placement
// the left half as modelled; the right half turned upside down (180 degrees about Y)
module left(z)  translate([-HALF_X, 0, z]) children();
module right(z) translate([HALF_X, 0, z]) rotate([0, 180, 0]) children();
// the box turned to look across the lane (+X): its front faces +X, the pole stays put
module at_box() translate([0, POLE_Y, BOX_Z]) rotate(90) translate([0, -SLEEVE_Y, 0]) children();

module assembly() {
    color("#222") { left(BOARD_Z) grid(); right(BOARD_Z) grid(); }
    color("#333") { left(BOARD_Z) back(); right(BOARD_Z) back(); }
    color("#3a3a3a") { left(BOARD_Z) panel_half(); right(BOARD_Z) panel_half(); }
    lit_leds();
    color("white") at_box() box_part();
    color("white") at_box() translate([0, 0, BOX_OUT[2] + E]) lid();
    color("#b0b0b0") pvc();
    color("sienna") stake();
    at_box() { color("#444") luna(); color("red") button(); color("teal") xiao(); color("orange") wagos(); }
    color("silver") bolts();
}

// ---------------------------------------------------------------- export
module printable(p) {
    if (p == "grid") rotate([90, 0, 0]) grid();                      // face down
    if (p == "grid_test") rotate([90, 0, 0]) grid_test();
    if (p == "back") translate([0, 0, -GRID_Y1]) rotate([90, 0, 0]) back();   // plate down, ears up
    if (p == "box") box_part();                                       // floor down
    if (p == "lid") translate([0, 0, LID_T]) rotate([180, 0, 0]) lid();      // top face down
}

// assembled parts for the views and the fit check
module assembled(p) {
    if (p == "grid_l") left(BOARD_Z) grid();
    if (p == "grid_r") right(BOARD_Z) grid();
    if (p == "back_l") left(BOARD_Z) back();
    if (p == "back_r") right(BOARD_Z) back();
    if (p == "panels") { left(BOARD_Z) panel_half(); right(BOARD_Z) panel_half(); }
    if (p == "box") at_box() box_part();
    if (p == "lid") at_box() translate([0, 0, BOX_OUT[2] + E]) lid();
    if (p == "pvc") pvc();
    if (p == "stake") stake();
    if (p == "luna") at_box() luna();
    if (p == "button") at_box() button();
    if (p == "xiao") at_box() xiao();
    if (p == "wagos") at_box() wagos();
    if (p == "bolts") bolts();
}

if (part == "assembly") assembly();
else if (print_orient) printable(part);
else assembled(part);
