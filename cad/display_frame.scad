// Display frame parts: no plywood needed. The P10 panels' own magnets stick to
// two horizontal 1" x 1/8" steel flat bars; these clamps hold the bars and the
// electronics box on a 3/4" PVC pole. Every clamp slides along the pole and
// locks with an M3 set screw + nut, so the bars can be moved to line up with
// your panels' magnet rows.
//   part = "bar_clamp" : Qty 2. Print as exported (collar standing on the bed),
//                        no supports. The bar slides sideways through the slot;
//                        an M3 x 10 mm screw in the top locks it.
//   part = "box_clamp" : Qty 2. Print as exported, no supports. Bolts to the
//                        display box's corner tabs with 2 x M3 x 16 mm + nuts.
// Orientation in use: pole axis vertical, +X points at the runners.
include <common.scad>

part = "bar_clamp";

// ---- bar clamp
bar_clear = 0.6;
slot_h    = bar_w + bar_clear;      // vertical opening for the bar
slot_t    = bar_t + 0.5;            // front-to-back opening for the bar
jaw_bot   = 3;
jaw_top   = 6;                      // thick enough for the locking screw
front_t   = 1.6;                    // thin front strap: the magnets touch the bar beside it
back_t    = 2.5;
clamp_w   = 36;                     // width along the bar
clamp_h   = jaw_bot + slot_h + jaw_top;
slot_x0   = collar_od / 2 - 1 + back_t;

module bar_clamp() {
  difference() {
    union() {
      collar(clamp_h, 180);                       // set screw faces the back
      translate([collar_od / 2 - 1 - 6, -clamp_w / 2, 0])
        cube([6 + back_t + slot_t + front_t, clamp_w, clamp_h]);
    }
    translate([0, 0, -1]) cylinder(d = collar_bore, h = clamp_h + 2);
    // the bar slot, open at both sides
    translate([slot_x0, -clamp_w / 2 - 1, jaw_bot]) cube([slot_t, clamp_w + 2, slot_h]);
    // bar-locking screw: M3 cuts its own thread straight down onto the bar's top edge
    translate([slot_x0 + slot_t / 2, 0, jaw_bot + slot_h - 1]) cylinder(d = m3_pilot, h = jaw_top + 2);
  }
}

// ---- box clamp
box_out_y = 66.8;                   // display_box.scad out_y
tab       = 14;                     // display_box.scad tab size
bar_len   = box_out_y + 2 * tab;
hole_off  = box_out_y / 2 + tab / 2;
plate_t   = 5;
box_h     = 16;

module box_clamp() {
  difference() {
    union() {
      collar(box_h, 90);                          // set screw faces sideways
      translate([-collar_od / 2 - plate_t + 1, -bar_len / 2, 0]) cube([plate_t, bar_len, box_h]);
      // web joining plate and collar
      translate([-collar_od / 2 - plate_t + 1, -collar_od / 2 + 2, 0]) cube([collar_od / 2, collar_od - 4, box_h]);
    }
    translate([0, 0, -1]) cylinder(d = collar_bore, h = box_h + 2);
    for (s = [-1, 1])
      translate([-collar_od / 2 - plate_t - 1, s * hole_off, box_h / 2]) rotate([0, 90, 0]) cylinder(d = m3_clear, h = plate_t + 4);
  }
}

if (part == "bar_clamp") bar_clamp();
else if (part == "box_clamp") box_clamp();
else { bar_clamp(); translate([0, 0, -40]) box_clamp(); }
