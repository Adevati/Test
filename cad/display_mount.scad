// Display pole mount: screws to the back of the display board (bottom-centre)
// and slides down over the top of a 3/4" PVC pole (or the tripod adapter).
// Print: standing up exactly as modelled (plate and tube both on the bed),
// no supports. Qty: 1.
include <common.scad>

plate_w   = 90;     // along the board
plate_h   = 80;     // vertical
plate_t   = 6;
tube_wall = 4;
bore      = pvc_od + pole_clear;
tube_od   = bore + 2 * tube_wall;
cap_t     = 4;      // closed top: the pole stops here

module mount() {
  difference() {
    union() {
      translate([-plate_w / 2, 0, 0]) cube([plate_w, plate_t, plate_h]);
      translate([0, plate_t + bore / 2 + tube_wall - 1, 0]) cylinder(d = tube_od, h = plate_h);
      // gussets
      for (s = [-1, 1]) translate([s * (tube_od / 2 - 2) - 2, 0, 0]) cube([4, plate_t + tube_od / 2, plate_h]);
      // set-screw boss
      translate([-6, plate_t + bore + 2 * tube_wall - 5, 8]) cube([12, 10, 14]);
    }
    translate([0, plate_t + bore / 2 + tube_wall - 1, -1]) cylinder(d = bore, h = plate_h - cap_t + 1);
    // wood screws through the plate (horizontal holes, small enough to bridge)
    for (x = [-36, 36], z = [15, plate_h - 15])
      translate([x, -1, z]) rotate([-90, 0, 0]) cylinder(d = wood_screw, h = plate_t + 2);
    // M3 set screw + nut slot (nut drops in from above)
    translate([0, plate_t + bore / 2 + tube_wall - 1, 15]) rotate([-90, 0, 0]) cylinder(d = m3_clear, h = 30);
    translate([-m3_nut_af / 2, plate_t + bore + 2 * tube_wall - 2.2, 15 - 3.4]) cube([m3_nut_af, m3_nut_h, 11]);  // opens at the boss top
  }
}

mount();
