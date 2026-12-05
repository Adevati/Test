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
wood_screw = 4.2;          // #6 / 3.5 mm wood screw through-hole

// Benewake TF-Luna (datasheet: 35 x 21.25 x 13.5 mm)
luna_w = 35.0;             // long side, horizontal in the gate head
luna_h = 21.25;            // short side of the lens face, vertical
luna_d = 13.5;             // depth front-to-back
luna_clear = 0.6;

// 5 x 7 cm prototyping board (the common double-sided green/red kind)
pb_x = 70;
pb_y = 50;
pb_hole_inset = 2.5;       // corner holes are about 2.5 mm in from each edge
