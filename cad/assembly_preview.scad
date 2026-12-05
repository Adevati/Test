// NOT a print part: a picture of how the one-post finish setup goes together.
// Units mm. Runners come from +X and run toward -X. The post stands at the
// finish line beside the lane; the sensor inside the electronics box looks
// across the lane along +Y. Panel depth and magnet rows are typical values.
use <display_frame.scad>
use <display_box.scad>
include <common.scad>

panel_d   = 25;                 // P10 module depth (LED face to back shell)
disp_z    = 1168;               // bottom edge of the LED panels: 46 in
magnet_z  = [35, 125];          // magnet rows above the panel bottom (measure yours!)
pole_h    = 1524;               // 60 in: half of a 10 ft pipe
bar_len   = 914;                // 36 in steel bars, not cut
bar_x     = collar_od / 2 - 1 + 2.5;     // back of the bar
panel_x   = bar_x + bar_t + 5;           // magnets ~5 mm tall
box_top   = disp_z;                      // box's top end level with the panels' bottom edge
box_x     = -collar_od / 2 - 4;          // box floor, on the clamp plates
beam_x    = box_x - 14.6;                // sensor's optical centre (display_box.scad sens_zc)
beam_z    = box_top - 127.8;             // display_box.scad sens_xc
lane_near = 610;                         // post 2 ft from the lane edge
lane_far  = lane_near + 1524;            // 5 ft lane

module pole(h) color("WhiteSmoke") cylinder(d = pvc_od, h = h);
module seg(a, b, d = 6) hull() { translate(a) sphere(d = d, $fn = 12); translate(b) sphere(d = d, $fn = 12); }

pole(pole_h);
color("DimGray") translate([0, 0, -300]) cylinder(d = 14, h = 600);       // rebar stake (ground + inside the pipe)
for (mz = magnet_z) {
  color("SteelBlue") translate([0, 0, disp_z + mz - 16]) bar_clamp();
  // the bar's lane-side end is flush with the panels; the spare length points away from the lane
  color("Gray") translate([bar_x, 320 - bar_len, disp_z + mz - bar_w / 2]) cube([bar_t, bar_len, bar_w]);
}
// two P10 panels + "12.34"
color([0.08, 0.08, 0.08]) translate([panel_x, -320, disp_z]) cube([panel_d, 640, 160]);
color([1, 0.12, 0.05]) translate([panel_x + panel_d, 0, disp_z + 25]) rotate([90, 0, 90])
  linear_extrude(1) text("12.34", size = 110, halign = "center", font = "DejaVu Sans:style=Bold");

// electronics box (with the sensor inside) behind the pole, under the panels
color("SteelBlue") for (bz = [box_top - 15, box_top - 159.8]) translate([0, 0, bz - 8]) box_clamp();
translate([box_x, 0, box_top]) rotate([0, 0, 180]) rotate([0, 90, 0]) translate([0, -66.8 / 2, 0]) {
  color("Gainsboro") { box(); translate([0, 0, 48]) lid(); }
  color("Gold") translate([110.3, 2.4, 4]) cube([35, 13.5, 21.25]);       // TF-Luna
}
color("Black") for (bz = [box_top - 110.4, box_top - 150.4])
  translate([box_x - 48 - 3, 0, bz]) rotate([0, -90, 0]) cylinder(d = 33, h = 6);
// power bank strapped to the pole, lead up into the box's bottom hole
color("Navy") translate([-60, -40, 650]) cube([25, 80, 150]);
color("Black") {
  seg([-48, 0, 800], [-48, 0, 880]);
  seg([-48, 0, 880], [box_x - 20, 0, box_top - 180]);
}

// the beam, finish line and lane cones
color([1, 0, 0, 0.35]) translate([beam_x, 64, beam_z]) rotate([-90, 0, 0]) cylinder(d = 8, h = lane_far + 250);
color("White") translate([beam_x - 25, lane_near, -1]) cube([50, lane_far - lane_near, 1]);
for (y = [lane_near, lane_far]) color("OrangeRed") translate([beam_x, y, 0]) cylinder(d1 = 160, d2 = 30, h = 300);
color([0.4, 0.75, 0.4]) translate([-1500, -1500, -2]) cube([4000, 4500, 1]);
