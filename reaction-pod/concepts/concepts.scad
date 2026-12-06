// Ninja-rig touch targets: two full mock-ups and two lean (about $20-22) ones. Units mm, Z up.
//
//   Touch Bell  The reaction pod on a magnetic plinth. A groove under the plinth
//               seats on a 1.6 in steel rig bar (magnets + strap), and the flat
//               underside sits on the ground. Adds an underglow ring.
//   Light Gate  A 0.9 m glowing pole with a lit head you touch. Stands in a
//               weighted foot (or on a rebar stake), or hangs from the rig bar
//               in a snap-on magnetic clamp.
//   Lean Bell   A smaller standalone dome with its own groove, 4 magnets and a strap.
//   Lean Stick  A 43 cm light stick on a rebar stake, or hung head-down from a cord.
//
// Mock-up level: outer shapes, mounts, light zones and where the parts go.
// Render one part:  openscad -o out.stl -D 'part="bell_plinth"' concepts/concepts.scad

use <../cad/pod.scad>   // v_glyph()

part = "bell_plinth";
$fa = 2; $fs = 0.5;
E = 0.01;

// ------------------------------------------------------------------ shared
BAR_D  = 40.64;  BAR_R = BAR_D / 2;     // 1.6 in steel rig bar
LINER  = 1.0;                           // TPU liner in every bar groove (grip, no scratches)
BORE_R = BAR_R + 0.3 + LINER;           // 21.62
MAG_D  = 10;  MAG_H = 3;                // same 10 x 3 discs as the pod

module ring(r1, r2, z0, z1) translate([0, 0, z0]) difference() {
    cylinder(r = r2, h = z1 - z0);
    translate([0, 0, -E]) cylinder(r = r1, h = z1 - z0 + 2*E);
}
module ccube(s, z0) translate([-s[0]/2, -s[1]/2, z0]) cube(s);
// 2D shape drawn in the (y, z) plane, extruded along X, centred
module yz_extrude(len) rotate([90, 0, 90]) linear_extrude(len, center = true) children();
module along_x(r, len, z) translate([0, 0, z]) rotate([0, 90, 0]) cylinder(r = r, h = len, center = true);
module bar_ring(r1, r2, len, z) difference() { along_x(r2, len, z); along_x(r1, len + 2, z); }

// =================================================================== TOUCH BELL
// Pod coordinates: the pod's base underside is at z 1.5.
P_TOP  = 1.5;   P_BOT = -22;            // plinth adds 23.5 mm under the pod
B_GZ   = P_BOT + 10.5 - BORE_R;         // groove axis: 10.5 mm deep, 118 deg wrap
BELL_BAR_Z = B_GZ + 0.3;                // bar centre when seated on the liner
B_MAG  = [for (x = [-40, -20, 20, 40]) for (a = [-32, 32]) [x, a]];   // 8 magnets
B_SLOT = 25;                            // strap slots either side of the groove
B_SCREW = [for (a = [30, 150, 270]) [48 * cos(a), 48 * sin(a)]];     // the pod's 3 screws, now M3 x 35
B_USB  = 150;  B_SW = 45;               // side port and power switch angles
PL = [[0, P_TOP], [63, P_TOP], [63, -1.5], [60.5, -4], [55.5, -4], [55.5, -10],
      [57.5, -10], [57.5, -20.2], [55.7, P_BOT], [0, P_BOT]];
UG = [[55.5, -4], [60.5, -4], [59, -10], [55.5, -10]];               // underglow diffuser

module bell_plinth() difference() {
    union() {
        rotate_extrude($fa = 1) polygon(PL);
        ring(54.5, 58.5, P_TOP - E, P_TOP + 1.7);                 // keys into the pod's foot groove
    }
    difference() {                                                // underglow light box
        ring(44, 55.5 + E, -10, -4);
        for (p = B_SCREW) translate([p[0], p[1], -11]) cylinder(d = 7, h = 8);
    }
    along_x(BORE_R, 200, B_GZ);                                   // bar groove
    for (m = B_MAG) translate([m[0], 0, B_GZ]) rotate([m[1], 0, 0])
        translate([0, 0, BORE_R - E]) cylinder(d = MAG_D + 0.3, h = MAG_H + 0.4);
    for (s = [-1, 1]) translate([0, s * B_SLOT, P_BOT - 1])         // strap slots
        ccube([27, 3.5, -4.5 - P_BOT + 1], 0);
    translate([0, 0, -8]) ccube([27, 2 * B_SLOT + 3.5, 3.5], 0);   // strap tunnel over the groove
    for (p = B_SCREW) translate([p[0], p[1], P_BOT - 1]) {
        cylinder(d = 3.4, h = 30, $fn = 24);
        cylinder(d = 6.6, h = 5, $fn = 32);
    }
    rotate(B_USB) translate([58, 0, 0]) ccube([10, 9.5, 4], -17.5); // USB-C panel port
    rotate(B_SW)  translate([58, 0, 0]) ccube([10, 10, 4.5], -17.75); // power switch
}
module bell_ring() rotate_extrude($fa = 1) polygon(UG);
module bell_liner() intersection() {
    bar_ring(BORE_R - LINER, BORE_R, 104, B_GZ);
    translate([0, 0, P_BOT]) ccube([104, 100, 30], 0);
}
module bell_strap2d() {
    t = 1.5;
    module H() hull() {
        translate([0, BELL_BAR_Z]) circle(r = BAR_R);
        for (s = [-1, 1]) translate([s * B_SLOT, P_BOT]) circle(r = 0.05);
    }
    intersection() {
        difference() { offset(r = t) H(); H(); }
        translate([-100, P_BOT - 100]) square([200, 100]);
    }
    for (s = [-1, 1]) translate([s > 0 ? B_SLOT : -B_SLOT - t, P_BOT - E]) square([t, -5.5 - P_BOT]);
    translate([-B_SLOT - t, -7]) square([2 * B_SLOT + 2 * t, t]);
}
module bell_strap() yz_extrude(25) bell_strap2d();
module bell_strip() difference() {                                // underglow strip, 144/m
    ring(44, 46, -9.5, -4.5);
    for (p = B_SCREW) translate([p[0], p[1], -11]) cylinder(d = 7, h = 8);
}
module bell_magnets() for (m = B_MAG) translate([m[0], 0, B_GZ]) rotate([m[1], 0, 0])
    translate([0, 0, BORE_R + 0.2]) cylinder(d = MAG_D, h = MAG_H);
module bell_usb() rotate(B_USB) translate([53, 0, 0]) ccube([9, 8.9, 3.3], -17.15);
module bell_switch() rotate(B_SW) translate([54, 0, 0]) ccube([8, 8.6, 3.6], -17.3);

// =================================================================== LIGHT GATE
// Pole coordinates: the bottom of the PVC is z 0, the head is on top.
PVC_OD = 26.7;  PVC_ID = 20.9;  PVC_TOP = 810;   // 3/4 in Schedule 40, as on the timing gate
SLV_R  = 24;    SLV_W  = 1.8;                    // translucent sleeves, Ø48
COL_R  = 25.5;                                   // black collars, Ø51
S0 = 58;  SEG = 180;  SEGP = 190;  NSEG = 4;     // sleeves z 58 -> 808 (top one tucks into the head)
H0 = 800;                                        // head bottom; head is Ø70 x 78
STRIP_ANG = [90, 210, 330];                      // 3 strips round the pole
// head: lower shell, the band ring as the middle wall, upper shell; joined inside by the strip land
HEAD_LO = [[24.2, H0], [27, H0], [27, 810], [35, 822], [35, 834], [22, 834], [22, 832],
           [33, 832], [33, 822.6], [25, 810.6], [24.2, 810.6]];
HEAD_UP = [[22, 850], [35, 850], [35, 874], [33, 878], [31.6, 878], [31.6, 874], [30.5, 874],
           [30.5, 852], [22, 852]];

module gate_pvc() ring(PVC_ID / 2, PVC_OD / 2, 0, PVC_TOP);
module gate_sleeves() for (k = [0 : NSEG - 1]) ring(SLV_R - SLV_W, SLV_R, S0 + k * SEGP, S0 + k * SEGP + SEG);
module collar(z0, z1) {                                           // clears the strips, 3 ribs to the PVC
    ring(16.4, COL_R, z0, z1);
    for (a = [30, 150, 270]) rotate(a) translate([PVC_OD / 2, -2, z0]) cube([3.2, 4, z1 - z0]);
}
module gate_collars() {
    collar(45, S0);
    for (k = [0 : NSEG - 2]) collar(S0 + k * SEGP + SEG, S0 + (k + 1) * SEGP);
}
module gate_tpu() rotate_extrude($fa = 2) polygon([
    [PVC_OD / 2 + 0.1, 0], [19, 0], [19, 24], [21, 24.5], [21, 26.5], [19, 27], [19, 30], [21, 30.5],
    [21, 32.5], [19, 33], [19, 36], [21, 36.5], [21, 38.5], [19, 39], [19, 45], [PVC_OD / 2 + 0.1, 45]]);
module gate_head() difference() {
    union() {
        rotate_extrude($fa = 1) polygon(HEAD_LO);
        rotate_extrude($fa = 1) polygon(HEAD_UP);
        ring(22, 24, 832 + E, 852 - E);                               // band strip land
        ring(22, 24, 860, 875);                                       // tower under the cap
        translate([0, 0, 808]) cylinder(r = 24.3, h = 2.6);           // floor (PVC passes through)
    }
    translate([0, 0, 800]) cylinder(r = PVC_OD / 2 + 0.2, h = 12);
    rotate(180) translate([33, 0, 0]) ccube([6, 9.5, 4], 826);        // USB-C port
    rotate(0)   translate([33, 0, 0]) ccube([6, 10, 4.5], 825.75);    // power switch
}
module gate_band() ring(32.6, 35, 834, 850);
module gate_halo() ring(25.6, 31.5, 875, 878);
module gate_cap() difference() {
    translate([0, 0, 875]) cylinder(r = 25.4, h = 3);
    translate([0, 0, 877]) linear_extrude(2) scale(0.5) v_glyph();
    translate([0, 3, 870]) cylinder(d = 6, h = 10);                   // sensor window
}
module gate_vinlay() translate([0, 0, 877]) linear_extrude(0.3) scale(0.5) v_glyph();
module gate_strips() for (a = STRIP_ANG) rotate(a) translate([PVC_OD / 2, -5, 60]) cube([2, 10, 744]);
module gate_hstrips() { ring(24, 26, 837, 847); ring(24, 26, 863, 873); }
module gate_battery() ccube([10, 34, 50], 812);                       // 103450, 2000 mAh
module gate_xiao() translate([-11.75, 0, 0]) ccube([4.5, 17.5, 21], 840);
module gate_prox() translate([0, 3, 0]) ccube([13.3, 10.5, 2.8], 872);
module gate_usb() rotate(180) translate([30, 0, 0]) ccube([8, 8.9, 3.3], 826.35);
module gate_switch() translate([30, 0, 0]) ccube([8, 8.6, 3.6], 826.2);

// Ground foot (pole coordinates). Hollow: fill with about 1.5 kg of sand.
FOOT = [[0, -30], [104, -30], [108, -26.5], [106, -23], [58, -7], [27, -3], [27, 20],
        [19.2, 20], [19.2, 0], [0, 0]];                                // Ø216: fits the 220 mm bed
module gate_foot() difference() {
    rotate_extrude($fa = 1) polygon(FOOT);
    rotate_extrude($fa = 1) translate([76, -13.0]) circle(r = 1.2);  // grid lines
    rotate_extrude($fa = 1) translate([92, -18.0]) circle(r = 0.9);
}

// Rig clamp (bar coordinates: bar along X at y 0, z 0). The pole hangs below.
CL_W = 52;  CL_BOT = -56;  CL_SOCK = 20;
G_MAG = [for (x = [-14, 14]) for (a = [152, 208]) [x, a]];          // 4 magnets
module clamp2d() intersection() {
    hull() { circle(r = 27); translate([-26, CL_BOT]) square([52, 1]); }
    translate([-50, -100]) square([100, 108]);                        // flat top at z 8: snap opening
}
module gate_clamp() difference() {
    union() {
        yz_extrude(CL_W) clamp2d();
        translate([0, 0, CL_BOT - CL_SOCK]) cylinder(r = 26, h = CL_SOCK + E);
    }
    along_x(BORE_R, CL_W + 2, 0);
    translate([0, 0, CL_BOT - CL_SOCK - 1]) cylinder(r = 19.2, h = CL_SOCK + 1);
    translate([0, 0, -36]) ccube([27, 60, 3.5], 0);                  // strap tunnel
    for (m = G_MAG) translate([m[0], 0, 0]) rotate([m[1], 0, 0])
        translate([0, 0, BORE_R - E]) cylinder(d = MAG_D + 0.3, h = MAG_H + 0.4);
}
module gate_cliner() intersection() {
    bar_ring(BORE_R - LINER, BORE_R, CL_W, 0);
    translate([0, 0, -30]) ccube([CL_W, 60, 38], 0);
}
module gate_strap() yz_extrude(25) gate_strap2d();
module gate_strap2d() {
    t = 1.5;
    module H() hull() { clamp2d(); circle(r = BAR_R); }
    intersection() {
        difference() { offset(r = t) H(); H(); }
        translate([-100, -35]) square([200, 200]);
    }
    translate([-26 - t, -35]) square([52 + 2 * t, t]);
}
module gate_cmagnets() for (m = G_MAG) translate([m[0], 0, 0]) rotate([m[1], 0, 0])
    translate([0, 0, BORE_R + 0.2]) cylinder(d = MAG_D, h = MAG_H);

// Strap round the bar (2D, y-z plane): up through two slots, across a tunnel at tz.
module strap2d(slot, bot, barz, tz, t = 1.5) {
    module H() hull() {
        translate([0, barz]) circle(r = BAR_R);
        for (s = [-1, 1]) translate([s * slot, bot]) circle(r = 0.05);
    }
    intersection() {
        difference() { offset(r = t) H(); H(); }
        translate([-100, bot - 100]) square([200, 100]);
    }
    for (s = [-1, 1]) translate([s > 0 ? slot : -slot - t, bot - E]) square([t, tz + t / 2 - bot]);
    translate([-slot - t, tz - t / 2]) square([2 * slot + 2 * t, t]);
}

// =================================================================== LEAN TOUCH BELL
// Its own small dome, no pod underneath: about $21.50. Base underside is z 0. Ø117 x 42.
// 60/m strip: 16 LEDs in the side band, 12 under the top ring.
LB_F     = 16;                           // top of the base = floor of the light space
LB_GZ    = 10.5 - BORE_R;                // groove axis: same 118 deg wrap as the full bell
LB_BAR_Z = LB_GZ + 0.3;
LB_MAG   = [for (x = [-25, 25]) for (a = [-32, 32]) [x, a]];   // 4 magnets
LB_SLOT  = 26.5;                         // 20 mm strap
LB_XIAO  = [22, 22];  LB_SW = [-20, 24];  LB_BAT = [0, -8];
LB_TOP   = [[32, 28], [58, 28], [58, 30.5], [52.5, 41.2], [52.5, 42], [44.2, 42], [44.2, 40.5],
            [45.8, 40.5], [45.8, 29.8], [34, 29.8], [34, 39], [32, 39]];

module lb_base() difference() {
    union() {
        rotate_extrude($fa = 1) polygon([[0, 0], [54, 0], [55.5, 1.5], [55.5, 14.5], [58, 14.5],
                                         [58, LB_F], [0, LB_F]]);
        ring(39.5, 41.5, LB_F - E, 28);                             // side strip land
    }
    along_x(BORE_R, 200, LB_GZ);                                    // bar groove
    for (m = LB_MAG) translate([m[0], 0, LB_GZ]) rotate([m[1], 0, 0])
        translate([0, 0, BORE_R - E]) cylinder(d = MAG_D + 0.3, h = MAG_H + 0.4);
    for (s = [-1, 1]) translate([0, s * LB_SLOT, -1]) ccube([22, 3.5, 15], 0);   // strap slots
    translate([0, 0, 11.5]) ccube([22, 2 * LB_SLOT + 3.5, 2.5], 0);            // strap tunnel
    translate([LB_XIAO[0], LB_XIAO[1], 1]) ccube([18, 4.9, 16], 0);  // XIAO stands in a slot, USB-C down
    translate([LB_XIAO[0], LB_XIAO[1], -1]) ccube([9.5, 4.5, 3], 0); // USB-C through the underside
    translate([LB_SW[0], LB_SW[1], 1.5]) ccube([8.8, 3.8, 16], 0);  // switch pocket
    translate([LB_SW[0], LB_SW[1], -1]) ccube([5, 2.4, 3], 0);      // recessed lever slot
}
module lb_bumper() difference() {
    rotate_extrude($fa = 1) polygon([[55.5, 1.5], [58, 1.5], [58.5, 3], [58.5, 13], [58, 14.5], [55.5, 14.5]]);
    along_x(BORE_R, 200, LB_GZ);
}
module lb_band() ring(56, 58, LB_F, 28);
module lb_top() rotate_extrude($fa = 1) polygon(LB_TOP);
module lb_halo() ring(36, 44.2, 40.5, 42);
module lb_cap() difference() {
    translate([0, 0, 39]) cylinder(r = 35.8, h = 3);
    translate([0, 0, 41]) linear_extrude(2) scale(0.62) v_glyph();
    translate([0, 3.7, 35]) cylinder(d = 7, h = 10);                // sensor window
}
module lb_vinlay() translate([0, 0, 41]) linear_extrude(0.3) scale(0.62) v_glyph();
module lb_sstrip() ring(41.5, 43.5, 17, 27);                        // 16 LEDs
module lb_tstrip() ring(34.1, 35.7, 31, 38);                        // 12 LEDs
module lb_liner() intersection() {
    bar_ring(BORE_R - LINER, BORE_R, 102, LB_GZ);
    ccube([102, 100, 20], 0);
}
module lb_strap() yz_extrude(20) strap2d(LB_SLOT, 0, LB_BAR_Z, 12.75);
module lb_magnets() for (m = LB_MAG) translate([m[0], 0, LB_GZ]) rotate([m[1], 0, 0])
    translate([0, 0, BORE_R + 0.2]) cylinder(d = MAG_D, h = MAG_H);
module lb_battery() translate([LB_BAT[0], LB_BAT[1], 0]) ccube([50, 34, 6], LB_F);   // 603450
module lb_xiao() translate([LB_XIAO[0], LB_XIAO[1], 0]) ccube([17.5, 4.5, 21], 1);
module lb_prox() translate([0, 3.7, 0]) ccube([13.3, 10.5, 2.8], 35.5);
module lb_switch() translate([LB_SW[0], LB_SW[1], 0]) {
    ccube([8.6, 3.6, 3.6], 1.6);
    ccube([1.6, 1.5, 1.3], 0.3);                                    // lever, flush with the underside
}

// =================================================================== LEAN LIGHT STICK
// A 43 cm light stick: about $22. Pole coordinates: the bottom of the PVC is z 0.
// Two 60/m strips back to back on the PVC, each running up into the crown: 42 LEDs.
LS_TOP  = 352;                                     // PVC length
LS_T    = [[20, 182], [188, 350]];                 // two Ø60 translucent tube segments
LS_HEAD = [[25.7, 382], [32, 382], [32, 418], [29.5, 421], [25.7, 421]];
LS_XZ   = 408.6;                                   // XIAO lies flat on the battery
LS_HANG = -80;                                     // on the rig it hangs head down, z 0 80 mm under the bar

module ls_pvc() ring(PVC_ID / 2, PVC_OD / 2, 0, LS_TOP);
module ls_tube() for (t = LS_T) ring(29, 30, t[0], t[1]);
module ls_joint() {
    ring(16.4, 31.5, 182, 188);
    for (a = [90, 270]) rotate(a) translate([PVC_OD / 2, -2, 182]) cube([3.2, 4, 6]);
}
module ls_endcap() difference() {
    rotate_extrude($fa = 1) polygon([[6.8, -10], [30.5, -10], [31.5, -9], [31.5, 24], [30.2, 24],
                                     [30.2, 20], [13.45, 20], [13.45, 0], [6.8, 0]]);
    translate([0, 0, -5]) rotate([90, 0, 0]) cylinder(d = 5, h = 80, center = true);   // cord hole
}
module ls_collar() {                                    // holds the tube top, plugs into the PVC
    ring(30.2, 32, 344, 366);
    ring(7, PVC_ID / 2 - 0.1, 330, LS_TOP);
    translate([0, 0, LS_TOP]) cylinder(r = 12, h = 4);
    for (a = [90, 270]) rotate(a) {
        translate([10, -2, LS_TOP]) cube([20.5, 4, 4]);
        translate([27, 0, LS_TOP + 4 - E]) cylinder(d = 4, h = 26 + E);   // posts up to the head
    }
}
module ls_crown() ring(30, 32, 366, 382);
module ls_head() difference() {
    union() {
        rotate_extrude($fa = 1) polygon(LS_HEAD);
        ring(23.5, 25.7 + E, 415, 417);                             // cap seat
    }
    translate([0, 24.8, LS_XZ - 0.3]) ccube([18, 9.6, 4], 0);       // XIAO end
    translate([0, 30.5, LS_XZ + 0.2]) ccube([9.5, 5, 3.6], 0);      // USB-C
    translate([0, -28.85, 390]) ccube([8.8, 6.5, 4], 0);            // power switch
}
module ls_cap() difference() {
    translate([0, 0, 417]) cylinder(r = 25.5, h = 4);
    translate([0, 0, 420]) linear_extrude(2) scale(0.45) v_glyph();
    translate([0, 2.7, 412]) cylinder(d = 6, h = 10);               // sensor window
}
module ls_vinlay() translate([0, 0, 420]) linear_extrude(0.3) scale(0.45) v_glyph();
module ls_strips() for (a = [0, 180]) rotate(a) translate([PVC_OD / 2, -5, 25]) cube([2, 10, 359]);
module ls_battery() ccube([6, 34, 50], 357);                       // 603450, on edge
module ls_xiao() translate([0, 18.5, 0]) ccube([17.5, 21, 3.5], LS_XZ);
module ls_prox() translate([0, 2.7, 0]) ccube([13.3, 10.5, 2.8], 413.8);
module ls_switch() {
    translate([0, -27.5, 390.2]) ccube([8.6, 3.6, 3.6], 0);
    translate([0, -30.6, 391.2]) ccube([2, 2.6, 1.6], 0);
}
module ls_rebar() translate([0, 0, -10]) cylinder(d = 12.7, h = 210);

// Rig hanging kit, bar coordinates (bar along X at y 0, z 0). The stick's end cap is at z -70.
module ls_dring() hull() { translate([0, -41]) circle(r = 6); translate([0, -29]) circle(r = 4.5); }
module ls_carabiner() rotate([90, 0, 0]) linear_extrude(3.6, center = true)
    difference() { offset(r = 1.8) ls_dring(); ls_dring(); }
module ls_cord() {
    module H() hull() { circle(r = BAR_R); translate([0, -23.6]) circle(r = 2.3); }
    yz_extrude(3) difference() { offset(r = 3) H(); H(); }          // loop round the bar
    // bridle: through the end cap, up both sides, over the carabiner
    hull() for (s = [-1, 1]) translate([0, s * 33, -75]) sphere(r = 1.5);
    for (s = [-1, 1]) {
        hull() { translate([0, s * 33, -75]) sphere(r = 1.5); translate([0, s * 33, -68.5]) sphere(r = 1.5); }
        hull() { translate([0, s * 33, -68.5]) sphere(r = 1.5); translate([0, s * 3.7, -47.9]) sphere(r = 1.5); }
    }
    translate([0, 0, -47.9]) rotate([0, 90, 0]) rotate([0, 0, 90])
        rotate_extrude(angle = 180) translate([3.7, 0]) circle(r = 1.5);
}

// =================================================================== select
if (part == "lb_base")       lb_base();
if (part == "lb_bumper")     lb_bumper();
if (part == "lb_band")       lb_band();
if (part == "lb_top")        lb_top();
if (part == "lb_halo")       lb_halo();
if (part == "lb_cap")        lb_cap();
if (part == "lb_vinlay")     lb_vinlay();
if (part == "lb_sstrip")     lb_sstrip();
if (part == "lb_tstrip")     lb_tstrip();
if (part == "lb_liner")      lb_liner();
if (part == "lb_strap")      lb_strap();
if (part == "lb_magnets")    lb_magnets();
if (part == "lb_battery")    lb_battery();
if (part == "lb_xiao")       lb_xiao();
if (part == "lb_prox")       lb_prox();
if (part == "lb_switch")     lb_switch();
if (part == "ls_pvc")        ls_pvc();
if (part == "ls_tube")       ls_tube();
if (part == "ls_joint")      ls_joint();
if (part == "ls_endcap")     ls_endcap();
if (part == "ls_collar")     ls_collar();
if (part == "ls_crown")      ls_crown();
if (part == "ls_head")       ls_head();
if (part == "ls_cap")        ls_cap();
if (part == "ls_vinlay")     ls_vinlay();
if (part == "ls_strips")     ls_strips();
if (part == "ls_battery")    ls_battery();
if (part == "ls_xiao")       ls_xiao();
if (part == "ls_prox")       ls_prox();
if (part == "ls_switch")     ls_switch();
if (part == "ls_rebar")      ls_rebar();
if (part == "ls_carabiner")  ls_carabiner();
if (part == "ls_cord")       ls_cord();
if (part == "bell_plinth")   bell_plinth();
if (part == "bell_ring")     bell_ring();
if (part == "bell_liner")    bell_liner();
if (part == "bell_strap")    bell_strap();
if (part == "bell_strip")    bell_strip();
if (part == "bell_magnets")  bell_magnets();
if (part == "bell_usb")      bell_usb();
if (part == "bell_switch")   bell_switch();
if (part == "gate_pvc")      gate_pvc();
if (part == "gate_sleeves")  gate_sleeves();
if (part == "gate_collars")  gate_collars();
if (part == "gate_tpu")      gate_tpu();
if (part == "gate_head")     gate_head();
if (part == "gate_band")     gate_band();
if (part == "gate_halo")     gate_halo();
if (part == "gate_cap")      gate_cap();
if (part == "gate_vinlay")   gate_vinlay();
if (part == "gate_strips")   gate_strips();
if (part == "gate_hstrips")  gate_hstrips();
if (part == "gate_battery")  gate_battery();
if (part == "gate_xiao")     gate_xiao();
if (part == "gate_prox")     gate_prox();
if (part == "gate_usb")      gate_usb();
if (part == "gate_switch")   gate_switch();
if (part == "gate_foot")     gate_foot();
if (part == "gate_clamp")    gate_clamp();
if (part == "gate_cliner")   gate_cliner();
if (part == "gate_strap")    gate_strap();
if (part == "gate_cmagnets") gate_cmagnets();
