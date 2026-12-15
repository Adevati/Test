// Gate box for the two-gate tablet timer. One per gate: an Anker 313 power bank
// (A1229), an ELEGOO ESP-32 USB-C board and a TF-Luna, all in natural PETG.
//
//   part = "body"   : print upright, floor on the bed. No supports.
//   part = "lid"    : print top face down, fins up. No supports.
//                     label = "START", "FINISH" or "" (cut into the top).
//   part = "cradle" : print as it stands. No supports.
//   part = "preview": everything assembled with stand-in parts (not for printing).
//                     explode = how far to lift the lid, in mm (-1: no lid);
//                     cutaway = true leaves out the compartment's outer wall.
//
// Layout (x = along the box, front = sensor end; y = across; z = up):
//   - the power bank stands on its long edge in a slot along one side, slides in
//     from the back, and its port end sticks out the back 21 mm, so the USB plug
//     is the on/off switch;
//   - the TF-Luna stands on its short end at the front, behind a window and a
//     short sun hood, cable end up;
//   - the ESP32 sits pins-down on a cradle behind it, USB-C facing the back; the
//     USB cable leaves straight out through a slot in the back wall and loops
//     round to the bank's USB-A port;
//   - a 1/4"-20 nut sits in a pocket in the floor of the compartment, with a
//     thin skin under it, so the tripod screw pulls it down against plastic.
// No bridges longer than 6 mm: every window and slot has a 45-degree top.
include <common.scad>

part    = "preview";
label   = "";
explode = 0;
cutaway = false;

// ---- From the fit test (fit_test.scad). Change these if yours fit differently.
nut_af   = 11.6;   // 1/4"-20 nut pocket, across flats
pilot_d  = 2.6;    // M3 x 10 lid screws, pilot hole
bank_ct  = 1.4;    // clearance on the bank's thickness
bank_ch  = 1.5;    // clearance on the bank's height

// ---- Bought parts
bank     = [149.1, 14.0, 68.1];  // Anker 313 (A1229): length, thickness, height as it stands
pcb      = [51.74, 29.0, 1.6];   // ELEGOO ESP-32 USB-C, from ELEGOO's manual
row_gap  = 25.64;                // between its two pin rows
module_h = 3.2;                  // the ESP-WROOM-32's metal can above the board
can_off  = 15.3;                 // middle of the can, from the board's antenna end
luna_c   = 0.6;                  // TF-Luna clearance (its size is in common.scad)

// ---- Box
wall    = 2.0;
floor_t = 8;
div_t   = 2.0;
lid_t   = 2.0;
Lb      = 130;
slot_w  = bank[1] + bank_ct;     // 15.4
in_h    = bank[2] + bank_ch;     // 69.6
cmp_w   = 38;
Wb      = wall + slot_w + div_t + cmp_w + wall;
Hb      = floor_t + in_h;
slot_y0 = wall;
slot_y1 = wall + slot_w;
cmp_y0  = slot_y1 + div_t;
cmp_y1  = cmp_y0 + cmp_w;
cyc     = (cmp_y0 + cmp_y1) / 2;
tail    = bank[0] - (Lb - wall);  // how far the bank sticks out the back

// TF-Luna on its short end: its 35 mm side is vertical
lx = luna_d + luna_c;            // 14.1 front to back
ly = luna_h + luna_c;            // 21.85 across
lz = luna_w + luna_c;            // 35.6 tall
luna_back = wall + lx;           // x of the sensor's back face
rib_t = 2;

// window in front of the lenses, and the sun hood round it
win      = [18, 32];             // across (y), up (z)
win_z0   = floor_t + (luna_w - win[1]) / 2;
win_flat = 6;                    // the window's top narrows at 45 degrees to this
hood_len = 25;
hood_t   = 2;

// ESP32 cradle. Its outside size is fixed, so the floor stops in the body suit a
// reprinted cradle for a board a little bigger or smaller than ELEGOO's.
cr_box  = [58, 34];
leg_h   = 28;      // board underside above the floor: room for the Dupont plugs
fence   = 1.6;
fence_h = 4.0;     // how far the fences rise above the board's top: in the stacked
                   // box the bank above lets the board lift 4 mm at most
pc      = 0.6;
pad     = 3;                     // how far each support pad reaches under the board
pad_y   = [4.0, 7.5];            // pad, measured from the board's long edge:
                                 // clear of the pin headers and the USB-C plug
cr_x    = 32;
cr_y    = cyc - cr_box[1] / 2;
brd_x   = cr_x + (cr_box[0] - pcb[0]) / 2;   // the board's antenna end
can_x   = brd_x + can_off;

// Lid screw posts: two behind the sensor, two in the back corners
post   = 7;
posts  = [[21, cmp_y0], [21, cmp_y1 - post],
          [Lb - wall - post, cmp_y0], [Lb - wall - post, cmp_y1 - post]];
post_c = [for (p = posts) [p[0] + post / 2, p[1] + post / 2]];

// Tripod nut: in the compartment floor, near the middle of the weight. Dropped in
// from above before the cradle goes in; the cradle's rail then covers its edge.
nut_xy   = [70, cmp_y0 + 10];
nut_skin = 1.2;    // plastic under the nut; thin so a short tripod screw reaches it

// Spring tab in the divider that holds the bank in its slot
tab_x = [Lb - 40, Lb - 18];
tab_z = [floor_t + 6, floor_t + 46];
tab_g = 1.2;
bump  = 2.0;   // how far the bump reaches into the slot (the bank's gap is bank_ct)

// ------------------------------------------------------------------ helpers
// 2D shape drawn in (y, z), extruded along x from x0
module yz_extrude(x0, len) translate([x0, 0, 0]) rotate([90, 0, 90]) linear_extrude(len) children();
// 2D shape drawn in (x, z), extruded along y, centred on yc
module xz_extrude(yc, len) translate([0, yc, 0]) rotate([90, 0, 0]) linear_extrude(len, center = true) children();

// opening with a 45-degree top that ends in a short flat (or a point)
module peaked(c, w, z0, z1, flat = 0) {
  r = (w - flat) / 2;
  polygon([[c - w / 2, z0], [c + w / 2, z0], [c + w / 2, z1],
           [c + flat / 2, z1 + r], [c - flat / 2, z1 + r], [c - w / 2, z1]]);
}

module window_2d() peaked(cyc, win[0], win_z0, win_z0 + win[1], win_flat);
module hood_2d() {
  offset(delta = hood_t) window_2d();
  translate([cyc - win[0] / 2 - hood_t, 0]) square([win[0] + 2 * hood_t, win_z0 + 1]);
}

module tab_2d() peaked((tab_x[0] + tab_x[1]) / 2, tab_x[1] - tab_x[0], tab_z[0] - 1, tab_z[1]);

// ------------------------------------------------------------------ body
module body() {
  difference() {
    union() {
      difference() {
        union() {
          cube([Lb, Wb, Hb]);
          // sun hood round the window, solid underneath down to the bed
          yz_extrude(-hood_len, hood_len + 0.01) hood_2d();
        }
        // bank slot: open at the back and the top (the lid closes the top)
        translate([wall, slot_y0, floor_t]) cube([Lb, slot_w, in_h + 1]);
        // electronics compartment
        translate([wall, cmp_y0, floor_t]) cube([Lb - 2 * wall, cmp_w, in_h + 1]);
        // spring tab: cut free at the sides and its pointed top
        xz_extrude(slot_y1 + div_t / 2, div_t + 2) intersection() {
          difference() { offset(delta = tab_g) tab_2d(); tab_2d(); }
          translate([0, tab_z[0]]) square([Lb, Hb]);
        }
      }
      // lid screw posts
      for (p = posts) translate([p[0], p[1], floor_t - 0.01]) cube([post, post, in_h + 0.01]);
      // TF-Luna: side ribs and a low back stop (its cable plugs in at the top)
      for (y = [cyc - ly / 2 - rib_t, cyc + ly / 2])
        translate([wall - 0.01, y, floor_t - 0.01]) cube([12, rib_t, 24]);
      translate([luna_back, cyc - 4, floor_t - 0.01]) cube([3, 8, 6]);
      // L-shaped stops at the cradle's corners
      for (ix = [0, 1], iy = [0, 1]) {
        x0 = ix ? cr_x + cr_box[0] + 0.4 : cr_x - 1.4;
        y0 = iy ? cr_y + cr_box[1] + 0.4 : cr_y - 1.4;
        translate([x0, iy ? cr_y + cr_box[1] - 8 : y0, floor_t - 0.01]) cube([1, 9.4, 3]);
        translate([ix ? cr_x + cr_box[0] - 8 : x0, y0, floor_t - 0.01]) cube([9.4, 1, 3]);
      }
      // bump on the spring tab: rounded so the bank slides past it, 45-degree underside
      intersection() {
        translate([(tab_x[0] + tab_x[1]) / 2, slot_y1 - bump + 4, tab_z[1] - 24]) {
          cylinder(r1 = 4 - bump, r2 = 4, h = bump);
          translate([0, 0, bump]) cylinder(r = 4, h = 18);
        }
        translate([tab_x[0], slot_y1 - bump, tab_z[0]]) cube([tab_x[1] - tab_x[0], bump + div_t, tab_z[1] - tab_z[0]]);
      }
    }
    // window and hood opening
    yz_extrude(-hood_len - 1, hood_len + wall + 2) window_2d();
    // cable slot in the back wall, open at the top
    translate([Lb - wall - 1, cyc - 3.5, floor_t + 20]) cube([wall + 2, 7, in_h]);
    // pilot holes for the lid screws
    for (c = post_c) translate([c[0], c[1], Hb - 14]) cylinder(d = pilot_d, h = 15);
    // tripod nut pocket, open to the top, with the screw hole through the skin
    translate([nut_xy[0], nut_xy[1], 0]) {
      translate([0, 0, nut_skin]) cylinder(d = nut_af / cos(30), h = floor_t, $fn = 6);
      translate([0, 0, -1]) cylinder(d = 6.8, h = floor_t + 2);
    }
  }
}

// ------------------------------------------------------------------ lid
module lid_assembled() {
  difference() {
    union() {
      translate([0, 0, Hb]) cube([Lb, Wb, lid_t]);
      // holds the TF-Luna down (on the front half of its top, clear of the plug)
      translate([wall + 1, cyc - 6, floor_t + lz + 0.5])
        cube([6, 12, Hb - (floor_t + lz + 0.5) + 0.01]);
      // keeps the ESP32 on its cradle: stops just above the metal can
      zf = floor_t + leg_h + pcb[2] + module_h + 0.5;
      translate([can_x, cyc, zf]) for (r = [0, 90]) rotate([0, 0, r])
        translate([-6, -1.2, 0]) cube([12, 2.4, Hb - zf + 0.01]);
    }
    for (c = post_c) translate([c[0], c[1], Hb - 1]) cylinder(d = m3_clear, h = lid_t + 2);
    if (label != "")
      translate([Lb / 2 + 8, cyc, Hb + lid_t - 0.6])
        linear_extrude(1) text(label, size = 9, halign = "center", valign = "center",
                               font = "Liberation Sans:style=Bold");
  }
}

module lid_print() { translate([0, Wb, Hb + lid_t]) rotate([180, 0, 0]) lid_assembled(); }

// ------------------------------------------------------------------ cradle
// Four pads hold the board's ends, inboard of the pin rows (so the headers and
// the Dupont plugs never touch them) and outboard of the USB-C plug. Thin fences
// outside the board's outline stop it sliding.
module cradle() {
  top = leg_h + pcb[2] + fence_h;
  hx  = (pcb[0] + pc) / 2;   // half the board's pocket
  hy  = (pcb[1] + pc) / 2;
  end = cr_box[0] / 2 - hx + pc / 2 + pad;   // cradle's end to the pads' inner edge
  // one corner, built at the pocket's corner and mirrored to the other three
  translate([cr_box[0] / 2, cr_box[1] / 2, 0])
    for (ix = [0, 1], iy = [0, 1]) mirror([ix, 0, 0]) mirror([0, iy, 0]) translate([-hx, -hy, 0]) {
      translate([-fence, -fence, 0]) cube([fence, fence + pc / 2 + pad_y[1], top]);   // end fence
      translate([-fence, -fence, 0]) cube([fence + pc / 2 + pad, fence, top]);        // side fence
      translate([-fence, pc / 2 + pad_y[0], 0])
        cube([fence + pc / 2 + pad, pad_y[1] - pad_y[0], leg_h]);                     // pad
    }
  // base: rails along the sides, bars across the ends; open in the middle for wires
  for (y = [0, cr_box[1] - 3]) translate([0, y, 0]) cube([cr_box[0], 3, 2.5]);
  for (x = [0, cr_box[0] - end]) translate([x, 0, 0]) cube([end, cr_box[1], 2.5]);
}

// ------------------------------------------------------------------ preview
module preview() {
  color("#e8e4d8") difference() {
    body();
    if (cutaway) translate([-50, Wb - wall - 0.01, floor_t]) cube([250, wall + 1, Hb]);
  }
  if (explode >= 0) color("#d8d2c0", 0.6) translate([0, 0, explode]) lid_assembled();
  color("#e8e4d8") translate([cr_x, cr_y, floor_t]) cradle();
  // stand-in parts
  color("#222") translate([wall, slot_y0 + bank_ct / 2, floor_t]) cube([bank[0], bank[1], bank[2]]);
  color("#111") translate([wall, cyc - luna_h / 2, floor_t]) cube([luna_d, luna_h, luna_w]);
  b0 = [brd_x, cyc - pcb[1] / 2, floor_t + leg_h];
  color("#1a5c2e") translate(b0) cube(pcb);
  color("#999") translate(b0 + [can_off - 9, pcb[1] / 2 - 9, pcb[2]]) cube([18, 18, module_h]);
  color("#555") translate(b0 + [pcb[0] - 7, pcb[1] / 2 - 4.5, pcb[2]]) cube([7.5, 9, 3.2]);   // USB-C
  for (y = [(pcb[1] - row_gap) / 2, (pcb[1] + row_gap) / 2])                                  // pin headers
    color("#333") translate(b0 + [6, y - 1.27, -2.5]) cube([15 * 2.54, 2.54, 2.5]);
}

// lid on, with the bank: for sensor_box.scad's size comparison
module gate_box_closed() {
  color("#e8e4d8") body();
  color("#d8d2c0") lid_assembled();
  color("#222") translate([wall, slot_y0 + bank_ct / 2, floor_t]) cube([bank[0], bank[1], bank[2]]);
}

if (part == "body") body();
else if (part == "lid") lid_print();
else if (part == "cradle") cradle();
else preview();

echo(str("box ", Lb, " x ", Wb, " x ", Hb + lid_t, " mm (+", hood_len, " mm hood); bank sticks out ", tail, " mm"));
