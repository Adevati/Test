// Gate head: holds the TF-Luna (behind a sun hood), the ESP32 on a 5x7 cm
// protoboard, the status LED and the 3.5 mm aux jack.
//   part = "body" : print upright (floor on the bed). Supports: none.
//   part = "lid"  : print with the rib pointing UP. Supports: none.
// Export one part:  openscad -D 'part="lid"' -o gate_lid.stl gate_head.scad
// Qty: 1 body + 1 lid per gate head (2 heads for a start + finish setup;
//      a 3rd body/lid makes a housing for the display's optional wired sensor).
include <common.scad>

part = "body";

wall    = 2.4;
floor_t = 3;
lid_t   = 2.5;
in_x    = 96;
in_y    = 62;
in_z    = 36;
out_x   = in_x + 2 * wall;
out_y   = in_y + 2 * wall;
out_z   = floor_t + in_z;
yc      = out_y / 2;

boss    = 6;              // lid-screw corner posts
pocket_d = luna_d + luna_clear;
pocket_w = luna_w + luna_clear;
win_w   = 31;             // window in front of the lenses
win_h   = 16;
win_zc  = floor_t + luna_h / 2;
hood_len  = 35;           // sun hood: keeps direct sun off the receiver lens
hood_wall = 2;
rib_x   = wall + pocket_d;  // back stop behind the sensor

pb_x0   = rib_x + 4;
pb_y0   = (out_y - pb_y) / 2;
standoff_h = 6;
socket_hole_off = 20;     // matches pole_socket.scad

jack_d  = 6.3;            // 3.5 mm panel jack (M6 thread)
led_d   = 5.2;

boss_pos = [[wall, wall], [out_x - wall - boss, wall],
            [wall, out_y - wall - boss], [out_x - wall - boss, out_y - wall - boss]];

module body() {
  difference() {
    union() {
      difference() {
        cube([out_x, out_y, out_z]);
        translate([wall, wall, floor_t]) cube([in_x, in_y, in_z + 1]);
      }
      // corner posts for the lid screws
      for (p = boss_pos) translate([p[0], p[1], 0]) cube([boss, boss, out_z]);
      // sun hood (solid chin underneath so it prints without supports)
      translate([-hood_len, yc - win_w / 2 - hood_wall, 0])
        cube([hood_len + wall, win_w + 2 * hood_wall, win_zc + win_h / 2 + hood_wall]);
      // sensor pocket: back stop (with cable gap) + side guides
      for (s = [-1, 1]) {
        translate([rib_x, s > 0 ? yc + 8 : yc - pocket_w / 2 - 2, floor_t])
          cube([2, pocket_w / 2 + 2 - 8, 12]);
        translate([wall, s > 0 ? yc + pocket_w / 2 : yc - pocket_w / 2 - 2, floor_t])
          cube([pocket_d, 2, 12]);
      }
      // protoboard standoffs
      for (x = [pb_x0 + pb_hole_inset, pb_x0 + pb_x - pb_hole_inset],
           y = [pb_y0 + pb_hole_inset, pb_y0 + pb_y - pb_hole_inset])
        translate([x, y, 0]) cylinder(d = 6, h = floor_t + standoff_h);
    }
    // window + hood opening
    translate([-hood_len - 1, yc - win_w / 2, win_zc - win_h / 2])
      cube([hood_len + wall + 2, win_w, win_h]);
    // lid screw pilots
    for (p = boss_pos) translate([p[0] + boss / 2, p[1] + boss / 2, out_z - 12]) cylinder(d = m3_pilot, h = 13);
    // standoff pilots
    for (x = [pb_x0 + pb_hole_inset, pb_x0 + pb_x - pb_hole_inset],
         y = [pb_y0 + pb_hole_inset, pb_y0 + pb_y - pb_hole_inset])
      translate([x, y, 1.5]) cylinder(d = 2.2, h = floor_t + standoff_h);
    // pole-socket screw holes through the floor
    for (x = [-1, 1], y = [-1, 1])
      translate([out_x / 2 + x * socket_hole_off, yc + y * socket_hole_off, -1])
        cylinder(d = m3_clear, h = floor_t + 2);
    // aux jack (side wall, above the board)
    translate([62, -1, out_z - 9]) rotate([-90, 0, 0]) cylinder(d = jack_d, h = wall + 2);
    // USB cable notch in the back wall, open to the top
    translate([out_x - wall - 1, yc - 6.5, 14]) cube([wall + 2, 13, out_z]);
    // drain holes
    for (x = [15, 88]) translate([x, yc, -1]) cylinder(d = 3, h = floor_t + 2);
  }
}

module lid() {
  difference() {
    union() {
      cube([out_x, out_y, lid_t]);
      // rib that holds the TF-Luna down in its pocket
      translate([wall + pocket_d / 2 - 4, yc - 10, 0]) cube([8, 20, lid_t + in_z - luna_h - 0.6]);
    }
    for (p = boss_pos) translate([p[0] + boss / 2, p[1] + boss / 2, -1]) cylinder(d = m3_clear, h = lid_t + 2);
    // status LED, near the back so it is visible from behind the gate
    translate([out_x - 16, yc + 16, -1]) cylinder(d = led_d, h = lid_t + 2);
  }
}

// The lid is modelled with its inside face up (print orientation).
if (part == "body") body();
else if (part == "lid") lid();
else { body(); translate([0, out_y + 10, 0]) lid(); }
