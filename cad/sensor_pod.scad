// Finish-line sensor pod: a small housing for the TF-Luna alone (no ESP32).
// The sensor's cable is spliced inside to a USB extension cable that runs to
// the scoreboard. The pod's base has a socket that slides onto the top of a
// 3/4" PVC pole (or onto tripod_adapter.stl) and locks with an M3 set screw.
//   part = "body" : print ROOF DOWN on the bed (as exported), no supports.
//   part = "base" : print plate down, socket tube pointing up (as exported), no supports.
// Hardware: 4 x M3 x 10 mm screws (base into the body's corner posts, they cut
//           their own thread), 1 x M3 x 12 mm set screw + 1 x M3 nut.
include <common.scad>

part = "body";

wall     = 2.4;
roof_t   = 2.5;
boss     = 6;                        // corner posts (also the sensor's side guides)
pocket_d = luna_d + luna_clear;      // 14.1 front to back
pocket_w = luna_w + luna_clear;      // 35.6 side to side
splice   = 30;                       // room behind the sensor for the cable splice
in_x     = pocket_d + 2 + splice;
in_y     = pocket_w + 2 * boss;
in_z     = luna_h + 1.2;             // sensor + a strip of 1 mm foam tape on top
out_x    = in_x + 2 * wall;
out_y    = in_y + 2 * wall;
out_z    = in_z + roof_t;
yc       = out_y / 2;

win_w    = 31;                       // window in front of the lenses
win_h    = 16;
win_zc   = luna_h / 2;               // sensor sits on the base plate (z = 0)
hood_len = 35;                       // sun hood: keeps direct sun off the receiver lens
hood_wall = 2;
rib_x    = wall + pocket_d;          // back stop behind the sensor
cable_d  = 6.5;                      // USB-extension cable hole (back wall)

base_t   = 4;
tube_len = 40;
tube_wall = 3.5;
bore     = pvc_od + pole_clear;
tube_od  = bore + 2 * tube_wall;

post_xy = [[wall, wall], [out_x - wall - boss, wall],
           [wall, out_y - wall - boss], [out_x - wall - boss, out_y - wall - boss]];

// Modelled the right way up (open bottom at z = 0, roof on top).
module body() {
  difference() {
    union() {
      difference() {
        cube([out_x, out_y, out_z]);
        translate([wall, wall, -1]) cube([in_x, in_y, in_z + 1]);
      }
      for (p = post_xy) translate([p[0], p[1], 0]) cube([boss, boss, out_z]);
      // back stop behind the sensor, full height, with a gap for the cable
      for (s = [-1, 1])
        translate([rib_x, s > 0 ? yc + 9 : wall, 0]) cube([2, yc - 9 - wall, out_z]);
      // sun hood: roof + two sides, open underneath so rain drains away
      translate([-hood_len, yc - win_w / 2 - hood_wall, 0])
        difference() {
          cube([hood_len + wall, win_w + 2 * hood_wall, out_z]);
          translate([-1, hood_wall, -1]) cube([hood_len + 2, win_w, win_zc + win_h / 2 + 1]);
        }
    }
    // window through the front wall
    translate([-1, yc - win_w / 2, win_zc - win_h / 2]) cube([wall + 2, win_w, win_h]);
    // base-plate screw pilots
    for (p = post_xy) translate([p[0] + boss / 2, p[1] + boss / 2, -1]) cylinder(d = m3_pilot, h = 13);
    // cable hole in the back wall
    translate([out_x - wall - 1, yc, in_z / 2]) rotate([0, 90, 0]) cylinder(d = cable_d, h = wall + 2);
  }
}

// Modelled in print orientation: plate on the bed (this face touches the
// body), socket tube pointing up (it points DOWN onto the pole when fitted).
module base() {
  top = base_t + tube_len;
  screw_z = top - 8;
  difference() {
    union() {
      cube([out_x, out_y, base_t]);
      translate([out_x / 2, yc, 0]) {
        cylinder(d = tube_od, h = top);
        // set-screw boss on the back side (away from the hood)
        translate([tube_od / 2 - 4, -6, top - 15]) cube([10, 12, 15]);
      }
    }
    translate([out_x / 2, yc, 0]) {
      translate([0, 0, base_t]) cylinder(d = bore, h = tube_len + 1);
      translate([0, 0, -1]) cylinder(d = 3, h = base_t + 2);   // drain into the pole
      translate([0, 0, screw_z]) rotate([0, 90, 0]) cylinder(d = m3_clear, h = tube_od);
      translate([tube_od / 2 + 1.0, -m3_nut_af / 2, screw_z - 3.4]) cube([m3_nut_h, m3_nut_af, 20]);
    }
    // screws up into the body's corner posts
    for (p = post_xy) translate([p[0] + boss / 2, p[1] + boss / 2, -1]) cylinder(d = m3_clear, h = base_t + 2);
  }
}

if (part == "body") translate([0, out_y, out_z]) rotate([180, 0, 0]) body();   // roof down
else if (part == "base") base();
else { body(); translate([0, 0, -base_t]) mirror([0, 0, 1]) base(); }          // assembled view
