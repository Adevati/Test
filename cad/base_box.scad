// Display electronics box. Screws to the BACK of the display board (floor
// against the board). Holds the ESP32 + 74HCT245 protoboard, the buzzer, the
// START/STOP and MODE arcade buttons (30 mm), the aux jack and cable entries.
//   part = "box" : print floor down, no supports.
//   part = "lid" : print flat, no supports.
// Cables to the panels pass through the floor slot and a matching 1-1/4"
// (32 mm) hole drilled through the display board.
include <common.scad>

part = "box";

wall    = 2.4;
floor_t = 3;
lid_t   = 3;           // 30 mm arcade buttons clip into panels up to ~4 mm
in_x    = 170;
in_y    = 62;
in_z    = 45;
out_x   = in_x + 2 * wall;
out_y   = in_y + 2 * wall;
out_z   = floor_t + in_z;
yc      = out_y / 2;
boss    = 6;

pb_x0   = wall + boss + 2;
pb_y0   = (out_y - pb_y) / 2;
standoff_h = 6;

button_d = 30.2;       // 30 mm arcade button
btn_x    = [pb_x0 + pb_x + 30, pb_x0 + pb_x + 70];
tab      = 14;         // mounting tabs

boss_pos = [[wall, wall], [out_x - wall - boss, wall],
            [wall, out_y - wall - boss], [out_x - wall - boss, out_y - wall - boss]];

module box() {
  difference() {
    union() {
      difference() {
        cube([out_x, out_y, out_z]);
        translate([wall, wall, floor_t]) cube([in_x, in_y, in_z + 1]);
      }
      for (p = boss_pos) translate([p[0], p[1], 0]) cube([boss, boss, out_z]);
      for (x = [pb_x0 + pb_hole_inset, pb_x0 + pb_x - pb_hole_inset],
           y = [pb_y0 + pb_hole_inset, pb_y0 + pb_y - pb_hole_inset])
        translate([x, y, 0]) cylinder(d = 6, h = floor_t + standoff_h);
      // mounting tabs on the long sides
      for (x = [8, out_x - 8 - tab], y = [-tab, out_y])
        translate([x, y, 0]) cube([tab, tab, 4]);
    }
    for (p = boss_pos) translate([p[0] + boss / 2, p[1] + boss / 2, out_z - 12]) cylinder(d = m3_pilot, h = 13);
    for (x = [pb_x0 + pb_hole_inset, pb_x0 + pb_x - pb_hole_inset],
         y = [pb_y0 + pb_hole_inset, pb_y0 + pb_y - pb_hole_inset])
      translate([x, y, 1.5]) cylinder(d = 2.2, h = floor_t + standoff_h);
    for (x = [8 + tab / 2, out_x - 8 - tab / 2], y = [-tab / 2, out_y + tab / 2])
      translate([x, y, -1]) cylinder(d = wood_screw, h = 6);
    // floor slot for the ribbon + panel power cables (between board and buttons)
    translate([pb_x0 + pb_x + 3, yc - 16, -1]) cube([14, 32, floor_t + 2]);
    // side wall (y = 0): aux jack and the USB power cable
    translate([btn_x[1], -1, 22]) rotate([-90, 0, 0]) cylinder(d = 6.3, h = wall + 2);
    translate([btn_x[0], -1, 14]) rotate([-90, 0, 0]) cylinder(d = 6.5, h = wall + 2);
    // end wall (x = 0): local LiDAR cable
    translate([-1, yc, 30]) rotate([0, 90, 0]) cylinder(d = 6.5, h = wall + 2);
  }
}

module lid() {
  difference() {
    cube([out_x, out_y, lid_t]);
    for (p = boss_pos) translate([p[0] + boss / 2, p[1] + boss / 2, -1]) cylinder(d = m3_clear, h = lid_t + 2);
    for (x = btn_x) translate([x, yc, -1]) cylinder(d = button_d, h = lid_t + 2);
    // buzzer grille over the board
    for (i = [-2:2], j = [-2:2]) translate([pb_x0 + 52 + i * 4, yc + j * 4, -1]) cylinder(d = 2, h = lid_t + 2);
    // label grooves: one ring = START/STOP, two rings = MODE
    for (k = [0, 1]) translate([btn_x[1], yc, lid_t - 0.6]) difference() {
      cylinder(d = button_d + 8 + k * 6, h = 1);
      translate([0, 0, -1]) cylinder(d = button_d + 6 + k * 6, h = 3);
    }
    translate([btn_x[0], yc, lid_t - 0.6]) difference() {
      cylinder(d = button_d + 8, h = 1);
      translate([0, 0, -1]) cylinder(d = button_d + 6, h = 3);
    }
  }
}

if (part == "box") box();
else if (part == "lid") lid();
else { box(); translate([0, out_y + 10, 0]) lid(); }
