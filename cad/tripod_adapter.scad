// Tripod adapter: screw onto a tripod or light stand, then join it to the pole
// with a 3/4" PVC slip coupling (its plug behaves like the end of a PVC pole).
// Needs one hex nut pressed into the bottom pocket:
//   thread = "1/4" : camera tripods and small laser tripods (1/4"-20 nut)
//   thread = "5/8" : construction / laser-level tripods with a flat head and a
//                    5/8"-11 screw (5/8"-11 nut, 15/16" across flats)
// Print: base down on the bed, no supports. Qty: optional, 1 per tripod.
include <common.scad>

thread = "1/4";
t58 = thread == "5/8";

plug_d   = pvc_od - 0.2;   // behaves like the end of a PVC pole
plug_len = 38;
base_d   = t58 ? 50 : 42;
base_t   = t58 ? 17 : 6;
nut_af   = t58 ? 24.3 : 11.6;   // 15/16" (23.8 mm) / 7/16" (11.1 mm) across flats
nut_h    = t58 ? 14.2 : 6;      // a standard 5/8"-11 nut is 35/64" (13.9 mm) thick
bolt_d   = t58 ? 16.6 : 6.8;

difference() {
  union() {
    cylinder(d = base_d, h = base_t);
    cylinder(d = plug_d, h = base_t + plug_len);
    translate([0, 0, base_t]) cylinder(d1 = plug_d + 6, d2 = plug_d, h = 3);
  }
  translate([0, 0, -1]) cylinder(d = bolt_d, h = base_t + 24);
  // hex nut pocket, open to the bottom
  translate([0, 0, -0.01]) cylinder(d = nut_af / cos(30), h = nut_h, $fn = 6);
  // lightening bore from the top
  translate([0, 0, base_t + 12]) cylinder(d = plug_d - 7, h = plug_len);
}
