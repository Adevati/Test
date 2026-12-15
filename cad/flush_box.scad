// Flush gate box: everything inside one plain box, nothing sticking out.
//   - the power bank drops into a bay along one side, its port end flush with
//     the open back: plug in (on), pull out (off) and charge it without opening
//     anything. Lips at the back and the lid hold it; no spring tab.
//   - the TF-Luna sits 25 mm behind the front window, so the box is its own
//     sun hood;
//   - the ESP32 sits on the same cradle as the other boxes, with room behind it
//     for the USB plug and the spare cable;
//   - a 1/4"-20 nut in a small boss in the floor, under the cradle.
//
//   part = "body"   : print upright, floor on the bed. No supports.
//   part = "lid"    : print top face down, fins up. No supports. label = "START" / "FINISH" / "".
//   part = "cradle" : the same part as gate_box_cradle.stl.
//   part = "preview": assembled with stand-in parts. explode = lid lift (-1: no lid);
//                     cutaway = true leaves out the far wall.
//   part = "compare": next to the other two designs, to scale.
include <common.scad>
use <gate_box.scad>     // cradle(), gate_box_closed(), peaked(), yz_extrude()
use <sensor_box.scad>   // sensor_box_closed()

part    = "preview";
label   = "";
explode = 0;
cutaway = false;

// ---- From the fit test, as in gate_box.scad
nut_af  = 11.6;
pilot_d = 2.6;
bank_ct = 1.4;
bank_ch = 1.5;

// ---- Bought parts (keep in step with gate_box.scad)
bank     = [149.1, 14.0, 68.1];
pcb      = [51.74, 29.0, 1.6];
row_gap  = 25.64;
module_h = 3.2;
can_off  = 15.3;
luna_c   = 0.6;
cr_box   = [58, 34];
leg_h    = 28;

// ---- Box
wall    = 2.0;
floor_t = 2.0;
div_t   = 2.0;
lid_t   = 2.0;
slot_w  = bank[1] + bank_ct;          // 15.4
in_h    = bank[2] + bank_ch;          // 69.6
Hb      = floor_t + in_h;
lip     = 2.5;                        // back lips reach this far over the bank's end
lip_t   = 2.0;
Lb      = wall + bank[0] + 0.5 + lip_t;
cmp_w   = cr_box[1] + 3;              // cradle + its floor stops
Wb      = wall + slot_w + div_t + cmp_w + wall;
slot_y0 = wall;
slot_y1 = wall + slot_w;
cmp_y0  = slot_y1 + div_t;
cmp_y1  = cmp_y0 + cmp_w;
cyc     = (cmp_y0 + cmp_y1) / 2;
bank_y  = slot_y0 + bank_ct / 2;

// TF-Luna on its short end, cable end up, set back behind the window
recess = 25;
lx = luna_d + luna_c;
ly = luna_h + luna_c;
lz = luna_w + luna_c;
luna_x0 = wall + recess;              // its lens face
rib_t   = 2;
win      = [18, 32];
win_z0   = floor_t + (luna_w - win[1]) / 2;
win_flat = 6;
module window_2d() peaked(cyc, win[0], win_z0, win_z0 + win[1], win_flat);

// ESP32 cradle
cr_x  = luna_x0 + lx + 6;
cr_y  = cyc - cr_box[1] / 2;
brd_x = cr_x + (cr_box[0] - pcb[0]) / 2;
can_x = brd_x + can_off;
usb_z = floor_t + leg_h + pcb[2] + 1.6;

// lid screw posts in the compartment's corners
post   = 6.5;
posts  = [[wall, cmp_y0], [wall, cmp_y1 - post],
          [Lb - lip_t - post, cmp_y0], [Lb - lip_t - post, cmp_y1 - post]];
post_c = [for (p = posts) [p[0] + post / 2, p[1] + post / 2]];

// tripod nut: in a boss in the open middle of the cradle, at the box's mid-length
nut_xy   = [cr_x + cr_box[0] / 2, cr_y + 3 + 0.5 + 8.5];
nut_skin = 1.2;
boss     = [17, 17, 8];

// cable slot in the compartment's back wall, next to the bank
cab_y = cmp_y0 + 6;

// ------------------------------------------------------------------ body
module body() {
  difference() {
    union() {
      difference() {
        cube([Lb, Wb, Hb]);
        // bank bay: open at the top (the lid closes it) and the back
        translate([wall, slot_y0, floor_t]) cube([Lb, slot_w, in_h + 1]);
        // electronics compartment
        translate([wall, cmp_y0, floor_t]) cube([Lb - wall - lip_t, cmp_w, in_h + 1]);
      }
      // lips that keep the bank in at the back; the ports sit between them
      for (y = [slot_y0, slot_y1 - lip]) translate([Lb - lip_t, y, 0]) cube([lip_t, lip, Hb]);
      // lid screw posts
      for (p = posts) translate([p[0], p[1], floor_t - 0.01]) cube([post, post, in_h + 0.01]);
      // TF-Luna: side ribs with a front stop on each, and a low back stop
      for (s = [-1, 1]) {
        y = s < 0 ? cyc - ly / 2 - rib_t : cyc + ly / 2;
        translate([luna_x0, y, floor_t - 0.01]) cube([12, rib_t, 24]);
        translate([luna_x0 - 2, s < 0 ? y : y - 2, floor_t - 0.01]) cube([2, rib_t + 2, 24]);
      }
      translate([luna_x0 + lx, cyc - 4, floor_t - 0.01]) cube([3, 8, 6]);
      // L-shaped stops at the cradle's corners
      for (ix = [0, 1], iy = [0, 1]) {
        x0 = ix ? cr_x + cr_box[0] + 0.4 : cr_x - 1.4;
        y0 = iy ? cr_y + cr_box[1] + 0.4 : cr_y - 1.4;
        translate([x0, iy ? cr_y + cr_box[1] - 8 : y0, floor_t - 0.01]) cube([1, 9.4, 3]);
        translate([ix ? cr_x + cr_box[0] - 8 : x0, y0, floor_t - 0.01]) cube([9.4, 1, 3]);
      }
      // nut boss
      translate([nut_xy[0] - boss[0] / 2, nut_xy[1] - boss[1] / 2, 0]) cube(boss);
    }
    // front window
    yz_extrude(-1, wall + 2) window_2d();
    // cable slot, open at the top
    translate([Lb - lip_t - 1, cab_y - 3.5, floor_t + 22]) cube([lip_t + 2, 7, in_h]);
    // finger slot under the bank: push it up and out from below
    translate([Lb / 2 - 20, bank_y + 2, -1]) cube([40, bank[1] - 4, floor_t + 2]);
    // pilot holes for the lid screws
    for (c = post_c) translate([c[0], c[1], Hb - 14]) cylinder(d = pilot_d, h = 15);
    // nut pocket, open to the top, thin skin underneath
    translate([nut_xy[0], nut_xy[1], 0]) {
      translate([0, 0, nut_skin]) cylinder(d = nut_af / cos(30), h = boss[2], $fn = 6);
      translate([0, 0, -1]) cylinder(d = 6.8, h = boss[2] + 2);
    }
  }
}

// ------------------------------------------------------------------ lid
module lid_assembled() {
  difference() {
    union() {
      translate([0, 0, Hb]) cube([Lb, Wb, lid_t]);
      // holds the TF-Luna down (front half of its top, clear of its plug)
      translate([luna_x0 + 1, cyc - 6, floor_t + lz + 0.5]) cube([6, 12, Hb - (floor_t + lz + 0.5) + 0.01]);
      // keeps the ESP32 on its cradle: stops just above the metal can
      zf = floor_t + leg_h + pcb[2] + module_h + 0.5;
      translate([can_x, cyc, zf]) for (r = [0, 90]) rotate([0, 0, r])
        translate([-6, -1.2, 0]) cube([12, 2.4, Hb - zf + 0.01]);
    }
    for (c = post_c) translate([c[0], c[1], Hb - 1]) cylinder(d = m3_clear, h = lid_t + 2);
    if (label != "")
      translate([Lb / 2, cyc, Hb + lid_t - 0.6])
        linear_extrude(1) text(label, size = 9, halign = "center", valign = "center",
                               font = "Liberation Sans:style=Bold");
  }
}
module lid_print() { translate([0, Wb, Hb + lid_t]) rotate([180, 0, 0]) lid_assembled(); }

// ------------------------------------------------------------------ stand-ins
module cable(pts, d = 3.5) for (i = [0 : len(pts) - 2])
  hull() { translate(pts[i]) sphere(d = d, $fn = 12); translate(pts[i + 1]) sphere(d = d, $fn = 12); }

module parts() {
  color("#222") translate([wall, bank_y, floor_t]) cube(bank);
  color("#111") translate([luna_x0 + luna_c / 2, cyc - luna_h / 2, floor_t]) cube([luna_d, luna_h, luna_w]);
  b0 = [brd_x, cyc - pcb[1] / 2, floor_t + leg_h];
  color("#1a5c2e") translate(b0) cube(pcb);
  color("#999") translate(b0 + [can_off - 9, pcb[1] / 2 - 9, pcb[2]]) cube([18, 18, module_h]);
  for (y = [(pcb[1] - row_gap) / 2, (pcb[1] + row_gap) / 2])
    color("#333") translate(b0 + [6, y - 1.27, -2.5]) cube([15 * 2.54, 2.54, 2.5]);
  // USB-C plug in the ESP32, USB-A plug in the bank, and the cable between
  be = wall + bank[0];
  color("#333") {
    translate([b0[0] + pcb[0] - 1, cyc - 5.5, usb_z - 3]) cube([22, 11, 6]);
    translate([be, bank_y + bank[1] / 2 - 4, 30]) cube([28, 8, 16]);
  }
  color("#333") cable([[b0[0] + pcb[0] + 21, cyc, usb_z], [Lb - 20, cab_y + 4, usb_z + 4],
                       [Lb - 4, cab_y, 52], [Lb + 14, cab_y, 52], [Lb + 30, cab_y - 6, 44],
                       [be + 36, bank_y + bank[1] / 2, 38], [be + 28, bank_y + bank[1] / 2, 38]]);
}

module preview() {
  color("#e8e4d8") difference() {
    body();
    if (cutaway) translate([-50, Wb - wall - 0.01, floor_t]) cube([250, wall + 1, Hb]);
  }
  if (explode >= 0) color("#d8d2c0", explode > 0 ? 0.6 : 1) translate([0, 0, explode]) lid_assembled();
  color("#e8e4d8") translate([cr_x, cr_y, floor_t]) cradle();
  parts();
}

// the three designs side by side, front ends lined up, lids on
module compare() {
  translate([0, 150, 0]) gate_box_closed();
  translate([0, 75, 0]) preview();
  translate([0, 0, 0]) sensor_box_closed();
}

// lid on, with the bank: for size comparisons
module flush_box_closed() { color("#e8e4d8") body(); color("#d8d2c0") lid_assembled();
                            color("#222") translate([wall, bank_y, floor_t]) cube(bank); }

if (part == "body") body();
else if (part == "lid") lid_print();
else if (part == "cradle") cradle();
else if (part == "compare") compare();
else preview();

echo(str("flush box ", Lb, " x ", Wb, " x ", Hb + lid_t, " mm"));
