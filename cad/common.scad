// Shared dimensions for every printed part. Units: millimetres.
// Measure your own parts with calipers and adjust here if needed.
$fn = 72;

// 3/4" schedule-40 PVC pipe (US hardware stores): 1.050" OD
pvc_od     = 26.7;
pole_clear = 0.8;          // diametral clearance in the pole sockets

// Screws
m3_clear   = 3.4;          // M3 through-hole
m3_pilot   = 2.6;          // M3 self-tapping into plastic
m3_nut_af  = 5.8;          // M3 nut across flats + clearance
m3_nut_h   = 2.8;

// Benewake TF-Luna (datasheet: 35 x 21.25 x 13.5 mm)
luna_w = 35.0;             // long side, horizontal in the gate head
luna_h = 21.25;            // short side of the lens face, vertical
luna_d = 13.5;             // depth front-to-back
luna_clear = 0.6;

// 5 x 7 cm prototyping board (the common double-sided green/red kind)
pb_x = 70;
pb_y = 50;
pb_hole_inset = 2.5;       // corner holes are about 2.5 mm in from each edge

// Steel flat bar that the P10 panels' magnets stick to: 1" x 1/8" (25.4 x 3.2 mm).
// Plain / hot-rolled / zinc-plated steel. NOT aluminium, NOT stainless.
bar_w = 25.4;
bar_t = 3.2;

// Collar that slides along a 3/4" PVC pole and locks with an M3 set screw + nut
// (used by the display's bar clamps and box clamps). Axis = Z, bottom at z = 0.
// screw_ang: direction of the set screw in degrees (0 = +X).
collar_wall = 4;
collar_bore = pvc_od + pole_clear;
collar_od   = collar_bore + 2 * collar_wall;
module collar(h, screw_ang = 180) {
  difference() {
    union() {
      cylinder(d = collar_od, h = h);
      rotate([0, 0, screw_ang]) translate([collar_od / 2 - 4, -6, 0]) cube([10, 12, h]);
    }
    translate([0, 0, -1]) cylinder(d = collar_bore, h = h + 2);
    rotate([0, 0, screw_ang]) {
      translate([0, 0, h / 2]) rotate([0, 90, 0]) cylinder(d = m3_clear, h = collar_od);
      // nut slot, open at the top so the nut drops in
      translate([collar_od / 2 + 1.0, -m3_nut_af / 2, h / 2 - 3.4]) cube([m3_nut_h, m3_nut_af, h]);
    }
  }
}
