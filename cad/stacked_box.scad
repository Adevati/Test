// Stacked gate box: the power bank lies flat on top, the ESP32 and the TF-Luna
// sit underneath it. One plain, low box: nothing sticks out but four small
// screw lugs for the lid.
//   - the bank rests on ledges round the walls, its port end at the back between
//     two corner lips: plug in (on), pull out (off) and charge it without opening
//     anything. It also holds the sensor and the board down from above;
//   - the TF-Luna lies on its long side on a pedestal, 25 mm behind the front
//     window, so the box is its own sun hood. Its cable can leave from either end
//     or from the back: there is room on all three sides;
//   - the ESP32 sits on the same cradle as the other boxes;
//   - a 1/4"-20 nut in a small boss in the floor, under the cradle.
// No shelf in the middle: the bank is the shelf, so the body prints in one piece
// without supports.
//
//   part = "body"   : print upright, floor on the bed. No supports.
//   part = "lid"    : print as it comes: flat side down, letters up. label = "START" / "FINISH" / "".
//   part = "cradle" : the same part as gate_box_cradle.stl.
//   part = "preview": assembled with stand-in parts. explode = lid lift (-1: no lid);
//                     cutaway = true leaves out the near wall; nobank = true leaves out the bank.
//   part = "check"  : the stand-in parts that overlap the body (should be empty).
include <common.scad>
use <gate_box.scad>     // cradle(), peaked(), yz_extrude(), xz_extrude()

part    = "preview";
label   = "";
explode = 0;
cutaway = false;
nobank  = false;
step    = 0;       // part = "step": assembly picture 1-7 for QUICK_START.md

// ---- From the fit test, as in gate_box.scad
nut_af  = 11.6;
pilot_d = 2.6;

// ---- Bought parts (keep in step with gate_box.scad)
bank     = [149.1, 68.1, 14.0];   // Anker 313 (A1229) lying flat: length, width, thickness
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
lid_t   = 2.0;
bank_cw = 1.5;                        // clearance on the bank's width: the fit test's BANK frame
bank_cl = 0.6;                        // and on its length
bank_ct = 0.8;                        // gap between its top and the lid
lip     = 2.5;                        // back lips reach this far over the bank's end
lip_t   = 2.0;
in_w    = bank[1] + bank_cw;          // 69.1
Wb      = in_w + 2 * wall;
Lb      = wall + bank[0] + bank_cl + lip_t;
cmp_h   = 36;                         // floor to the bank's underside: the USB-C plug sets it
ledge_z = floor_t + cmp_h;
Hb      = ledge_z + bank[2] + bank_ct;
ledge   = 3;                          // ledges the bank rests on, 45-degree undersides
cyc     = Wb / 2;
bank_x  = wall;
bank_y  = wall + bank_cw / 2;

// TF-Luna lying on its long side, lenses forward, on a pedestal that puts its top
// just under the bank
recess  = 25;
lx = luna_d + luna_c;                 // 14.1 front to back
ly = luna_w + luna_c;                 // 35.6 across
luna_x0 = wall + recess;              // its lens face
ped_top = ledge_z - 0.6 - luna_h;     // 0.6 mm under the bank
rim     = 2;                          // the pocket's walls
rim_h   = 3;                          // and their height above the pedestal
win      = [32, 18];                  // across, up; centred on the sensor
win_z0   = ped_top + (luna_h - win[1]) / 2;
win_flat = 6;
module window_2d() peaked(cyc, win[0], win_z0, win_z0 + win[1], win_flat);

// ESP32 cradle, room in front of it for the sensor's cable
cr_x  = luna_x0 + lx + 16;
cr_y  = cyc - cr_box[1] / 2;
brd_x = cr_x + (cr_box[0] - pcb[0]) / 2;
can_x = brd_x + can_off;
usb_z = floor_t + leg_h + pcb[2] + 1.6;

// tripod nut: at the box's mid-length, under the weight, in a boss in the open
// middle of the cradle (clear of its end bars and of the plugs under the board)
nut_xy   = [Lb / 2, cyc];
nut_skin = 1.2;
boss     = [17, 17, 8];

// cable slot in the back wall, open at the top (the bank closes it)
cab_w = 8;
cab_z = floor_t + 22;

// lid screw lugs on the outside of the long walls
lug     = [10, 6.5, 6];               // along, out, thick
lug_xc  = [16, Lb - 16];
lug_off = 3.3;                        // screw centre, out from the wall
lug_pts = [for (x = lug_xc, s = [-1, 1]) [x, s < 0 ? -lug_off : Wb + lug_off]];

// finger notches in the long walls, to lift the bank out
notch   = 26;

// ------------------------------------------------------------------ body
module body() {
  difference() {
    union() {
      difference() {
        cube([Lb, Wb, Hb]);
        translate([wall, wall, floor_t]) cube([Lb - wall - lip_t, in_w, Hb]);   // under the bank
        translate([wall, wall, ledge_z]) cube([Lb, in_w, Hb]);                  // the bank, open at the back
      }
      // corner lips that keep the bank in at the back; the ports sit between them
      for (y = [wall, Wb - wall - lip]) translate([Lb - lip_t, y, ledge_z - 0.01]) cube([lip_t, lip, Hb - ledge_z + 0.01]);
      // ledges round all four walls, flat on top, 45 degrees underneath
      // ledges, but not across the window or the cable slot: there they would hang
      // in the air with nothing under them
      difference() {
        ledges();
        translate([wall - 0.01, cyc - win[0] / 2 - 1, 0]) cube([ledge + 1, win[0] + 2, Hb]);
        translate([Lb - lip_t - ledge - 1, cyc - cab_w / 2, 0]) cube([ledge + 1.02, cab_w, Hb]);
      }
      // TF-Luna pedestal with a shallow pocket on top
      translate([luna_x0 - rim, cyc - ly / 2 - rim, floor_t - 0.01]) difference() {
        cube([lx + 2 * rim, ly + 2 * rim, ped_top - floor_t + rim_h + 0.01]);
        translate([rim, rim, ped_top - floor_t + 0.01]) cube([lx, ly, rim_h + 1]);
        // the front rim only at the corners, clear of the lenses
        translate([-1, rim + 5, ped_top - floor_t + 0.01]) cube([rim + 2, ly - 10, rim_h + 1]);
      }
      // L-shaped stops at the cradle's corners
      for (ix = [0, 1], iy = [0, 1]) {
        x0 = ix ? cr_x + cr_box[0] + 0.4 : cr_x - 1.4;
        y0 = iy ? cr_y + cr_box[1] + 0.4 : cr_y - 1.4;
        translate([x0, iy ? cr_y + cr_box[1] - 8 : y0, floor_t - 0.01]) cube([1, 9.4, 3]);
        translate([ix ? cr_x + cr_box[0] - 8 : x0, y0, floor_t - 0.01]) cube([9.4, 1, 3]);
      }
      // nut boss
      translate([nut_xy[0] - boss[0] / 2, nut_xy[1] - boss[1] / 2, 0]) cube(boss);
      // lid screw lugs, each on a 45-degree gusset
      for (x = lug_xc, s = [0, 1]) translate([x, s ? Wb : 0, 0]) mirror([0, s ? 0 : 1, 0])
        xz_extrude_y(lug[0]) polygon([[-0.01, Hb - lug[2] - lug[1]], [lug[1], Hb - lug[2]],
                                      [lug[1], Hb], [-0.01, Hb]]);
    }
    // front window
    yz_extrude(-1, wall + 2) window_2d();
    // cable slot in the back wall
    translate([Lb - lip_t - 1, cyc - cab_w / 2, cab_z]) cube([lip_t + 2, cab_w, Hb]);
    // finger notches
    for (y = [-1, Wb - wall - 1]) translate([Lb / 2 - notch / 2, y, ledge_z + 3]) cube([notch, wall + 2, Hb]);
    // lid screw pilot holes
    for (p = lug_pts) translate([p[0], p[1], Hb - 9]) cylinder(d = pilot_d, h = 10);
    // nut pocket, open to the top, thin skin underneath
    translate([nut_xy[0], nut_xy[1], 0]) {
      translate([0, 0, nut_skin]) cylinder(d = nut_af / cos(30), h = boss[2], $fn = 6);
      translate([0, 0, -1]) cylinder(d = 6.8, h = boss[2] + 2);
    }
  }
}

// a 2D shape drawn in (y-out, z), extruded along x, centred on x = 0
module xz_extrude_y(len) translate([-len / 2, 0, 0]) rotate([90, 0, 90]) linear_extrude(len) children();

// ledges: a 45-degree triangle along the inside of each wall, its top at ledge_z
module ledge_2d() polygon([[0, ledge_z - ledge], [ledge, ledge_z], [0, ledge_z]]);
module ledges() {
  // long walls
  for (s = [0, 1]) translate([0, s ? Wb - wall : wall, 0]) mirror([0, s ? 1 : 0, 0])
    translate([wall, 0, 0]) rotate([90, 0, 90]) linear_extrude(Lb - wall - lip_t) ledge_2d();
  // front and back walls
  for (s = [0, 1]) translate([s ? Lb - lip_t : wall, wall, 0]) mirror([s ? 1 : 0, 0, 0])
    rotate([90, 0, 0]) mirror([0, 0, 1]) linear_extrude(in_w) ledge_2d();
}

// ------------------------------------------------------------------ lid
module lid_assembled() {
  difference() {
    union() {
      translate([0, 0, Hb]) cube([Lb, Wb, lid_t]);
      for (p = lug_pts) translate([p[0] - lug[0] / 2, p[1] < 0 ? -lug[1] : Wb, Hb]) cube([lug[0], lug[1], lid_t]);
    }
    for (p = lug_pts) translate([p[0], p[1], Hb - 1]) cylinder(d = m3_clear, h = lid_t + 2);
    if (label != "")
      translate([Lb / 2, cyc, Hb + lid_t - 0.6])
        linear_extrude(1) text(label, size = 11, halign = "center", valign = "center",
                               font = "Liberation Sans:style=Bold");
  }
}
// printed as it sits on the box: flat underside on the bed, so the cut letters need no bridges
module lid_print() { translate([0, 0, -Hb]) lid_assembled(); }

// ------------------------------------------------------------------ stand-ins
module cable(pts, d = 3.5) for (i = [0 : len(pts) - 2])
  hull() { translate(pts[i]) sphere(d = d, $fn = 12); translate(pts[i + 1]) sphere(d = d, $fn = 12); }

b0 = [brd_x, cyc - pcb[1] / 2, floor_t + leg_h];
module bank_part() color("#222") translate([bank_x, bank_y, ledge_z]) cube(bank);
module electronics() {
  color("#111") translate([luna_x0, cyc - luna_w / 2, ped_top]) cube([luna_d, luna_w, luna_h]);
  color("#1a5c2e") translate(b0) cube(pcb);
  color("#999") translate(b0 + [can_off - 9, pcb[1] / 2 - 9, pcb[2]]) cube([18, 18, module_h]);
  for (y = [(pcb[1] - row_gap) / 2, (pcb[1] + row_gap) / 2])
    color("#333") translate(b0 + [6, y - 1.27, -2.5]) cube([15 * 2.54, 2.54, 2.5]);
  // USB-C plug (a big one: 8 mm tall, 12.5 wide)
  color("#333") translate([b0[0] + pcb[0] - 1, cyc - 6.25, usb_z - 4]) cube([22, 12.5, 8]);
}
module outside() {
  // USB-A plug in the bank and the cable round to the ESP32
  be = bank_x + bank[0];
  color("#333") translate([be, cyc - 8, ledge_z + 3]) cube([30, 16, 8]);
  color("#333") cable([[b0[0] + pcb[0] + 21, cyc, usb_z], [Lb - 14, cyc, usb_z - 4],
                       [Lb - 4, cyc, cab_z + 4], [Lb + 16, cyc, cab_z + 4], [Lb + 36, cyc, ledge_z + 7],
                       [be + 30, cyc, ledge_z + 7]]);
}

module preview() {
  color("#e8e4d8") difference() {
    body();
    if (cutaway) translate([-20, -20, floor_t]) cube([Lb + 40, 20 + wall + 0.01, Hb]);
  }
  if (explode >= 0) color("#d8d2c0", explode > 0 ? 0.6 : 1) translate([0, 0, explode]) lid_assembled();
  color("#e8e4d8") translate([cr_x, cr_y, floor_t]) cradle();
  if (!nobank) bank_part();
  electronics();
  outside();
}

// assembly pictures: everything placed so far, and this step's part lifted above its
// place in orange
module step_scene(n) {
  hi = "#f08a24";
  up = 24;
  usbc = [b0[0] + pcb[0] - 1, cyc - 6.25, usb_z - 4];
  color("#e8e4d8") body();
  // 1: nut
  color(n == 1 ? hi : "#9aa0a6") translate([nut_xy[0], nut_xy[1], nut_skin + (n == 1 ? up : 0)])
    difference() { cylinder(d = 11.1 / cos(30), h = 5.56, $fn = 6); translate([0, 0, -1]) cylinder(d = 6.35, h = 8); }
  // 2: sensor, lenses toward the window
  if (n >= 2) translate([0, 0, n == 2 ? up : 0]) {
    color(n == 2 ? hi : "#111") translate([luna_x0, cyc - luna_w / 2, ped_top]) cube([luna_d, luna_w, luna_h]);
    color("#4a5a8a") for (dy = [-8, 8]) translate([luna_x0 + 0.01, cyc + dy, ped_top + luna_h / 2])
      rotate([0, -90, 0]) cylinder(d = 8, h = 0.6);
  }
  // 3: board on its cradle, sensor wires already plugged on underneath
  if (n >= 3) {
    translate([0, 0, n == 3 ? up : 0]) {
      color(n == 3 ? hi : "#e8e4d8") translate([cr_x, cr_y, floor_t]) cradle();
      color("#1a5c2e") translate(b0) cube(pcb);
      color("#999") translate(b0 + [can_off - 9, pcb[1] / 2 - 9, pcb[2]]) cube([18, 18, module_h]);
    }
    color("#555") cable([[luna_x0 + lx / 2, cyc + luna_w / 2, ped_top + 8], [luna_x0 + lx / 2, cyc + luna_w / 2 + 8, ped_top + 2],
                         [cr_x + 14, cyc + 13, 14 + (n == 3 ? up : 0)]], d = 3);
  }
  // 4: USB cable into the board and out through the back slot
  // (its loose USB-A end waits outside until step 7)
  if (n >= 4) color(n == 4 ? hi : "#333") {
    translate(usbc) cube([22, 12.5, 8]);
    cable([[b0[0] + pcb[0] + 21, cyc, usb_z], [Lb - 14, cyc, usb_z - 4], [Lb - 4, cyc, cab_z + 4],
           [Lb + 16, cyc, cab_z + 4], [Lb + 36, cyc, ledge_z + 7], n < 7 ? [Lb + 50, cyc, ledge_z + 7] : [Lb + 30, cyc, ledge_z + 7]]);
    if (n < 7) translate([Lb + 50, cyc - 8, ledge_z + 3]) cube([30, 16, 8]);
  }
  // 5: power bank, ports at the back
  if (n >= 5) translate([0, 0, n == 5 ? up + 10 : 0]) {
    color(n == 5 ? hi : "#222") bank_part();
    color("#777") for (dy = [-14, 0, 12]) translate([bank_x + bank[0] - 0.5, cyc + dy - 4, ledge_z + 4.5]) cube([1, 8, 5]);
  }
  // 6: lid and its 4 screws
  if (n >= 6) translate([0, 0, n == 6 ? up : 0]) {
    color(n == 6 ? hi : "#d8d2c0") lid_assembled();
    color("#9aa0a6") for (p = lug_pts) translate([p[0], p[1], Hb + lid_t + (n == 6 ? 10 : 0)]) {
      cylinder(d = 5.5, h = 2); translate([0, 0, -10]) cylinder(d = 3, h = 10);
    }
  }
  // 7: plug the cable into the bank: on
  if (n >= 7) color(hi) translate([bank_x + bank[0], cyc - 8, ledge_z + 3]) cube([30, 16, 8]);
}

// lid on, with the bank: for size comparisons
module stacked_box_closed() { color("#e8e4d8") body(); color("#d8d2c0") lid_assembled(); }

// every stand-in part that overlaps the body, the cradle or the lid, and the cradle
// against the body. Faces that only touch (the bank on its ledges) show up with no volume.
module check() {
  intersection() { union() { body(); lid_assembled(); } union() { bank_part(); electronics(); } }
  intersection() { translate([cr_x, cr_y, floor_t]) cradle(); union() { bank_part(); electronics(); } }
  intersection() { bank_part(); electronics(); }
  intersection() { body(); translate([cr_x, cr_y, floor_t + 0.001]) cradle(); }
}

if (part == "body") body();
else if (part == "lid") lid_print();
else if (part == "cradle") cradle();
else if (part == "check") check();
else if (part == "step") step_scene(step);
else preview();

echo(str("stacked box ", Lb, " x ", Wb, " x ", Hb + lid_t, " mm (", Wb + 2 * lug[1], " across the lugs)"));
cr_end = cr_box[0] / 2 - (pcb[0] + 0.6) / 2 + 0.3 + 3;   // the cradle's end bars, as in cradle()
assert(nut_xy[0] - boss[0] / 2 > cr_x + cr_end && nut_xy[0] + boss[0] / 2 < cr_x + cr_box[0] - cr_end, "nut boss hits the cradle");
echo(str("sensor top ", ped_top + luna_h, ", bank underside ", ledge_z, ", window top ", win_z0 + win[1] + (win[0] - win_flat) / 2,
         ", USB-C plug top ", usb_z + 4));
