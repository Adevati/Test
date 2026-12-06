// =====================================================================
//  LIGHT STICK  -  slap-to-tip Tron light stick, about 30 cm tall
//  Parametric OpenSCAD model. Units: millimetres. OpenSCAD 2021.01+
//
//  No sensor window, no proximity: a slap knocks it over (ground) or sets
//  it swinging (rig), and an MPU-6050 in the base sees the motion.
//
//  Every part is modelled in its ASSEMBLED, standing position: stick axis
//  = Z, floor at Z = 0. On a rig it hangs upside down from a cord (see the
//  RIG KIT section, which is in bar coordinates). Set print_orient = true to
//  export a part in its print orientation.
//
//  Printed parts (per stick):
//    base      black PETG     hex base: PVC socket, cross bolt, electronics bay
//    plate     black PETG     bottom plate: cord bar, IMU shelf, XIAO cradle, rocker
//    tube x2   natural PETG   glowing diffuser, 2 identical halves
//    joint     black PETG     ring between the two tubes, centres them on the PVC
//    crown     black, then natural PETG: cap + strip spine + plug. Print it cap
//                             down in black and swap to natural at 1.0 mm, so the V
//                             cut through the black face shows natural, lit from below
//    spacer    any PETG       keeps the battery down when the stick hangs
//    band      natural TPU    crown bumper, glows
//    foot      TPU            foot ring (dovetail groove)
//    tube_test natural PETG   20 mm ring of tube, to check the glow first
//    pad       black PETG     grass pad: staked flat, a steel washer sealed inside
//                             holds the 3 magnets in the plate. pad_thin is the
//                             same pad with a shallower pocket, for thin washers
//
//  Bought parts: 3/4 in Sch 40 PVC (242 mm), 18650 protected cell with
//  leads, XIAO ESP32-C3, GY-521 (MPU-6050), 10 x 15 mm rocker, WS2812B
//  144/m IP30 strip (3 x 35 LEDs), M3 x 35 Phillips pan-head screw + nut,
//  3 x M3 x 10 pan-head screws,
//  3 x 10 x 3 mm disc magnets. Grass pad: 2 in fender washer, 3 landscape staples.
// =====================================================================

use <../cad/pod.scad>   // v_glyph()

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
module at_xy(p, z = 0) translate([p[0], p[1], z]) children();
module along_x(r, x0, x1, z, fn = 0) translate([x0, 0, z]) rotate([0, 90, 0])
    cylinder(r = r, h = x1 - x0, $fn = fn);
function polar(r, a) = [r * cos(a), r * sin(a)];

// ---------------------------------------------------------------- key sizes
PVC_IR = 10.45;  PVC_OR = 13.35;     // 3/4 in Schedule 40: 20.9 ID, 26.7 OD
PVC_Z  = [30, 272];                  // 242 mm of pipe
HEX    = 30;                         // base inradius: 60 mm across flats
HEX_RC = 4;                          // corner radius
PL_Z   = [2, 5];                     // bottom plate
B_TOP  = 46;                         // top of the base
BAY_R  = 26.5;  BAY_TOP = 28.5;      // electronics bay
BORE_R = 13.5;                       // PVC socket
BOLT_Z = 37;                         // M3 x 35 cross bolt: locks the PVC, battery rests on it
BOSS   = [for (a = [0, 140, 220]) polar(21, a)];   // plate screws
STRIP_A = [90, 210, 330];            // three strips at 120 deg
RIB_A   = [30, 150, 270];            // joint ribs sit between them
CH_R    = 16.4;                      // wire channels (3.6 mm) from strip ends to the bay
STRIP_Z = [47, 290];                 // 35 LEDs at 144/m = 243 mm, last 18 mm on the crown spine
TUBE_R  = [19.5, 22];                // diffuser: 44 OD, 2.5 wall
TUBE_L  = 112.5;
TUBE_Z  = [44.5, 163];               // bottoms of the two halves
JOINT_Z = [155, 163];
CROWN_TOP = 299.5;
BAT_Z   = [39.5, 111.5];             // 18650 with protection board: up to 72 mm
SPACER_Z = [113, 257];
XIAO_Y  = -18.35;                    // vertical XIAO, USB-C down through the plate
USB_C   = [0, -18.6];                // centre of the USB-C receptacle
SW_Y    = 17.5;                      // rocker
POCKET_R = 10;                       // cord pocket in the plate
V_SCALE = 0.55;
MAG_A   = [35, 180, 325];            // 3 magnets in the plate, clear of the XIAO, rocker and screws
MAG_R   = 18;
MAG     = [10, 3];                   // 10 x 3 mm disc (the pods use the same discs)
MAG_Z   = [PL_Z[0] + 0.4, PL_Z[0] + 0.4 + MAG[1]];   // face 2.4 mm off the floor
// Grass pad (below the stick's floor: its top face is z 0)
PAD_RI  = 78;  PAD_RC = 10;          // hex, 156 across flats, 180 across corners
PAD_T   = 5;
PAD_SKIN = 0.6;                      // plastic over the washer
PAD_BOSS = [23.5, 0.8];              // centring disc: the foot ring drops over it (clears the screw heads)
WASH    = [50.8, 13.5, 2.0];         // 2 in x 1/2 in fender washer, ZINC STEEL (not stainless): OD, ID, thickness
// Washer pocket depth. Fender washers sold as "1/2 x 2" run 1.2-2.3 mm thick,
// so there are two pads: pad.stl for washers 1.5-2.3 mm (as thick as a US
// penny or more) and pad_thin.stl for 1.0-1.5 mm. The pocket's top stays
// PAD_SKIN under the surface, so the pause layer is the same for both.
STAPLE_A = [90, 210, 330];           // staples near three corners
STAPLE_R = 70;  STAPLE_W = 25.4;     // 6 in landscape staple: 1 in across, 11 ga (3 mm) wire

module hex2d(ri = HEX, rc = HEX_RC) rotate(30)
    offset(r = rc) offset(delta = -rc) circle(r = ri / cos(30), $fn = 6);

// ===================================================================== BASE
// Printed upside down (top on the bed): socket floor and bay ceiling bridge.
module base() difference() {
    union() {
        translate([0, 0, PL_Z[1]]) linear_extrude(42 - PL_Z[1]) hex2d();
        hull() {
            translate([0, 0, 42 - E]) linear_extrude(E) hex2d();
            translate([0, 0, B_TOP - E]) cylinder(r = 26, h = E);
        }
    }
    translate([0, 0, PL_Z[1] - 1]) cylinder(r = BAY_R, h = BAY_TOP - PL_Z[1] + 1);   // bay
    translate([0, 0, PVC_Z[0]]) cylinder(r = BORE_R, h = 20);                        // PVC socket
    translate([0, 0, BAY_TOP - 1]) cylinder(d = 8, h = 3);                           // battery leads
    ring(19.25, 22.25, TUBE_Z[0], B_TOP + 1);                                        // tube groove
    for (a = STRIP_A) at_xy(polar(CH_R, a), BAY_TOP - 1) cylinder(d = 3.6, h = 20);  // strip wires
    // cross bolt: clearance hole, head counterbore on +x, nut trap on -x
    along_x(1.7, -32, 32, BOLT_Z);
    along_x(3.2, 17.5, 32, BOLT_Z);
    translate([-15, 0, BOLT_Z]) rotate([0, -90, 0]) rotate(30) cylinder(r = 3.3, h = 17, $fn = 6);
    for (p = BOSS) at_xy(p, PL_Z[1] - 1) cylinder(d = 2.7, h = 13);                  // screw pilots
}
// bosses are added back inside the bay
module base_part() {
    base();
    difference() {
        for (p = BOSS) at_xy(p, PL_Z[1]) cylinder(d = 7, h = BAY_TOP - PL_Z[1] + E);
        for (p = BOSS) at_xy(p, PL_Z[1] - 1) cylinder(d = 2.7, h = 13);
    }
}

// ===================================================================== PLATE
// Printed bottom down. 100 % infill: the stick hangs from its cord bar.
FOOT = [[25, 0], [28.5, 0], [28.5, 2], [28.9, 3], [24.6, 3], [25, 2]];   // dovetail foot ring
module plate() difference() {
    union() {
        translate([0, 0, PL_Z[0]]) linear_extrude(PL_Z[1] - PL_Z[0]) hex2d();
        ring(25.6, 26.2, PL_Z[1] - E, PL_Z[1] + 2);                         // locating lip
        ring(POCKET_R, POCKET_R + 2, PL_Z[1] - E, 16 + E);                      // cord pocket wall
        translate([0, 0, 16]) cylinder(r = POCKET_R + 2, h = 2);             // roof = IMU shelf
        translate([-10.5, -4, PL_Z[0]]) cube([21, 8, 7]);                    // cord bar
        translate([0, XIAO_Y, 0]) ccube([20.3, 7.6, 8], PL_Z[1] - E);        // XIAO cradle
        translate([0, SW_Y, 0]) ccube([18.6, 13.6, 7.5 - PL_Z[0]], PL_Z[0]); // rocker frame
        for (a = MAG_A) at_xy(polar(MAG_R, a), PL_Z[1] - E) cylinder(d = MAG[0] + 3, h = MAG_Z[1] - PL_Z[1] + 0.6);  // magnet collars
    }
    // magnets: pressed in from above before the electronics, 0.4 mm skin underneath
    for (a = MAG_A) at_xy(polar(MAG_R, a), MAG_Z[0]) cylinder(d = MAG[0] + 0.3, h = 10);
    // cord pocket, open underneath, the bar spans it
    difference() {
        translate([0, 0, PL_Z[0] - 1]) cylinder(r = POCKET_R, h = 16 - PL_Z[0] + 1);
        translate([-10.5, -4, PL_Z[0] - 2]) cube([21, 8, 9]);
    }
    // XIAO: board slot, USB-C opening, cable counterbore
    translate([0, XIAO_Y, PL_Z[1]]) ccube([17.9, 4.9, 10], 0);
    at_xy(USB_C) ccube([9.4, 3.7, 10], PL_Z[0] - 1);
    at_xy(USB_C) ccube([12.5, 7.5, 1.8 + 1], PL_Z[0] - 1);
    // rocker: bezel recess from below, snap-in hole through a 1.5 mm panel
    translate([0, SW_Y, 0]) {
        ccube([15.6, 10.6, 6 - PL_Z[0] + 1], PL_Z[0] - 1);
        ccube([13.6, 9.2, 10], PL_Z[0]);
    }
    // screws: M3 x 10 pan head, counterbored 1 mm (head stays above the foot ring)
    for (p = BOSS) at_xy(p) {
        translate([0, 0, PL_Z[0] - 1]) cylinder(d = 3.4, h = 10);
        translate([0, 0, PL_Z[0] - 1]) cylinder(d = 6.6, h = 2);
    }
    // foot ring dovetail
    rotate_extrude($fa = 1) polygon([[25, PL_Z[0] - 1], [28.5, PL_Z[0] - 1], [28.5, 2], [28.9, 3],
                                     [24.6, 3], [25, 2]]);
}
module foot() rotate_extrude($fa = 1) polygon(FOOT);

// ===================================================================== DIFFUSER
// Two identical tubes, printed upright: natural PETG, 100 % infill (6 walls).
module tube(z0) ring(TUBE_R[0], TUBE_R[1], z0, z0 + TUBE_L);
module tubes() for (z = TUBE_Z) tube(z);

// Black ring between the tubes: the lower tube seats in its groove, the upper
// one slips over its spigot, three ribs ride on the PVC between the strips.
JOINT = [[16, 155], [19.3, 155], [19.3, 157], [22.2, 157], [22.2, 155], [23, 155], [23, 163],
         [19.3, 163], [19.3, 167], [17.1, 167], [17.1, 163], [16, 163]];
module joint() {
    rotate_extrude($fa = 1) polygon(JOINT);
    for (a = RIB_A) rotate(a) translate([PVC_OR + 0.1, -2, JOINT_Z[0]]) cube([16.05 - PVC_OR - 0.1, 4, 8]);
}

// ===================================================================== CROWN
// Natural TPU band: spigot into the upper tube, bumper ring, seat for the cap.
BAND = [[17.5, 272.5], [19.4, 272.5], [19.4, 275.5], [24, 275.5], [25, 276.5], [25, 298.5],
        [24, 299.5], [22, 299.5], [22, 295.5], [20, 293.5], [20, 291.5], [22, 291.5], [22, 282],
        [17.5, 277.5]];
module band() rotate_extrude($fa = 1) polygon(BAND);

// One natural-PETG part, printed cap down with a swap to black at 1.0 mm:
// the black face shows a natural V that the strip ends light from below.
CROWN = [[0, 257], [10.3, 257], [10.3, 272], [PVC_OR, 272], [PVC_OR, 293.5], [19.8, 293.5],
         [21.8, 295.5], [21.8, CROWN_TOP], [0, CROWN_TOP]];
module crown() difference() {
    rotate_extrude($fa = 1) polygon(CROWN);
    translate([0, 0, CROWN_TOP - 1]) linear_extrude(2) scale(V_SCALE) v_glyph();
}
module crown_skin() intersection() { crown(); translate([0, 0, CROWN_TOP - 1]) cylinder(r = 30, h = 2); }
module crown_body() difference() { crown(); translate([0, 0, CROWN_TOP - 1]) cylinder(r = 30, h = 2); }
module v_inlay() translate([0, 0, CROWN_TOP - 1]) linear_extrude(0.3) scale(V_SCALE) v_glyph();

module spacer() ring(9.1, 10.3, SPACER_Z[0], SPACER_Z[1]);        // 1.2 mm wall: 3 perimeters

// ===================================================================== BOUGHT PARTS (ghosts)
module pvc() difference() {
    ring(PVC_IR, PVC_OR, PVC_Z[0], PVC_Z[1]);
    along_x(1.7, -20, 20, BOLT_Z);
}
module strips_c() for (a = STRIP_A) rotate(a - 25.75) children();
// 12 mm wide strip = 51.5 deg of the pipe
module strip_set() strips_c() translate([0, 0, STRIP_Z[0]]) rotate_extrude(angle = 51.5, $fa = 1)
    translate([PVC_OR + 0.06, 0]) square([2, STRIP_Z[1] - STRIP_Z[0]]);
module battery() translate([0, 0, BAT_Z[0]]) cylinder(d = 18.8, h = BAT_Z[1] - BAT_Z[0]);
module bolt() {
    along_x(1.5, -17.5, 17.5, BOLT_Z);
    along_x(2.75, 17.5, 20.5, BOLT_Z);
    translate([-15, 0, BOLT_Z]) rotate([0, -90, 0]) rotate(30) cylinder(r = 3.15, h = 2.4, $fn = 6);
}
module screws() for (p = BOSS) at_xy(p) {
    translate([0, 0, 1.35]) cylinder(d = 5.6, h = 1.65);
    translate([0, 0, 3]) cylinder(d = 3, h = 10);
}
module xiao() {
    translate([0, XIAO_Y, 0]) ccube([17.5, 4.5, 21], PL_Z[1]);
    at_xy(USB_C) ccube([8.9, 3.2, 7.4], PL_Z[1] - 1);                 // USB-C overhangs 1 mm
}
module imu() ccube([21.2, 16.4, 2.5], 18);                             // GY-521 on the roof
module rocker() translate([0, SW_Y, 0]) {
    ccube([15, 10, 1.5], 6 - 1.5);                                     // bezel
    ccube([12, 7.5, 1.5], 6 - 3);                                      // rocker face
    ccube([13, 8.6, 10.5], 7.5);                                       // body
    for (x = [-3.5, 3.5]) translate([x, 0, 0]) ccube([0.8, 4.8, 5], 18);
}

module magnets() for (a = MAG_A) at_xy(polar(MAG_R, a), MAG_Z[0]) cylinder(d = MAG[0], h = MAG[1]);

// ===================================================================== GRASS PAD
// The stick stands on it; the pad is what touches the grass. Three landscape
// staples hold it flat. The washer sealed inside holds the plate's magnets.
// Printed flat side down, with a pause to drop the washer in (see README).
POCKET = [2.4, 1.6];                                      // pad, pad_thin
WASH_Z = [-PAD_SKIN - POCKET[0], -PAD_SKIN];              // washer pocket (pad.stl)
module staple_c() for (a = STAPLE_A) rotate(a) translate([STAPLE_R, 0, 0]) children();
module pad(depth = POCKET[0]) difference() {
    union() {
        hull() {
            translate([0, 0, -PAD_T]) linear_extrude(PAD_T - 1) hex2d(PAD_RI, PAD_RC);
            translate([0, 0, -1 - E]) linear_extrude(1 + E) offset(delta = -1) hex2d(PAD_RI, PAD_RC);
        }
        translate([0, 0, -E]) cylinder(r1 = PAD_BOSS[0] + PAD_BOSS[1], r2 = PAD_BOSS[0], h = PAD_BOSS[1] + E);
    }
    translate([0, 0, -PAD_SKIN - depth]) cylinder(d = WASH[0] + 0.8, h = depth);          // sealed washer pocket
    ring(31, 32.2, -0.6, 1);                                                                 // target ring
    staple_c() {
        ccube([3.6, STAPLE_W + 3.6, 3.2 + 1], -3.2);                                         // crown sits flush
        for (y = [-1, 1]) translate([0, y * STAPLE_W / 2, -PAD_T - 1]) cylinder(d = 4, h = PAD_T + 2);
    }
}
module pad_washer() translate([0, 0, WASH_Z[1] - WASH[2]]) difference() {
    cylinder(d = WASH[0], h = WASH[2]);
    translate([0, 0, -1]) cylinder(d = WASH[1], h = WASH[2] + 2);
}
module staples() staple_c() {
    translate([-1.5, -STAPLE_W / 2 - 1.5, -3.1]) cube([3, STAPLE_W + 3, 3]);                // crown
    for (y = [-1, 1]) translate([0, y * STAPLE_W / 2, -150]) cylinder(d = 3, h = 147);    // legs
}

// ===================================================================== RIG KIT
// Bar coordinates: 1.6 in bar along X at y 0, z 0. The stick hangs upside
// down: z_rig = -z_stick - RIG_DROP, so its foot is 135 mm under the bar axis.
RIG_DROP = 135;
BAR_R = 20.32;
module rig_bar() along_x(BAR_R, -300, 300, 0);
module rig_dring() hull() { translate([0, -108]) circle(r = 6); translate([0, -80]) circle(r = 4.5); }
module rig_carabiner() rotate([90, 0, 0]) linear_extrude(3.6, center = true)
    difference() { offset(r = 1.8) rig_dring(); rig_dring(); }
module yz_band(w = 4) rotate([90, 0, 90]) linear_extrude(w, center = true)
    difference() { offset(r = 4) children(); children(); }
module rig_cord() {
    // loop round the rig bar (girth hitch shown as a plain loop)
    yz_band() hull() { circle(r = BAR_R + 0.1); translate([0, -74.6]) circle(r = 2.6); }
    // tail loop: through the carabiner and round the plate's cord bar
    bz = -(PL_Z[0] + 3.5) - RIG_DROP;
    yz_band() hull() {
        translate([0, -114.9]) circle(r = 2.6);
        translate([0, bz]) offset(r = 0.6) square([8.2, 7.2], center = true);
    }
}

// ===================================================================== print poses
module flip(ztop) translate([0, 0, ztop]) rotate([180, 0, 0]) children();
module drop(z0) translate([0, 0, -z0]) children();

module printable(p) {
    if (p == "base")   { if (print_orient) flip(B_TOP) base_part(); else base_part(); }
    if (p == "plate")  { if (print_orient) drop(PL_Z[0]) plate(); else plate(); }
    if (p == "tube")   { if (print_orient) drop(TUBE_Z[0]) tube(TUBE_Z[0]); else tubes(); }
    if (p == "tube_test") ring(TUBE_R[0], TUBE_R[1], 0, 20);    // 20 mm diffuser test ring
    if (p == "joint")  { if (print_orient) drop(JOINT_Z[0]) joint(); else joint(); }
    if (p == "crown")  { if (print_orient) flip(CROWN_TOP) crown(); else crown(); }
    if (p == "spacer") { if (print_orient) drop(SPACER_Z[0]) spacer(); else spacer(); }
    if (p == "band")   { if (print_orient) flip(CROWN_TOP) band(); else band(); }
    if (p == "foot")   foot();
    if (p == "pad")    { if (print_orient) drop(-PAD_T) pad(); else pad(); }
    if (p == "pad_thin") { if (print_orient) drop(-PAD_T) pad(POCKET[1]); else pad(POCKET[1]); }
}

// ===================================================================== select
if (part == "assembly") {
    base_part(); plate(); tubes(); joint(); crown(); spacer(); band(); foot();
    %pvc(); %strip_set(); %battery(); %bolt(); %screws(); %xiao(); %imu(); %rocker(); %magnets();
}
if (part == "assembly_grass") { pad(); %pad_washer(); %staples(); }
printable(part);
if (part == "tube_lo")       tube(TUBE_Z[0]);
if (part == "tube_hi")       tube(TUBE_Z[1]);
if (part == "crown_skin")    crown_skin();
if (part == "crown_body")    crown_body();
if (part == "v_inlay")       v_inlay();
if (part == "pvc")           pvc();
if (part == "strips")        strip_set();
if (part == "battery")       battery();
if (part == "bolt")          bolt();
if (part == "screws")        screws();
if (part == "xiao")          xiao();
if (part == "imu")           imu();
if (part == "rocker")        rocker();
if (part == "magnets")       magnets();
if (part == "pad_washer")    pad_washer();
if (part == "staples")       staples();
if (part == "rig_bar")       rig_bar();
if (part == "rig_carabiner") rig_carabiner();
if (part == "rig_cord")      rig_cord();
