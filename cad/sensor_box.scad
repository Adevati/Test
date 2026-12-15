// Small gate box: just the TF-Luna and the ESP32. The power bank goes on the
// tripod leg (hook-and-loop strap or two rubber bands) on its 1 ft USB cable.
// Same cradle, window, hood and tripod nut as gate_box.scad.
//
//   part = "body"   : print upright, floor on the bed. No supports.
//   part = "lid"    : print top face down. No supports. label = "START" / "FINISH" / "".
//   part = "cradle" : the same part as gate_box_cradle.stl.
//   part = "preview": assembled with stand-in parts. explode = lid lift (-1: no lid).
//   part = "compare": next to the big gate box, to scale.
//   part = "tripod" : on a tripod, with the bank strapped to a leg.
include <common.scad>
use <gate_box.scad>    // cradle(), gate_box_closed(), peaked(), yz_extrude()

part    = "preview";
label   = "";
explode = 0;
cutaway = false;

// ---- From the fit test, as in gate_box.scad
nut_af  = 11.6;
pilot_d = 2.6;

// ---- Bought parts (keep in step with gate_box.scad)
bank     = [149.1, 14.0, 68.1];
pcb      = [51.74, 29.0, 1.6];
row_gap  = 25.64;
module_h = 3.2;
can_off  = 15.3;
luna_c   = 0.6;
cr_box   = [58, 34];   // the cradle's outside size
leg_h    = 28;         // the cradle's height to the board

// ---- Box
wall    = 2.0;
floor_t = 8;
lid_t   = 2.0;
in_w    = 37;                    // cradle + its floor stops
Wb      = in_w + 2 * wall;
cyc     = Wb / 2;
lx = luna_d + luna_c;            // TF-Luna on its short end, cable end up
ly = luna_h + luna_c;
lz = luna_w + luna_c;
luna_back = wall + lx;
rib_t   = 2;
Hb      = floor_t + lz + 0.5;    // the lid holds the TF-Luna down
cr_x    = 23;                    // room behind the sensor for its cable
cr_y    = cyc - cr_box[1] / 2;
brd_x   = cr_x + (cr_box[0] - pcb[0]) / 2;
can_x   = brd_x + can_off;
post    = 5.5;
Lb      = cr_x + cr_box[0] + 1.6 + post + wall;   // back posts sit behind the cradle
posts   = [[wall, wall], [wall, Wb - wall - post],
           [Lb - wall - post, wall], [Lb - wall - post, Wb - wall - post]];
post_c  = [for (p = posts) [p[0] + post / 2, p[1] + post / 2]];
nut_xy  = [40, cyc];             // under the open middle of the cradle
nut_skin = 1.2;

// window and hood, as in gate_box.scad
win      = [18, 32];
win_z0   = floor_t + (luna_w - win[1]) / 2;
win_flat = 6;
hood_len = 25;
hood_t   = 2;
module window_2d() peaked(cyc, win[0], win_z0, win_z0 + win[1], win_flat);
module hood_2d() {
  offset(delta = hood_t) window_2d();
  translate([cyc - win[0] / 2 - hood_t, 0]) square([win[0] + 2 * hood_t, win_z0 + 1]);
}

// USB-C plug: goes out through a slot in the back wall, open at the top
usb_z = floor_t + leg_h + pcb[2] + 1.6;
usb_w = 14;

// ------------------------------------------------------------------ body
module body() {
  difference() {
    union() {
      difference() {
        union() {
          cube([Lb, Wb, Hb]);
          yz_extrude(-hood_len, hood_len + 0.01) hood_2d();
        }
        translate([wall, wall, floor_t]) cube([Lb - 2 * wall, in_w, Hb]);
      }
      for (p = posts) translate([p[0], p[1], floor_t - 0.01]) cube([post, post, Hb - floor_t + 0.01]);
      for (y = [cyc - ly / 2 - rib_t, cyc + ly / 2])
        translate([wall - 0.01, y, floor_t - 0.01]) cube([12, rib_t, 24]);
      translate([luna_back, cyc - 4, floor_t - 0.01]) cube([3, 8, 6]);
      for (ix = [0, 1], iy = [0, 1]) {
        x0 = ix ? cr_x + cr_box[0] + 0.4 : cr_x - 1.4;
        y0 = iy ? cr_y + cr_box[1] + 0.4 : cr_y - 1.4;
        translate([x0, iy ? cr_y + cr_box[1] - 8 : y0, floor_t - 0.01]) cube([1, 9.4, 3]);
        translate([ix ? cr_x + cr_box[0] - 8 : x0, y0, floor_t - 0.01]) cube([9.4, 1, 3]);
      }
    }
    yz_extrude(-hood_len - 1, hood_len + wall + 2) window_2d();
    translate([Lb - wall - 1, cyc - usb_w / 2, usb_z - 5]) cube([wall + 2, usb_w, Hb]);
    for (c = post_c) translate([c[0], c[1], Hb - 12]) cylinder(d = pilot_d, h = 13);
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
      // keeps the ESP32 on its cradle: stops just above the metal can
      zf = floor_t + leg_h + pcb[2] + module_h + 0.5;
      translate([can_x, cyc, zf]) for (r = [0, 90]) rotate([0, 0, r])
        translate([-6, -1.2, 0]) cube([12, 2.4, Hb - zf + 0.01]);
    }
    for (c = post_c) translate([c[0], c[1], Hb - 1]) cylinder(d = m3_clear, h = lid_t + 2);
    if (label != "")
      translate([Lb / 2 + 4, cyc, Hb + lid_t - 0.6])
        linear_extrude(1) text(label, size = 7, halign = "center", valign = "center",
                               font = "Liberation Sans:style=Bold");
  }
}
module lid_print() { translate([0, Wb, Hb + lid_t]) rotate([180, 0, 0]) lid_assembled(); }

// ------------------------------------------------------------------ stand-ins
module parts() {
  color("#111") translate([wall + luna_c / 2, cyc - luna_h / 2, floor_t]) cube([luna_d, luna_h, luna_w]);
  b0 = [brd_x, cyc - pcb[1] / 2, floor_t + leg_h];
  color("#1a5c2e") translate(b0) cube(pcb);
  color("#999") translate(b0 + [can_off - 9, pcb[1] / 2 - 9, pcb[2]]) cube([18, 18, module_h]);
  color("#555") translate(b0 + [pcb[0] - 7, pcb[1] / 2 - 4.5, pcb[2]]) cube([7.5, 9, 3.2]);
  for (y = [(pcb[1] - row_gap) / 2, (pcb[1] + row_gap) / 2])
    color("#333") translate(b0 + [6, y - 1.27, -2.5]) cube([15 * 2.54, 2.54, 2.5]);
  // USB-C plug and the start of its cable
  color("#333") translate([b0[0] + pcb[0] - 1, cyc - 5.5, usb_z - 3]) cube([22, 11, 6]);
  color("#333") translate([b0[0] + pcb[0] + 20, cyc, usb_z]) rotate([0, 90, 0]) cylinder(d = 3.5, h = 12);
}

module preview() {
  color("#e8e4d8") difference() {
    body();
    if (cutaway) translate([-50, Wb - wall - 0.01, floor_t]) cube([250, wall + 1, Hb]);
  }
  if (explode >= 0) color("#d8d2c0", 0.6) translate([0, 0, explode]) lid_assembled();
  color("#e8e4d8") translate([cr_x, cr_y, floor_t]) cradle();
  parts();
}

// ------------------------------------------------------------------ scenes
module tag(t, s = 7) color("#333") linear_extrude(0.6) text(t, size = s, halign = "center", font = "Liberation Sans:style=Bold");

module compare() {
  // big box behind, small box in front, hoods to the left; a loose TF-Luna and
  // ESP32 in front for scale
  translate([0, 75, 0]) gate_box_closed();
  color("#e8e4d8") body();
  color("#d8d2c0") lid_assembled();
  translate([0, -45, 0]) {
    color("#111") cube([luna_w, luna_h, luna_d]);
    color("#1a5c2e") translate([45, 0, 0]) cube(pcb);
    color("#999") translate([45 + can_off - 9, pcb[1] / 2 - 9, pcb[2]]) cube([18, 18, module_h]);
  }
}

// generic phone/camera tripod, head at z = 0, legs to the ground at -h
module tripod(h = 480) {
  color("#2b2b2b") {
    translate([0, 0, -30]) cylinder(d = 34, h = 30);          // head
    translate([0, 0, -h * 0.35]) cylinder(d = 16, h = h * 0.35 - 30);   // centre column
    for (a = [0, 120, 240]) rotate([0, 0, a])
      translate([12, 0, -30]) rotate([0, -24, 0]) translate([0, 0, -h * 1.05]) cylinder(d = 16, h = h * 1.05);
  }
  color("#888") cylinder(d = 6.35, h = 5);                      // 1/4"-20 screw
}

module tripod_scene() {
  h = 480;
  tripod(h);
  // box on the head: hood points across the lane (toward -x)
  translate([-nut_xy[0], -cyc, 0]) { color("#e8e4d8") body(); color("#d8d2c0") lid_assembled(); }
  // bank strapped to the back leg, ports up, with the USB-A plug in its top end
  translate([12, 0, -30]) rotate([0, -24, 0]) {
    color("#222") translate([8.5, -bank[2] / 2, -60 - bank[0]]) cube([bank[1], bank[2], bank[0]]);
    color("#333") translate([8.5 + 2, -6, -60]) cube([10, 12, 28]);
    for (z = [-60 - 30, -60 - bank[0] + 12]) color("#c33") translate([0, 0, z])
      difference() {
        translate([-9.5, -bank[2] / 2 - 1.5, 0]) cube([bank[1] + 8.5 + 11, bank[2] + 3, 18]);
        translate([-8, -bank[2] / 2, -1]) cube([bank[1] + 8.5 + 8, bank[2], 20]);
      }
  }
  // the cable: box's back wall, down and round to the bank's plug
  pts = [[Lb - nut_xy[0] + 12, 0, usb_z], [Lb - nut_xy[0] + 30, 0, usb_z - 15], [Lb - nut_xy[0] + 32, 0, -25],
         [55, 0, -45], [35, 0, -45], [30, 0, -35]];
  color("#333") for (i = [0 : len(pts) - 2]) hull() { translate(pts[i]) sphere(d = 3.5, $fn = 12); translate(pts[i + 1]) sphere(d = 3.5, $fn = 12); }
}

// lid on, with the bank: for flush_box.scad's size comparison
module sensor_box_closed() { color("#e8e4d8") body(); color("#d8d2c0") lid_assembled(); }

if (part == "body") body();
else if (part == "lid") lid_print();
else if (part == "cradle") cradle();
else if (part == "compare") compare();
else if (part == "tripod") tripod_scene();
else preview();

echo(str("small box ", Lb, " x ", Wb, " x ", Hb + lid_t, " mm (+", hood_len, " mm hood)"));
