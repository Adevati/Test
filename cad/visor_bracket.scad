// Sun-visor bracket. Hooks over the TOP edge of the display board and holds a
// strip of 4 mm black corrugated plastic (or 5 mm foam board) that sticks out
// over the LED panels like a cap brim. Shade = contrast in direct sun.
// Print: lying flat (profile on the bed), no supports. Qty: 3.
include <common.scad>

board_t  = 6.5;    // display board thickness (1/4" plywood = 6.35)
sheet_t  = 4.6;    // visor sheet thickness + clearance (use 5.6 for 5 mm foam board)
reach    = 45;     // how far the lower jaw reaches forward from the board front
width    = 16;

// Profile in the (Y = forward, Z = up) plane, board back face at Y = 0,
// board top edge at Z = 0.
module profile() {
  // back plate, screwed to the back of the board
  translate([-4, -34]) square([4, 34 + 6 + sheet_t + 4]);
  // lower jaw: sits on the board's top edge and reaches out over the panels
  translate([-4, 0]) square([4 + board_t + reach, 6]);
  // upper jaw
  translate([-4, 6 + sheet_t]) square([4 + board_t + 22, 4]);
  // stop at the back of the slot
  translate([-4, 6]) square([4, sheet_t]);
  // front lip on the board face so the bracket can't slide backwards
  translate([board_t, -6]) square([3, 6]);
}

difference() {
  linear_extrude(height = width) profile();
  // screw hole through the back plate (into the back of the board)
  translate([-6, -20, width / 2]) rotate([0, 90, 0]) cylinder(d = wood_screw, h = 8);
}
