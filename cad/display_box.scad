// Scoreboard electronics box, with the finish sensor built in.
// Hangs on the pole just under the LED panels, long side vertical, floor
// against the pole and the lid (START/STOP and MODE arcade buttons) facing back.
// Two box_clamps (display_frame.scad) bolt to its four corner tabs with
// M3 x 16 mm screws + nuts.
// Inside: the ESP32 + 74HCT245 protoboard (top end), the two 30 mm buttons
// (in the lid), and the TF-Luna in a tray against one side wall. It looks out
// across the lane through a window with a small sun/rain hood.
//   part = "box"        : sensor window on the box's -Y side. The post stands on
//                         the runners' LEFT (lane on its right, seen by runners).
//   part = "box_mirror" : the same box mirrored, for a post on the runners' RIGHT.
//   part = "lid"        : print flat, no supports.
//   Both box versions print floor down, no supports.
// Cables: the panels' ribbon and power leads drop into the notch in the TOP
// end wall (the lid closes over them). The power-bank lead comes in through
// the hole in the BOTTOM end wall.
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

// ---- finish sensor (TF-Luna). Its lens face lies against the inside of the
// -Y wall: long side along X, short side along Z (depth), depth along Y.
// TFmini Plus or another sensor: measure it and change these three.
sens_w  = luna_w + luna_clear;     // along X
sens_h  = luna_h + luna_clear;     // along Z
sens_d  = luna_d + luna_clear;     // along Y, away from the window
tape_t  = 1;                       // foam tape under the sensor holds it down
sens_x0 = 110;                     // tray position along the box
sens_xc = sens_x0 + sens_w / 2;
sens_zc = floor_t + tape_t + luna_h / 2;
win_w   = luna_w - 4;              // window: 2 mm lip on each side of the face
win_h   = luna_h - 5.25;
stop_h  = 10;                      // tray stops, from the floor up
hood_len = 30;                     // hood sticks out this far from the side wall
hood_t   = 2;
hood_top = sens_zc + win_h / 2 + 5;
power_d  = 8;                      // power-bank lead hole

boss_pos = [[wall, wall], [out_x - wall - boss, wall],
            [wall, out_y - wall - boss], [out_x - wall - boss, out_y - wall - boss]];

module sensor_tray() {
  y1 = wall + sens_d;                                   // back face of the sensor
  for (x = [sens_x0 - 2, sens_x0 + sens_w]) {
    translate([x, wall, floor_t]) cube([2, sens_d + 2, stop_h]);              // end stops
    translate([x < sens_x0 ? x : x - 4, y1, floor_t]) cube([6, 2, stop_h]);   // back stops
  }
}

module hood() {
  x0 = sens_xc - win_w / 2 - hood_t;
  translate([x0, -hood_len, 0]) {
    cube([win_w + 2 * hood_t, hood_len + 0.01, hood_t]);                   // pole side
    cube([hood_t, hood_len + 0.01, hood_top]);                             // top (rain)
    translate([win_w + hood_t, 0, 0]) cube([hood_t, hood_len + 0.01, hood_top]);
  }
}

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
      sensor_tray();
      hood();
    }
    for (p = boss_pos) translate([p[0] + boss / 2, p[1] + boss / 2, out_z - 12]) cylinder(d = m3_pilot, h = 13);
    for (x = [pb_x0 + pb_hole_inset, pb_x0 + pb_x - pb_hole_inset],
         y = [pb_y0 + pb_hole_inset, pb_y0 + pb_y - pb_hole_inset])
      translate([x, y, 1.5]) cylinder(d = 1.8, h = floor_t + standoff_h);   // M2 self-tapping
    for (x = [8 + tab / 2, out_x - 8 - tab / 2], y = [-tab / 2, out_y + tab / 2])
      translate([x, y, -1]) cylinder(d = m3_clear, h = 6);
    // TOP end wall (x = 0, next to the board): notch for the ribbon + panel
    // power leads, open at the rim so the plugged-in cables just drop in
    translate([-1, yc - 18, out_z - 26]) cube([wall + 2, 36, 27]);
    // BOTTOM end wall: power-bank lead
    translate([out_x - wall - 1, yc, 20]) rotate([0, 90, 0]) cylinder(d = power_d, h = wall + 2);
    // sensor window through the -Y side wall
    translate([sens_xc - win_w / 2, -1, sens_zc - win_h / 2]) cube([win_w, wall + 2, win_h]);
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

module box_mirror() translate([0, out_y, 0]) mirror([0, 1, 0]) box();

if (part == "box") box();
else if (part == "box_mirror") box_mirror();
else if (part == "lid") lid();
else { box(); translate([0, out_y + 40, 0]) lid(); }
