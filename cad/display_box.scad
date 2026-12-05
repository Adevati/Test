// Display electronics box. Hangs on the pole just under the LED panels, long
// side vertical, floor against the pole and the lid (with the START/STOP and
// MODE arcade buttons) facing you. Two box_clamps (display_frame.scad) bolt to
// its four corner tabs with M3 x 16 mm screws + nuts.
// Holds the ESP32 + 74HCT245 protoboard (top end) and the two 30 mm buttons.
//   part = "box" : print floor down, no supports.
//   part = "lid" : print flat, no supports.
// Cables: the panels' ribbon and power leads drop into the notch in the TOP
// end wall (the lid closes over them). Power-bank lead, sensor cable and
// beeper / remote wires come in through the three holes in the BOTTOM end wall.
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
      // mounting tabs on the long sides (box_clamps bolt on here)
      for (x = [8, out_x - 8 - tab], y = [-tab, out_y])
        translate([x, y, 0]) cube([tab, tab, 4]);
    }
    for (p = boss_pos) translate([p[0] + boss / 2, p[1] + boss / 2, out_z - 12]) cylinder(d = m3_pilot, h = 13);
    for (x = [pb_x0 + pb_hole_inset, pb_x0 + pb_x - pb_hole_inset],
         y = [pb_y0 + pb_hole_inset, pb_y0 + pb_y - pb_hole_inset])
      translate([x, y, 1.5]) cylinder(d = 2.2, h = floor_t + standoff_h);
    for (x = [8 + tab / 2, out_x - 8 - tab / 2], y = [-tab / 2, out_y + tab / 2])
      translate([x, y, -1]) cylinder(d = m3_clear, h = 6);
    // TOP end wall (x = 0, next to the board): notch for the ribbon + panel
    // power leads, open at the rim so the plugged-in cables just drop in
    translate([-1, yc - 18, out_z - 26]) cube([wall + 2, 36, 27]);
    // BOTTOM end wall: power-bank lead, sensor cable, beeper / remote wires
    for (dy = [-18, 0, 18])
      translate([out_x - wall - 1, yc + dy, 20]) rotate([0, 90, 0]) cylinder(d = 7, h = wall + 2);
  }
}

module lid() {
  difference() {
    cube([out_x, out_y, lid_t]);
    for (p = boss_pos) translate([p[0] + boss / 2, p[1] + boss / 2, -1]) cylinder(d = m3_clear, h = lid_t + 2);
    for (x = btn_x) translate([x, yc, -1]) cylinder(d = button_d, h = lid_t + 2);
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
