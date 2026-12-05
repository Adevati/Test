// Start/finish button puck: a heavy-ish base for one arcade button with a
// 3.5 mm cable. Uses:
//   * PAD mode start "touch pad": athlete keeps a hand/foot on it, the clock
//     starts the instant they lift off
//   * press-to-start button, or a "slap the button" finish for obstacle courses
//   part = "puck" : print top-down (button face on the bed), no supports
//   part = "base" : print flat
// Set button_d = 60.5 (and puck_d = 100) for a 60 mm dome button.
include <common.scad>

part     = "puck";
button_d = 30.2;
puck_d   = 80;
height   = 42;      // room for the microswitch under a 30 mm button
wall     = 2.6;
top_t    = 3;

module puck() {
  difference() {
    union() {
      cylinder(d1 = puck_d - 8, d2 = puck_d, h = height);  // modelled upside down
    }
    translate([0, 0, top_t]) cylinder(d1 = puck_d - 8 - 2 * wall, d2 = puck_d - 2 * wall, h = height);
    translate([0, 0, -1]) cylinder(d = button_d, h = top_t + 2);
    // cable notch at the (open) bottom rim
    translate([puck_d / 2 - 6, -3, height - 7]) cube([10, 6, 8]);
  }
  // ledge ring for the base plate
  translate([0, 0, height - 5]) difference() {
    cylinder(d = puck_d - 2 * wall, h = 2);
    translate([0, 0, -1]) cylinder(d = puck_d - 2 * wall - 5, h = 4);
  }
}

module base() {
  difference() {
    cylinder(d = puck_d - 2 * wall - 0.6, h = 3);
    // cable notch
    translate([(puck_d - 2 * wall) / 2 - 7, -3, -1]) cube([10, 6, 5]);
    // zip-tie strain relief
    for (s = [-1, 1]) translate([(puck_d - 2 * wall) / 2 - 16, s * 5, -1]) cylinder(d = 3.5, h = 5);
  }
}

if (part == "puck") puck();
else if (part == "base") base();
else { puck(); translate([puck_d + 10, 0, 0]) base(); }
