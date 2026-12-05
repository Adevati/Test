// NOT a print part: a picture of how the one-gate finish setup goes together.
// Units mm. Runners come from +X and run toward -X; the beam crosses the lane
// along +Y at the finish line. Panel depth and magnet rows are typical values.
use <sensor_pod.scad>
use <display_frame.scad>
use <display_box.scad>
include <common.scad>

panel_d   = 25;                 // P10 module depth (LED face to back shell)
disp_z    = 1180;               // bottom edge of the LED panels
magnet_z  = [35, 125];          // magnet rows above the panel bottom (measure yours!)
pole_h    = 1335;
bar_x     = collar_od / 2 - 1 + 2.5;     // back of the bar
panel_x   = bar_x + bar_t + 5;           // magnets ~5 mm tall
finish_x  = 450;
sensor_y  = 800;
sensor_h  = 1000;

module pole(h) color("WhiteSmoke") cylinder(d = pvc_od, h = h);
module seg(a, b, d = 6) hull() { translate(a) sphere(d = d, $fn = 12); translate(b) sphere(d = d, $fn = 12); }

// ---- display post
pole(pole_h);
color("DimGray") translate([0, 0, -300]) cylinder(d = 14, h = 900);       // rebar (in the ground + inside the pipe)
for (mz = magnet_z) {
  color("SteelBlue") translate([0, 0, disp_z + mz - 16]) bar_clamp();
  color("Gray") translate([bar_x, -305, disp_z + mz - bar_w / 2]) cube([bar_t, 610, bar_w]);
}
// two P10 panels + "12.34"
color([0.08, 0.08, 0.08]) translate([panel_x, -320, disp_z]) cube([panel_d, 640, 160]);
color([1, 0.12, 0.05]) translate([panel_x + panel_d, 0, disp_z + 25]) rotate([90, 0, 90])
  linear_extrude(1) text("12.34", size = 110, halign = "center", font = "DejaVu Sans:style=Bold");
color("Black") translate([panel_x - 40, -330, disp_z + 160]) cube([130, 660, 4]);     // optional visor
// electronics box behind the pole, top end just under the panels' bottom edge
box_top = disp_z + 20;
color("SteelBlue") for (bz = [box_top - 15, box_top - 159.8]) translate([0, 0, bz - 8]) box_clamp();
color("Gainsboro") translate([-collar_od / 2 - 4, 0, box_top]) rotate([0, 0, 180]) rotate([0, 90, 0]) translate([0, -66.8 / 2, 0]) {
  box();
  translate([0, 0, 48]) lid();
}
color("Black") for (bz = [box_top - 110.4, box_top - 150.4])
  translate([-collar_od / 2 - 4 - 48 - 3, 0, bz]) rotate([0, -90, 0]) cylinder(d = 33, h = 6);
color("Black") translate([18, -15, 960]) rotate([0, 90, 0]) cylinder(d = 30, h = 15);   // beeper, faces the runners
color("Navy") translate([-60, -40, 600]) cube([25, 80, 150]);                            // power bank

// ---- finish sensor post at the lane edge, beam across the lane
translate([finish_x, sensor_y, 0]) {
  pole(sensor_h - 4);
  color("DimGray") translate([0, 0, -300]) cylinder(d = 14, h = 600);
  translate([0, 0, sensor_h]) rotate([0, 0, -90]) translate([-50.8 / 2, -52.4 / 2, 0]) {
    color("WhiteSmoke") body();
    color("Gold") translate([2.4, 8.4, 0]) cube([14, 35.6, 21.3]);
  }
}
color([1, 0, 0, 0.35]) translate([finish_x, sensor_y + 60, sensor_h + 10]) rotate([-90, 0, 0]) cylinder(d = 8, h = 2000);
// sensor cable (USB extension): down the sensor pole, across, up into the box
color("Black") {
  seg([finish_x - 30, sensor_y, sensor_h + 10], [finish_x - 20, sensor_y, 20]);
  seg([finish_x - 20, sensor_y, 20], [-40, 0, 20]);
  seg([-40, 0, 20], [-40, 0, box_top - 180]);
}
// lane cones
for (y = [sensor_y + 200, sensor_y + 1400]) color("OrangeRed") translate([finish_x, y, 0]) cylinder(d1 = 160, d2 = 30, h = 300);
color([0.4, 0.75, 0.4]) translate([-1500, -1500, -2]) cube([3500, 4500, 1]);
