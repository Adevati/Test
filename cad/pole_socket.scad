// Pole socket for a gate head: screws under the gate-head body and slides onto
// the top of a 3/4" PVC pole. An M3 screw + nut locks it.
// Print: flange down on the bed, no supports. Qty: 1 per gate head.
include <common.scad>

flange     = 50;
flange_t   = 5;
hole_off   = 20;           // must match gate_head.scad socket_hole_off
tube_len   = 40;
tube_wall  = 3.5;
bore       = pvc_od + pole_clear;
tube_od    = bore + 2 * tube_wall;
top        = flange_t + tube_len;
screw_z    = top - 7;

module pole_socket() {
  difference() {
    union() {
      translate([-flange / 2, -flange / 2, 0]) cube([flange, flange, flange_t]);
      cylinder(d = tube_od, h = top);
      // set-screw boss
      translate([tube_od / 2 - 4, -6, top - 14]) cube([10, 12, 14]);
    }
    // bore (flange end stays closed: the pole stops against it)
    translate([0, 0, flange_t]) cylinder(d = bore, h = tube_len + 1);
    // flange screw holes
    for (x = [-1, 1], y = [-1, 1])
      translate([x * hole_off, y * hole_off, -1]) cylinder(d = m3_clear, h = flange_t + 2);
    // set screw through the boss into the bore
    translate([0, 0, screw_z]) rotate([0, 90, 0]) cylinder(d = m3_clear, h = tube_od);
    // nut slot, open at the top so the nut drops in
    translate([tube_od / 2 + 1.0, -m3_nut_af / 2, screw_z - 3.4])
      cube([m3_nut_h, m3_nut_af, 20]);
  }
}

pole_socket();
