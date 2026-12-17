// Side gate box: the power bank stands on its long edge in its own bay along one
// side, and the ESP32 and the TF-Luna are screwed down in the compartment next to
// it. Nothing presses on the electronics but their own clamp bars.
//   - the bank slides in and out of its bay from the back, ports at the back, so
//     you can plug in (on), pull out (off) and charge it without opening anything.
//     A small turn latch on the back holds it in. To take it out, turn the latch
//     down and push the bank out with a finger through the hole in the front.
//   - the TF-Luna sits upright on the floor against the inside of the front wall,
//     cable plug on top, its lens rings in an opening its face covers, so dirt
//     can't get in. Two posts guide its sides; a clamp bar with two screws holds
//     it down. A small visor above the opening keeps high sun off the lenses.
//   - the ESP32 sits pins-down on four pads (room under it for the Dupont plugs);
//     a clamp bar with two screws presses on its metal module.
//   - a 1/4"-20 nut in a boss in the floor; the lid has four screws.
// Sizes are the makers' published ones, with generous room round each part,
// because they were not measured with calipers.
//
//   part = "body"      : print upright, floor on the bed. No supports.
//   part = "lid"       : print top face down (letters on the bed). label = "START" / "FINISH" / "".
//   part = "sensor_bar", "board_bar", "latch" : small parts, print flat as they come.
//   part = "fit_check" : the front of the body only, 40 mm tall: test the sensor and
//                        the bank's bay before the long print.
//   part = "preview"   : assembled with stand-in parts. explode = lid lift (-1: no lid);
//                        cutaway = true leaves out the far wall; nobank = true.
//   part = "check"     : stand-in parts that overlap the printed ones (should be empty).
//   part = "step"      : assembly picture 1-7 (step = n).
include <common.scad>
use <gate_box.scad>     // peaked(), yz_extrude(), xz_extrude()

part    = "preview";
label   = "";
explode = 0;
cutaway = false;
nobank  = false;
step    = 0;

// ---- Screws and the nut (from the fit test)
nut_af  = 11.6;
pilot_d = 2.6;     // lid: M3 x 10, as before
clamp_d = 2.4;     // clamp bars and latch: M3 x 10 or #4 x 1/2" sheet-metal screws
hole_d  = 3.4;     // through the bars and the latch

// ---- Bought parts, published sizes
bank     = [149.1, 14.0, 68.1];   // Anker 313 (A1229) on its long edge: length, thickness, height
bank_c   = [2.0, 2.6, 3.4];       // room round it: length, thickness, height
pcb      = [51.74, 29.0, 1.6];    // ELEGOO ESP-32 USB-C
row_gap  = 25.64;
module_h = 3.2;
can_off  = 15.3;                  // middle of the metal can, from the antenna end
// TF-Luna (Benewake drawing), upright: lens pair side by side, the narrow step
// with the cable socket on top.
lu_d     = 12.0;                  // depth behind the lens rings
lu_ring  = 1.5;                   // lens rings stand proud of the face
lu_w     = 26.65;                 // width
lu_h     = 21.25;                 // height, incl. the narrow step on top
lu_main  = 17.0;                  // the full-width part of that
lu_step  = 18.0;                  // the step's width
lu_ear   = [30.5, 2.25, 9.0];     // ear holes apart, ear radius, ear height; ears 2 mm thick at the back
lu_lens  = [10.5, 10.5, 8.8];     // ring diameter, between centres, centres' height above its bottom
lu_plug  = 7.0;                   // the socket takes the back 7 mm of the step's top

// ---- Box
wall    = 2.0;
floor_t = 2.0;
lid_t   = 2.0;
div_t   = 2.0;
slot_w  = bank[1] + bank_c[1];    // 16.6
in_h    = bank[2] + bank_c[2];    // 71.5
Hb      = floor_t + in_h;
cmp_w   = 42;
Wb      = wall + slot_w + div_t + cmp_w + wall;
Lb      = wall + bank[0] + bank_c[0];
slot_y0 = wall;
slot_y1 = wall + slot_w;
cmp_y0  = slot_y1 + div_t;
cmp_y1  = cmp_y0 + cmp_w;
cyc     = (cmp_y0 + cmp_y1) / 2;
bank_y  = slot_y0 + bank_c[1] / 2;

// ---- Sensor: on the floor, front face against the front wall, centred across
seat_z  = floor_t;
lzc     = seat_z + lu_lens[2];    // lens centres' height
s_top   = seat_z + lu_h;          // top of the step
lens_r  = lu_lens[0] / 2 + 1.6;   // opening round each ring: 1.6 mm to spare
bar_i   = 0.6;                    // clamp bars press this far into what they hold
rib     = 1.5;                    // the pressing rib under each bar
bar_t   = 3.0;
sp_top  = s_top - bar_i + rib;    // sensor bar posts' tops
s_gap   = 0.7;                    // between the sensor's sides and the posts
s_px    = wall + 9;               // posts reach back this far (the ears start at wall + 10)
s_py    = lu_w / 2 + s_gap;       // posts' inner faces, from the middle
s_pilot = [for (s = [-1, 1]) [wall + 4.5, cyc + s * (s_py + cmp_w / 2) / 2]];
s_nar   = wall + 4.2;             // the bar's middle stays in front of the plug
back_x  = wall + lu_d + 0.8;      // back stop

// ---- Board: antenna end toward the sensor, USB-C toward the back
leg_h   = 28;                     // its underside above the floor: room for the Dupont plugs
pc      = 0.6;
fence   = 1.6;
pad     = 3;
pad_y   = [1.5, 5.0];             // pads, in from each long edge: clear of the USB plug
brd_x   = 24;
b0      = [brd_x, cyc - pcb[1] / 2, floor_t + leg_h];
can_x   = brd_x + can_off;
can_top = b0[2] + pcb[2] + module_h;
bp_top  = can_top - bar_i + rib;  // board bar posts' tops
bp_x    = [can_x - 3, can_x + 3];
bp_y    = pcb[1] / 2 + 0.6;       // posts start this far out from the middle
usb_z   = b0[2] + pcb[2] + 1.6;

// ---- Tripod nut: behind the board, under the USB plug
nut_xy   = [88, cmp_y0 + 9.5];
nut_skin = 1.2;
boss     = [17, 17, 8];

// ---- Lid screw lugs on the outside of the long walls
lug     = [10, 6.5, 6];
lug_xc  = [16, Lb - 16];
lug_off = 3.3;
lug_pts = [for (x = lug_xc, s = [-1, 1]) [x, s < 0 ? -lug_off : Wb + lug_off]];

// ---- Bank latch: a boss in the compartment's back corner by the bay
latch_c = [cmp_y0 + 3.5, Hb - 7];        // pivot (y, z) on the back face
latch_r = 4;
latch_l = latch_c[0] - (bank_y + bank[1] - 4.3);   // reaches 4.3 mm over the bank's end

// ---- Openings
cab_w   = 6;                      // USB cable slot in the back wall, open at the top
cab_z   = usb_z - 3;              // its bottom; a tongue on the lid closes it down to cab_z + 5
push_d  = 14;                     // finger hole into the bay, front wall
visor   = 8;

// ------------------------------------------------------------------ 2D shapes
// opening for the lens rings: a round hole round each, with a 45-degree point on
// top; it stays inside the sensor's face
module lens_hole_2d()
  for (s = [-1, 1]) translate([cyc + s * lu_lens[1] / 2, lzc])
    hull() { circle(r = lens_r); rotate(45) square(lens_r); }
module teardrop_2d(c, d) {
  translate(c) hull() { circle(d = d); rotate(45) square(d / 2); }
}

// ------------------------------------------------------------------ body
module body() {
  difference() {
    union() {
      difference() {
        cube([Lb, Wb, Hb]);
        // bank bay: open at the back and the top (the lid closes the top)
        translate([wall, slot_y0, floor_t]) cube([Lb, slot_w, Hb]);
        // electronics compartment
        translate([wall, cmp_y0, floor_t]) cube([Lb - 2 * wall, cmp_w, Hb]);
      }
      // visor over the lens opening: flat top, 45-degree underside
      vt = s_top + visor + 1.5;
      translate([0, cyc, 0]) rotate([90, 0, 0]) linear_extrude(30, center = true)
        polygon([[0.01, s_top + 0.3], [-visor, s_top + 0.3 + visor], [-visor, vt], [0.01, vt]]);
      // sensor: a post each side (guides it, holds its clamp bar), back stop
      for (s = [-1, 1]) translate([wall - 0.01, s < 0 ? cmp_y0 - 0.01 : cyc + s_py, floor_t - 0.01])
        cube([s_px - wall + 0.01, cmp_w / 2 - s_py + 0.01, sp_top - floor_t + 0.01]);
      translate([back_x, cyc - 2.5, floor_t - 0.01]) cube([2, 5, 8]);
      // board: four corner pads and L-shaped fences, and the posts for its clamp bar
      board_stand();
      for (s = [-1, 1]) translate([bp_x[0], s < 0 ? cmp_y0 - 0.01 : cyc + bp_y, floor_t - 0.01])
        cube([bp_x[1] - bp_x[0], (cmp_w / 2 - bp_y) + 0.01, bp_top - floor_t + 0.01]);
      // nut boss
      translate([nut_xy[0] - boss[0] / 2, nut_xy[1] - boss[1] / 2, 0]) cube(boss);
      // latch boss, on a 45-degree gusset
      translate([Lb - 12, 0, 0]) rotate([90, 0, 90]) linear_extrude(12)
        polygon([[cmp_y0 - 0.01, Hb - 22], [cmp_y0 + 8, Hb - 14], [cmp_y0 + 8, Hb], [cmp_y0 - 0.01, Hb]]);
      // lid screw lugs, each on a 45-degree gusset
      for (x = lug_xc, s = [0, 1]) translate([x, s ? Wb : 0, 0]) mirror([0, s ? 0 : 1, 0])
        translate([-lug[0] / 2, 0, 0]) rotate([90, 0, 90]) linear_extrude(lug[0])
          polygon([[-0.01, Hb - lug[2] - lug[1]], [lug[1], Hb - lug[2]], [lug[1], Hb], [-0.01, Hb]]);
    }
    // lens opening and the finger hole into the bay
    yz_extrude(-visor - 1, wall + visor + 2) lens_hole_2d();
    yz_extrude(-1, wall + 2) teardrop_2d([bank_y + bank[1] / 2, floor_t + bank[2] / 2], push_d);
    // USB cable slot, open at the top
    translate([Lb - wall - 1, cyc - cab_w / 2, cab_z]) cube([wall + 2, cab_w, Hb]);
    // pilot holes: lid lugs, clamp-bar posts, latch
    for (p = lug_pts) translate([p[0], p[1], Hb - 9]) cylinder(d = pilot_d, h = 10);
    for (p = s_pilot) translate([p[0], p[1], sp_top - 12]) cylinder(d = clamp_d, h = 13);
    for (s = [-1, 1]) translate([can_x, cyc + s * (bp_y + (cmp_w / 2 - bp_y) / 2), bp_top - 12])
      cylinder(d = clamp_d, h = 13);
    translate([Lb - 12.5, latch_c[0], latch_c[1]]) rotate([0, 90, 0]) cylinder(d = clamp_d, h = 13);
    // nut pocket, open to the top, thin skin underneath
    translate([nut_xy[0], nut_xy[1], 0]) {
      translate([0, 0, nut_skin]) cylinder(d = nut_af / cos(30), h = boss[2], $fn = 6);
      translate([0, 0, -1]) cylinder(d = 6.8, h = boss[2] + 2);
    }
  }
}

// four pads under the board's corners (clear of the pin rows and the USB plug),
// and L-shaped fences just outside its outline
module board_stand() {
  hx = (pcb[0] + pc) / 2;
  hy = (pcb[1] + pc) / 2;
  top = b0[2] + pcb[2] + 2;
  translate([brd_x + pcb[0] / 2, cyc, floor_t - 0.01])
    for (ix = [0, 1], iy = [0, 1]) mirror([ix, 0, 0]) mirror([0, iy, 0]) translate([-hx, -hy, 0]) {
      translate([-fence, -fence, 0]) cube([fence, fence + pc / 2 + pad_y[1], top - floor_t]);
      translate([-fence, -fence, 0]) cube([fence + pc / 2 + 6, fence, top - floor_t]);
      translate([-fence, pc / 2 + pad_y[0], 0]) cube([fence + pc / 2 + pad, pad_y[1] - pad_y[0], leg_h + 0.01]);
    }
}

// ------------------------------------------------------------------ small parts
// clamp bar: flat bar on two posts, a rib underneath presses on the part
module clamp_bar(x0, x1, y0, y1, z0, holes, rib_box) {
  difference() {
    union() {
      translate([x0, y0, z0]) cube([x1 - x0, y1 - y0, bar_t]);
      translate([rib_box[0][0], rib_box[0][1], z0 - rib]) cube([rib_box[1][0] - rib_box[0][0], rib_box[1][1] - rib_box[0][1], rib + 0.01]);
    }
    for (h = holes) translate([h[0], h[1], z0 - rib - 1]) cylinder(d = hole_d, h = bar_t + rib + 2);
  }
}
// rib on the front of the sensor's step; the bar's middle is narrow, in front of the plug
module sensor_bar_assembled() {
  e = cmp_w / 2 - 0.3;
  difference() {
    clamp_bar(wall + 0.2, s_px, cyc - e, cyc + e, sp_top, s_pilot,
              [[wall + 0.7, cyc - 7], [s_nar - 0.5, cyc + 7]]);
    translate([s_nar, cyc - 9.5, sp_top - rib - 1]) cube([10, 19, bar_t + rib + 2]);
  }
}
// rib on the metal can
module board_bar_assembled() {
  by = bp_y + (cmp_w / 2 - bp_y) / 2;
  clamp_bar(bp_x[0], bp_x[1], cyc - cmp_w / 2 + 0.3, cyc + cmp_w / 2 - 0.3, bp_top,
            [[can_x, cyc - by], [can_x, cyc + by]], [[can_x - 2.5, cyc - 7], [can_x + 2.5, cyc + 7]]);
}
// turn latch on the back face: points across to hold the bank, turn it down to free it
module latch_2d() hull() { circle(r = latch_r); translate([-latch_l, 0]) circle(r = latch_r); }
module latch_assembled() {
  translate([Lb + 0.3, latch_c[0], latch_c[1]]) rotate([90, 0, 90]) linear_extrude(3.5)
    difference() { latch_2d(); circle(d = hole_d); }
}

// ------------------------------------------------------------------ lid
// tabs on the underside drop just inside the walls and both sides of the divider,
// so the lid holds the wall tops straight
module lid_tabs() {
  t = 1.2; d = 2.5; g = 0.3; z = Hb - d;
  for (x = [30, 70, 110]) {
    translate([x, wall + g, z]) cube([12, t, d + 0.01]);                  // bay's outer wall
    translate([x, cmp_y1 - g - t, z]) cube([12, t, d + 0.01]);            // far wall
  }
  for (x = [50, 100]) {
    translate([x, slot_y1 - g - t, z]) cube([12, t, d + 0.01]);           // divider, bay side
    translate([x, cmp_y0 + g, z]) cube([12, t, d + 0.01]);                // divider, compartment side
  }
  translate([wall + g, cyc - 6, z]) cube([t, 12, d + 0.01]);              // front wall
  translate([Lb - wall - g - t, cyc + 10, z]) cube([t, 8, d + 0.01]);     // back wall, beside the tongue
}
module lid_assembled() {
  difference() {
    union() {
      translate([0, 0, Hb]) cube([Lb, Wb, lid_t]);
      for (p = lug_pts) translate([p[0] - lug[0] / 2, p[1] < 0 ? -lug[1] : Wb, Hb]) cube([lug[0], lug[1], lid_t]);
      lid_tabs();
      // tongue that closes the cable slot down to just above the cable, on a
      // plate inside the wall that keeps it stiff
      translate([Lb - wall - 0.2, cyc - cab_w / 2 + 0.3, cab_z + 5.5]) cube([wall + 0.2, cab_w - 0.6, Hb - cab_z - 5.5 + 0.01]);
      translate([Lb - wall - 1.8, cyc - 8, cab_z + 5.5]) cube([1.6 + 0.01, 16, Hb - cab_z - 5.5 + 0.01]);
    }
    for (p = lug_pts) translate([p[0], p[1], Hb - 1]) cylinder(d = m3_clear, h = lid_t + 2);
    if (label != "")
      translate([Lb / 2, Wb / 2, Hb + lid_t - 0.6])
        linear_extrude(1) text(label, size = 13, halign = "center", valign = "center",
                               font = "Liberation Sans:style=Bold");
  }
}
// top face down on the bed, so the tabs and tongue point up; the letters' strokes
// are 2 mm wide, an easy bridge
module lid_print() translate([0, Wb, Hb + lid_t]) rotate([180, 0, 0]) lid_assembled();

// ------------------------------------------------------------------ stand-ins
module cable(pts, d = 3.5) for (i = [0 : len(pts) - 2])
  hull() { translate(pts[i]) sphere(d = d, $fn = 12); translate(pts[i + 1]) sphere(d = d, $fn = 12); }

module bank_part() color("#222") translate([wall, bank_y, floor_t]) cube(bank);
module sensor_part() {
  ez = seat_z + lu_ear[2];
  color("#111") {
    translate([wall, cyc - lu_w / 2, seat_z]) cube([lu_d, lu_w, lu_main]);                          // full-width part
    translate([wall, cyc - lu_step / 2, seat_z + lu_main - 0.01]) cube([lu_d, lu_step, lu_h - lu_main + 0.01]);   // step
    for (s = [-1, 1]) translate([wall + lu_d - 2, 0, 0]) hull() {                                     // ears
      translate([0, cyc + s * lu_ear[0] / 2, ez]) rotate([0, 90, 0]) cylinder(r = lu_ear[1], h = 2);
      translate([0, cyc + s * (lu_w / 2 - 0.5) - 0.5, ez - lu_ear[1]]) cube([2, 1, 2 * lu_ear[1]]);
    }
  }
  color("#4a5a8a") for (s = [-1, 1]) translate([wall + 0.01, cyc + s * lu_lens[1] / 2, lzc])
    rotate([0, -90, 0]) cylinder(d = lu_lens[0], h = lu_ring);
  // plug on top of the step, its cable going up and back
  color("#e8e8e8") translate([wall + lu_d - lu_plug + 1, cyc - 4.5, s_top]) cube([5, 9, 6]);
  color("#333") cable([[wall + lu_d - 2.5, cyc, s_top + 6], [wall + lu_d + 2, cyc, s_top + 12], [wall + lu_d + 10, cyc, s_top + 12]], d = 3);
}
module board_part(plug = true) {
  color("#1a5c2e") translate(b0) cube(pcb);
  color("#999") translate(b0 + [can_off - 9, pcb[1] / 2 - 9, pcb[2]]) cube([18, 18, module_h]);
  for (y = [(pcb[1] - row_gap) / 2, (pcb[1] + row_gap) / 2])
    color("#333") translate(b0 + [6, y - 1.27, -2.5]) cube([15 * 2.54, 2.54, 2.5]);
  // Dupont plugs on VIN, GND (bank side, USB end) and RX2, TX2 (far side)
  color("#222") for (p = [[0, 14], [0, 13], [1, 9], [1, 8]])
    translate(b0 + [6 + p[1] * 2.54, p[0] ? (pcb[1] + row_gap) / 2 - 1.27 : (pcb[1] - row_gap) / 2 - 1.27, -2.5 - 14])
      cube([2.54, 2.54, 14]);
  // USB-C plug (a big one: 8 mm tall, 12.5 wide)
  if (plug) color("#333") translate([b0[0] + pcb[0] - 1, cyc - 6.25, usb_z - 4]) cube([22, 12.5, 8]);
}
module outside() {
  be = wall + bank[0];
  color("#333") translate([be, bank_y + bank[1] / 2 - 4, floor_t + 30]) cube([30, 8, 16]);
  color("#333") cable([[b0[0] + pcb[0] + 21, cyc, usb_z], [Lb - 14, cyc, usb_z],
                       [Lb + 16, cyc, usb_z], [Lb + 36, cyc - 10, floor_t + 38],
                       [be + 30, bank_y + bank[1] / 2, floor_t + 38]]);
}
module electronics() { sensor_part(); board_part(); }

module preview() {
  color("#e8e4d8") difference() {
    body();
    if (cutaway) translate([-20, cmp_y1 - 0.01, floor_t]) cube([Lb + 40, wall + 20, Hb]);
  }
  if (explode >= 0) color("#d8d2c0", explode > 0 ? 0.6 : 1) translate([0, 0, explode]) lid_assembled();
  color("#f08a24") { sensor_bar_assembled(); board_bar_assembled(); latch_assembled(); }
  if (!nobank) bank_part();
  electronics();
  outside();
}

// stand-ins that overlap printed parts (only faces that touch should show)
module check() {
  intersection() { union() { body(); lid_assembled(); latch_assembled(); } union() { bank_part(); electronics(); } }
  intersection() { union() { sensor_bar_assembled(); board_bar_assembled(); } union() { bank_part(); electronics(); } }
  intersection() { union() { sensor_bar_assembled(); board_bar_assembled(); } union() { body(); lid_assembled(); } }
  intersection() { bank_part(); electronics(); }
}

// the front of the body, 40 mm tall: the sensor's opening, pad and posts, and the
// start of the bank's bay
module fit_check() intersection() { body(); translate([-20, -20, -1]) cube([42, Wb + 40, 41]); }

// assembly pictures: placed parts in their colours, this step's part lifted in orange
module step_scene(n) {
  hi = "#f08a24";
  up = 24;
  // the near (far-side) wall cut down so the inside shows, until the lid goes on
  color("#e8e4d8") difference() {
    body();
    if (n <= 4) translate([-20, cmp_y1 - 0.01, floor_t + 10]) cube([Lb + 40, wall + 20, Hb]);
  }
  color(n == 1 ? hi : "#9aa0a6") translate([nut_xy[0], nut_xy[1], nut_skin + (n == 1 ? up : 0)])
    difference() { cylinder(d = 11.1 / cos(30), h = 5.56, $fn = 6); translate([0, 0, -1]) cylinder(d = 6.35, h = 8); }
  if (n >= 2) translate([0, 0, n == 2 ? up : 0]) {
    if (n == 2) color(hi) sensor_part(); else sensor_part();
    color(n == 2 ? hi : "#d8d2c0") translate([0, 0, n == 2 ? 14 : 0]) sensor_bar_assembled();
  }
  if (n >= 3) translate([0, 0, n == 3 ? up : 0]) {
    board_part(plug = false);
    color(n == 3 ? hi : "#d8d2c0") translate([0, 0, n == 3 ? 14 : 0]) board_bar_assembled();
  }
  if (n >= 4) color(n == 4 ? hi : "#333") {
    translate([b0[0] + pcb[0] - 1, cyc - 6.25, usb_z - 4]) cube([22, 12.5, 8]);
    cable([[b0[0] + pcb[0] + 21, cyc, usb_z], [Lb - 14, cyc, usb_z], [Lb + 16, cyc, usb_z], [Lb + 36, cyc - 10, floor_t + 38]]);
  }
  if (n >= 5) translate([0, 0, n == 5 ? up : 0]) {
    color(n == 5 ? hi : "#d8d2c0") lid_assembled();
    color("#9aa0a6") for (p = lug_pts) translate([p[0], p[1], Hb + lid_t + (n == 5 ? 10 : 0)]) {
      cylinder(d = 5.5, h = 2); translate([0, 0, -10]) cylinder(d = 3, h = 10);
    }
  }
  if (n >= 6) translate([n == 6 ? 40 : 0, 0, 0]) color(n == 6 ? hi : "#222") bank_part();
  if (n >= 6) color(n == 6 ? hi : "#d8d2c0") latch_assembled();
  if (n >= 7) color(hi) outside();
}

if (part == "body") body();
else if (part == "lid") lid_print();
else if (part == "sensor_bar") translate([0, 0, bar_t]) rotate([180, 0, 0]) translate([0, 0, -sp_top]) sensor_bar_assembled();
else if (part == "board_bar") translate([0, 0, bar_t]) rotate([180, 0, 0]) translate([0, 0, -bp_top]) board_bar_assembled();
else if (part == "latch") linear_extrude(3.5) difference() { latch_2d(); circle(d = hole_d); }
else if (part == "fit_check") fit_check();
else if (part == "check") check();
else if (part == "step") step_scene(step);
else preview();

echo(str("side box ", Lb, " x ", Wb, " x ", Hb + lid_t, " mm (", Wb + 2 * lug[1], " across the lugs, +", visor, " visor)"));
echo(str("sensor top ", s_top, ", its bar posts ", sp_top, "; can top ", can_top, ", board bar posts ", bp_top,
         "; lens centres ", lzc, " up; latch reach ", latch_l));
