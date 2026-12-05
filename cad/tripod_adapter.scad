// Tripod adapter: screw onto any camera tripod / light stand (1/4"-20), then
// slide a pole socket (gate head) or the display mount onto it instead of a PVC pole.
// Needs one 1/4"-20 hex nut pressed into the bottom pocket.
// Print: base down on the bed, no supports. Qty: optional, 1 per tripod.
include <common.scad>

plug_d   = pvc_od - 0.2;   // behaves like the end of a PVC pole
plug_len = 38;
base_d   = 42;
base_t   = 6;
nut_af   = 11.6;           // 1/4"-20 nut is 7/16" (11.1 mm) across flats
nut_h    = 6;
bolt_d   = 6.8;

difference() {
  union() {
    cylinder(d = base_d, h = base_t);
    cylinder(d = plug_d, h = base_t + plug_len);
    translate([0, 0, base_t]) cylinder(d1 = plug_d + 6, d2 = plug_d, h = 3);
  }
  translate([0, 0, -1]) cylinder(d = bolt_d, h = 30);
  // hex nut pocket, open to the bottom
  translate([0, 0, -0.01]) cylinder(d = nut_af / cos(30), h = nut_h, $fn = 6);
  // lightening bore from the top
  translate([0, 0, base_t + 12]) cylinder(d = plug_d - 7, h = plug_len);
}
