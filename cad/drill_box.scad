// Drill-to-fit gate box: just the ESP32 and the TF-Luna. The power bank rides
// outside, in a cup zip-tied to a tripod leg, and a USB cable runs up to the box.
// Nothing here depends on the parts' exact hole positions: you set each part in
// place, mark through its own holes, and drill small pilot holes yourself.
//   - the ESP32 lies pins-down on four solid posts, its antenna end against a
//     small stop. Mark through its 4 corner holes, drill, screw it down.
//   - the TF-Luna sits on the OUTSIDE of a thick front wall, on a shelf, its
//     cable plug on top. Mark through its 2 ear holes, drill, screw it on. Its
//     cable drops into a slot in the top of the wall. The lid reaches out over
//     it as a roof, with side cheeks, and closes the slot.
//   - the USB cable leaves through a slot in the back wall, also closed by the lid.
//   - a 1/4"-20 nut in a boss in the floor; the lid has four M3 screws.
//
//   part = "body"        : print upright, floor on the bed, no supports, 100 % infill
//                          (so every spot you might drill is solid plastic).
//   part = "lid"         : print top face down (letters on the bed). label = "START" / "FINISH" / "".
//   part = "bank_holder" : print upright, open end up, no supports.
//   part = "preview"     : assembled with stand-in parts. explode = lid lift (-1: no lid).
//   part = "holder_preview" : the bank holder on a tripod leg, bank in it.
//   part = "check"       : stand-in parts that overlap the printed ones (should be empty).
//   part = "step"        : assembly picture 1-6 (step = n).
include <common.scad>

part    = "preview";
label   = "";
explode = 0;
step    = 0;

// ---- Screws and the nut (from the fit test)
nut_af  = 11.6;
pilot_d = 2.6;     // lid: M3 x 10
lid_hole = 3.7;    // lid's holes for the M3 x 10: printed holes come out smaller than drawn

// ---- Bought parts, published sizes (only used for room round them)
pcb      = [51.74, 29.0, 1.6];    // ELEGOO ESP-32 USB-C
module_h = 3.2;
row_gap  = 25.64;
bank     = [14.0, 68.1, 149.1];   // Anker 313 (A1229) standing on its end: thickness, width, length
// TF-Luna, upright, its back (and ears) flat on the box's front face
lu_d     = 12.0;   lu_ring = 1.5;  lu_w = 26.65;  lu_h = 21.25;  lu_main = 17.0;  lu_step = 18.0;
lu_ear   = [30.5, 2.25, 9.0];     // ear holes apart, ear radius, ear-hole height above its bottom
lu_lens  = [10.5, 10.5, 8.8];

// ---- Box
wall    = 2.0;
fw      = 6.0;                    // front wall: thick enough for the sensor's screws
floor_t = 2.0;
in_w    = 42;
Wb      = in_w + 2 * wall;        // 46
cy      = Wb / 2;
post_z  = floor_t + 26;           // top of the board's posts = its underside: room for the wire sockets
bx0     = fw + 9;                 // the board's antenna end
usb_z   = post_z + pcb[2] + 1.6;  // middle of its USB-C socket
Lb      = bx0 + pcb[0] + 23 + wall;   // room for a USB-C plug behind it
Hb      = 38;                     // wall tops
lid_t   = 2.0;

// board posts: under its two ends, either side of the middle (the wires pass
// between them); wide enough that its holes land on them wherever they are
bp_x    = [[bx0 - 4, bx0 + 4.5], [bx0 + pcb[0] - 5, bx0 + pcb[0] - 0.5]];
bp_y    = [8, 16.5];              // from the middle
stop_h  = 1.4;                    // the stop stays below the board's top face

// sensor: shelf under it, slot above it for its cable
shelf   = [10, 3];                // how far out, how thick
s_z     = shelf[1];               // its bottom
s_top   = s_z + lu_h;
fslot   = [8, s_top + 6];         // front slot: width, bottom
bslot   = [6, usb_z - 2.5];       // back slot: width, bottom
tongue  = 4;                      // how far the lid's tongues reach down into the slots
roof    = [16, 10];               // lid's roof: how far out, side cheeks' depth

// tripod nut
nut_xy   = [44, cy];
nut_skin = 1.2;
boss     = [17, 17, 7.5];

// lid screw posts in the inside corners
cp      = 6;
cp_pts  = [for (x = [fw + cp / 2, Lb - wall - cp / 2], y = [wall + cp / 2, Wb - wall - cp / 2]) [x, y]];

// ------------------------------------------------------------------ body
module body() {
  difference() {
    union() {
      difference() {
        cube([Lb, Wb, Hb]);
        translate([fw, wall, floor_t]) cube([Lb - fw - wall, in_w, Hb]);
      }
      // shelf for the sensor, part of the floor
      translate([-shelf[0], 0, 0]) cube([shelf[0] + 0.01, Wb, shelf[1]]);
      // board posts, and the stop for its antenna end
      for (p = bp_x, s = [-1, 1]) translate([p[0], s < 0 ? cy - bp_y[1] : cy + bp_y[0], floor_t - 0.01])
        cube([p[1] - p[0], bp_y[1] - bp_y[0], post_z - floor_t + 0.01]);
      for (s = [-1, 1]) translate([bx0 - 2.5, s < 0 ? cy - bp_y[1] : cy + bp_y[0], post_z - 0.01])
        cube([2, bp_y[1] - bp_y[0], stop_h + 0.01]);
      // lid screw posts
      for (p = cp_pts) translate([p[0] - cp / 2, p[1] - cp / 2, floor_t - 0.01]) cube([cp, cp, Hb - floor_t + 0.01]);
      // nut boss
      translate([nut_xy[0] - boss[0] / 2, nut_xy[1] - boss[1] / 2, 0]) cube(boss);
    }
    // cable slots, open at the top
    translate([-1, cy - fslot[0] / 2, fslot[1]]) cube([fw + 2, fslot[0], Hb]);
    translate([Lb - wall - 1, cy - bslot[0] / 2, bslot[1]]) cube([wall + 2, bslot[0], Hb]);
    // lid pilot holes
    for (p = cp_pts) translate([p[0], p[1], Hb - 10]) cylinder(d = pilot_d, h = 11);
    // nut pocket, open to the top, thin skin underneath
    translate([nut_xy[0], nut_xy[1], 0]) {
      translate([0, 0, nut_skin]) cylinder(d = nut_af / cos(30), h = boss[2], $fn = 6);
      translate([0, 0, -1]) cylinder(d = 6.8, h = boss[2] + 2);
    }
  }
}

// ------------------------------------------------------------------ lid
module lid_assembled() {
  difference() {
    union() {
      translate([-roof[0], 0, Hb]) cube([Lb + roof[0], Wb, lid_t]);
      // side cheeks under the roof
      for (y = [0, Wb - 2]) translate([-roof[0], y, Hb - roof[1]]) cube([roof[0], 2, roof[1] + 0.01]);
      // tongues that close the cable slots down to just above the cables
      translate([0, cy - fslot[0] / 2 + 0.3, Hb - tongue]) cube([fw, fslot[0] - 0.6, tongue + 0.01]);
      translate([Lb - wall, cy - bslot[0] / 2 + 0.3, Hb - tongue]) cube([wall, bslot[0] - 0.6, tongue + 0.01]);
    }
    for (p = cp_pts) translate([p[0], p[1], Hb - 1]) {
      cylinder(d = lid_hole, h = lid_t + 2);
      // 0.4 mm chamfer on the top face: it prints on the bed, where the first layer squashes into the hole
      translate([0, 0, 1 + lid_t - 0.4]) cylinder(d1 = lid_hole, d2 = lid_hole + 0.8, h = 0.41);
    }
    if (label != "")
      translate([Lb / 2 + 4, cy, Hb + lid_t - 0.6])
        linear_extrude(1) text(label, size = 9, halign = "center", valign = "center",
                               font = "Liberation Sans:style=Bold");
  }
}
// top face down on the bed, so the cheeks and tongues point up
module lid_print() translate([roof[0], Wb, Hb + lid_t]) rotate([180, 0, 0]) lid_assembled();

// ------------------------------------------------------------------ bank holder
// a light, open cup the bank drops into, ports up. Two ribs on its back hold the
// tripod leg between them; two zip ties go through holes in the ribs and round
// the leg. Windows in the front and back walls and a big hole in the floor save
// plastic; every window has a pointed top, so nothing needs supports.
cup_in  = [bank[0] + 2.5, bank[1] + 3, 45];    // the bank stands 104 mm out of the top
cup_w   = 1.6;                                 // walls and floor: 4 lines of a 0.4 nozzle
rib     = [2.4, 9, 17];                        // thickness, how far out, gap between them (legs about 10-30 mm across)
tun_z   = [10, cup_in[2] - 8];                 // zip-tie holes
ledge   = 4;                                   // floor left round the hole: the bank stands on it
win     = [18, 23.5, 5];                       // window width, spacing, solid band above and below
function co() = cup_in + [2 * cup_w, 2 * cup_w, cup_w];
// a window in a wall: w wide, from b up to a 45-degree point at t
module window(w, b, t) polygon([[-w / 2, b], [w / 2, b], [w / 2, t - w / 2], [0, t], [-w / 2, t - w / 2]]);
module bank_holder() {
  c = co();
  difference() {
    union() {
      cube(c);
      for (s = [-1, 1]) translate([-rib[1], c[1] / 2 + s * (rib[2] / 2 + rib[0] / 2) - rib[0] / 2, 0])
        cube([rib[1] + 0.01, rib[0], c[2]]);
    }
    translate([cup_w, cup_w, cup_w]) cube([cup_in[0], cup_in[1], c[2]]);
    // floor hole
    translate([cup_w + ledge, cup_w + ledge, -1]) cube([cup_in[0] - 2 * ledge, cup_in[1] - 2 * ledge, cup_w + 2]);
    // windows: three in the front wall, two in the back (its middle carries the ribs)
    for (k = [-1, 0, 1], x = [c[0] - cup_w / 2, cup_w / 2]) if (k != 0 || x > c[0] / 2)
      translate([x, c[1] / 2 + k * win[1], 0]) rotate([90, 0, 90])
        linear_extrude(cup_w + 2, center = true) window(win[0], cup_w + win[2], c[2] - win[2]);
    // zip-tie holes through both ribs: 3.5 mm by 6 mm, pointed top
    for (z = tun_z) translate([0, c[1] / 2, z]) rotate([90, 0, 0]) linear_extrude(rib[2] + 2 * rib[0] + 2, center = true)
      polygon([[-6, -3], [-2.5, -3], [-2.5, 3], [-4.25, 4.75], [-6, 3]]);
  }
}
// where a 20 mm leg sits: on the ribs' tips
leg_d = 20;
leg_x = -rib[1] - sqrt(max(0, leg_d * leg_d / 4 - rib[2] * rib[2] / 4));

// ------------------------------------------------------------------ stand-ins
module cable(pts, d = 3.5) for (i = [0 : len(pts) - 2])
  hull() { translate(pts[i]) sphere(d = d, $fn = 12); translate(pts[i + 1]) sphere(d = d, $fn = 12); }

module sensor_part() {
  ez = s_z + lu_ear[2];
  color("#111") {
    translate([-lu_d, cy - lu_w / 2, s_z]) cube([lu_d, lu_w, lu_main]);
    translate([-lu_d, cy - lu_step / 2, s_z + lu_main - 0.01]) cube([lu_d, lu_step, lu_h - lu_main + 0.01]);
    for (s = [-1, 1]) translate([-2, 0, 0]) difference() {
      hull() {
        translate([0, cy + s * lu_ear[0] / 2, ez]) rotate([0, 90, 0]) cylinder(r = lu_ear[1], h = 2);
        translate([0, cy + s * (lu_w / 2 - 0.5) - 0.5, ez - lu_ear[1]]) cube([2, 1, 2 * lu_ear[1]]);
      }
      translate([-1, cy + s * lu_ear[0] / 2, ez]) rotate([0, 90, 0]) cylinder(d = 2.2, h = 4);
    }
  }
  color("#4a5a8a") for (s = [-1, 1]) translate([-lu_d, cy + s * lu_lens[1] / 2, s_z + lu_lens[2]])
    rotate([0, -90, 0]) cylinder(d = lu_lens[0], h = lu_ring);
  // plug on top of the step, cable up and into the front slot
  color("#e8e8e8") translate([-6, cy - 4.5, s_top]) cube([5, 9, 5]);
  color("#333") cable([[-3.5, cy, s_top + 5], [-3.5, cy, fslot[1] + 2], [fw + 3, cy, fslot[1] + 2],
                       [fw + 3, cy, floor_t + 8], [bx0 + 20, cy, floor_t + 8]], d = 2.5);
}
module board_part(plug = true) {
  b0 = [bx0, cy - pcb[1] / 2, post_z];
  color("#1a5c2e") translate(b0) cube(pcb);
  color("#999") translate(b0 + [15.3 - 9, pcb[1] / 2 - 9, pcb[2]]) cube([18, 18, module_h]);
  for (y = [(pcb[1] - row_gap) / 2, (pcb[1] + row_gap) / 2])
    color("#333") translate(b0 + [6, y - 1.27, -2.5]) cube([15 * 2.54, 2.54, 2.5]);
  color("#222") for (p = [[0, 14], [0, 13], [1, 9], [1, 8]])
    translate(b0 + [6 + p[1] * 2.54, p[0] ? (pcb[1] + row_gap) / 2 - 1.27 : (pcb[1] - row_gap) / 2 - 1.27, -2.5 - 14])
      cube([2.54, 2.54, 14]);
  if (plug) {
    color("#333") translate([bx0 + pcb[0] - 1, cy - 6.25, usb_z - 4]) cube([21, 12.5, 8]);
    color("#333") cable([[bx0 + pcb[0] + 20, cy, usb_z], [Lb + 10, cy, usb_z], [Lb + 30, cy, usb_z - 30]]);
  }
}
module screws_board() color("#9aa0a6")
  for (p = bp_x, s = [-1, 1]) translate([(p[0] + p[1]) / 2 + (p[0] < bx0 + 10 ? 0.5 : 0), cy + s * 11.5, post_z + pcb[2]])
    { cylinder(d = 3.8, h = 1.4); translate([0, 0, -6]) cylinder(d = 2, h = 6); }
module screws_sensor() color("#9aa0a6")
  for (s = [-1, 1]) translate([-2, cy + s * lu_ear[0] / 2, s_z + lu_ear[2]]) rotate([0, -90, 0])
    { cylinder(d = 3.8, h = 1.4); translate([0, 0, -6]) cylinder(d = 2, h = 6); }

module preview() {
  color("#e8e4d8") body();
  if (explode >= 0) color("#d8d2c0", explode > 0 ? 0.6 : 1) translate([0, 0, explode]) lid_assembled();
  board_part(); sensor_part(); screws_board(); screws_sensor();
}
module holder_preview() {
  c = co();
  color("#555") translate([leg_x, c[1] / 2, -30]) cylinder(d = leg_d, h = 200);
  color("#e8e4d8") bank_holder();
  color("#222") translate([cup_w + 1.25, cup_w + 1.5, cup_w]) cube(bank);
  // zip ties
  color("#f0f0f0") for (z = tun_z) translate([0, 0, z]) difference() {
    hull() { translate([-5, c[1] / 2 - 13, -2]) cube([1, 26, 4]);
             translate([leg_x, c[1] / 2, -2]) cylinder(d = leg_d + 3, h = 4); }
    hull() { translate([-4, c[1] / 2 - 12, -3]) cube([1, 24, 6]);
             translate([leg_x, c[1] / 2, -3]) cylinder(d = leg_d + 0.5, h = 6); }
  }
}
module check() {
  intersection() { union() { body(); lid_assembled(); } union() { board_part(false); sensor_part(); } }
}

// assembly pictures: this step's part lifted, in orange
module step_scene(n) {
  hi = "#f08a24";
  up = 22;
  color("#e8e4d8") body();
  color(n == 1 ? hi : "#9aa0a6") translate([nut_xy[0], nut_xy[1], nut_skin + (n == 1 ? up : 0)])
    difference() { cylinder(d = 11.1 / cos(30), h = 5.56, $fn = 6); translate([0, 0, -1]) cylinder(d = 6.35, h = 8); }
  if (n >= 2) translate([0, 0, n == 2 ? up : 0]) { board_part(false); if (n == 2) color(hi) screws_board(); else screws_board(); }
  if (n >= 3) translate([n == 3 ? -up : 0, 0, 0]) { if (n == 3) color(hi) sensor_part(); else sensor_part(); screws_sensor(); }
  if (n >= 4) color(n == 4 ? hi : "#333") {
    translate([bx0 + pcb[0] - 1, cy - 6.25, usb_z - 4]) cube([21, 12.5, 8]);
    cable([[bx0 + pcb[0] + 20, cy, usb_z], [Lb + 10, cy, usb_z], [Lb + 30, cy, usb_z - 30]]);
  }
  if (n >= 5) translate([0, 0, n == 5 ? up : 0]) {
    color(n == 5 ? hi : "#d8d2c0") lid_assembled();
    color("#9aa0a6") for (p = cp_pts) translate([p[0], p[1], Hb + lid_t + (n == 5 ? 10 : 0)]) {
      cylinder(d = 5.5, h = 2); translate([0, 0, -10]) cylinder(d = 3, h = 10);
    }
  }
}

if (part == "body") body();
else if (part == "lid") lid_print();
else if (part == "bank_holder") bank_holder();
else if (part == "holder_preview") holder_preview();
else if (part == "check") check();
else if (part == "step") step_scene(step);
else preview();

echo(str("drill box ", Lb, " x ", Wb, " x ", Hb + lid_t, " mm (+", shelf[0], " shelf, +", roof[0], " roof); ",
         "board underside ", post_z, ", USB middle ", usb_z, ", sensor ear holes ", s_z + lu_ear[2], " up"));
