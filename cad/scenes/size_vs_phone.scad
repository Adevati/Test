// Size check: the three gate box designs against a phone-sized outline
// (163 x 78 mm, a recent iPhone Pro Max). view = "side" or "top".
// Render with:
//   openscad -o side.png --projection=ortho --colorscheme=Tomorrow --camera=370,0,38,90,0,0,780 -D 'view="side"' size_vs_phone.scad
//   openscad -o top.png  --projection=ortho --colorscheme=Tomorrow --camera=370,5,0,0,0,0,780  -D 'view="top"'  size_vs_phone.scad
use <../gate_box.scad>
use <../flush_box.scad>
use <../sensor_box.scad>
use <../stacked_box.scad>
view = "side";
ph = [163, 78];
gap = 45;
// x where each design starts (front of its hood or face), its length, label, size, width
d = [[0, 176, "NOW", "6.9 x 2.3 x 3.1 in", 59.4],
     [176 + gap, 153.6, "FLUSH", "6.0 x 2.3 x 2.9 in", 58.4],
     [176 + gap + 153.6 + gap, 115, "SMALL", "4.5 x 1.6 x 1.9 in", 41],
     [176 + gap + 153.6 + gap + 115 + gap, 153.7, "STACKED", "6.1 x 2.9 x 2.2 in", 73.6]];
module frame2d() difference() { offset(r = 12) offset(delta = -12) square(ph);
                                offset(r = 10.5) offset(delta = -13.5) square(ph); }
module label(i) {
  c = d[i][0] + d[i][1] / 2;
  color("#222") {
    translate([c, 0, -16]) children(0);
    translate([c, 0, -30]) children(1);
  }
}
module txt(t, s) linear_extrude(1) text(t, size = s, halign = "center", valign = "center", font = "Liberation Sans:style=Bold");
module boxes() {
  translate([d[0][0] + 25, 0, 0]) gate_box_closed();
  translate([d[1][0], 0, 0]) flush_box_closed();
  translate([d[2][0] + 25, 0, 0]) sensor_box_closed();
  translate([d[3][0], 0, 0]) stacked_box_closed();
}
if (view == "side") {
  boxes();
  for (i = [0:3]) {
    c = d[i][0] + d[i][1] / 2;
    color("#d03030") translate([c - ph[0] / 2, -4, 0]) rotate([90, 0, 0]) linear_extrude(1) frame2d();
    color("#222") translate([c, -6, -14]) rotate([90, 0, 0]) txt(d[i][2], 11);
    color("#444") translate([c, -6, -30]) rotate([90, 0, 0]) txt(d[i][3], 8);
  }
  color("#d03030") translate([d[0][0], -6, 100]) rotate([90, 0, 0])
    linear_extrude(1) text("red = iPhone Pro Max outline", size = 8, valign = "center", font = "Liberation Sans:style=Bold");
} else {
  boxes();
  for (i = [0:3]) {
    c = d[i][0] + d[i][1] / 2;
    color("#d03030") translate([c - ph[0] / 2, d[i][4] / 2 - ph[1] / 2, 90]) linear_extrude(1) frame2d();
    color("#222") translate([c, -32, 0]) txt(d[i][2], 11);
    color("#444") translate([c, -50, 0]) txt(d[i][3], 8);
  }
}
