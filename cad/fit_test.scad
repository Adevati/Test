// Fit test for the two-gate timer's boxes: a 30-40 minute print that checks how
// this printer's holes and pockets come out, before printing the full boxes.
// Print in the box filament (natural PETG), flat on the bed, no supports,
// 0.2 mm layers, 3 walls.
//
//   BANK : push the end of an Anker 313 (A1229) power bank in. It should slide
//          in by hand with a little play, and not rattle.
//   LUNA : the TF-Luna stands in it on its long edge, lenses facing out
//          sideways (as it will sit behind the window). It should drop in without
//          force and not wobble.
//   Nut  : from underneath, press a 1/4"-20 hex nut into each pocket. Pick the
//          tightest one it goes into fully with a thumb or a light tap.
//   M3   : drive an M3 x 10 screw into each hole. Pick the tightest one that
//          takes it without the post splitting.
// Report the BANK and LUNA fit and the two picked numbers; the boxes use them.
include <common.scad>

$fn = 64;
plate_t = 1.6;
wall    = 1.8;

// Anker 313 (A1229): 149 x 68.1 x 14.0 mm (Anker's spec, 5.87 x 2.68 x 0.55 in)
bank_in = [69.6, 15.4];
luna_in = [luna_w + luna_clear, luna_d + luna_clear];   // 35.6 x 14.1

nut_afs   = [11.3, 11.6, 11.9];   // 1/4"-20 nut is 7/16" (11.1 mm) across flats
nut_depth = 5.8;                  // nut is 7/32" (5.6 mm) thick
boss_h    = 8;
pilots    = [2.4, 2.6, 2.8];

plate = [124, 58];

module label(t, x, y, s = 4) {
  translate([x, y, plate_t - 0.01])
    linear_extrude(0.6) text(t, size = s, halign = "center", valign = "center", font = "Liberation Sans:style=Bold");
}

module frame(inner, h) {
  difference() {
    cube([inner[0] + 2 * wall, inner[1] + 2 * wall, plate_t + h]);
    translate([wall, wall, plate_t]) cube([inner[0], inner[1], h + 1]);
  }
}

nut_x = [14, 36, 58];
pil_x = [82, 98, 114];
row_y = 40;

difference() {
  union() {
    cube([plate[0], plate[1], plate_t]);
    translate([2, 2, 0]) frame(bank_in, 10);
    translate([plate[0] - 2 - luna_in[0] - 2 * wall, 2, 0]) frame(luna_in, 8);
    for (x = nut_x) translate([x, row_y, 0]) cylinder(d = 18, h = boss_h);
    for (x = pil_x) translate([x, row_y, 0]) cylinder(d = 8, h = 10);
    // the numbers sit just in front of each post (not inside the pockets)
    for (i = [0:2]) {
      label(str(nut_afs[i]), nut_x[i], 27);
      label(str(pilots[i]), pil_x[i], 29);
    }
  }
  // nut pockets open to the bottom, with the screw hole through. (In the boxes the
  // pocket opens to the top, with a thin skin under the nut; the size is the same.)
  for (i = [0:2]) translate([nut_x[i], row_y, 0]) {
    translate([0, 0, -0.01]) cylinder(d = nut_afs[i] / cos(30), h = nut_depth, $fn = 6);
    translate([0, 0, -1]) cylinder(d = 6.8, h = boss_h + 2);
  }
  for (i = [0:2]) translate([pil_x[i], row_y, 1]) cylinder(d = pilots[i], h = 10);
}
