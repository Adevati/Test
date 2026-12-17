#!/usr/bin/env bash
# Regenerates every STL in cad/stl/ (needs OpenSCAD 2021.01 or newer).
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p stl
build() { echo "-> stl/$1.stl"; openscad -q -o "stl/$1.stl" "${@:3}" "$2"; }
# Two-gate tablet timer: printer fit test, then one box per gate (docs/gate_box.md)
build fit_test             fit_test.scad
build drill_box_body        drill_box.scad -D 'part="body"'
build drill_box_lid_start   drill_box.scad -D 'part="lid"' -D 'label="START"'
build drill_box_lid_finish  drill_box.scad -D 'part="lid"' -D 'label="FINISH"'
build bank_holder           drill_box.scad -D 'part="bank_holder"'
# The other box shapes we tried (gate_box.scad, flush_box.scad, sensor_box.scad,
# stacked_box.scad and side_box.scad, which held the bank inside) are not built.
# OLD DESIGNS below, kept for reference: don't print these for the tablet timer
# One-gate finish kit
build display_box        display_box.scad   -D 'part="box"'
build display_box_mirror display_box.scad   -D 'part="box_mirror"'
build display_box_lid    display_box.scad   -D 'part="lid"'
build bar_clamp        display_frame.scad -D 'part="bar_clamp"'
build box_clamp        display_frame.scad -D 'part="box_clamp"'
build tripod_adapter   tripod_adapter.scad
build tripod_adapter_5_8 tripod_adapter.scad -D 'thread="5/8"'
# Expansion: wireless gate heads, start button / touch pad
build gate_head_body   gate_head.scad     -D 'part="body"'
build gate_head_lid    gate_head.scad     -D 'part="lid"'
build pole_socket      pole_socket.scad
build button_puck      button_puck.scad   -D 'part="puck"'
build button_puck_base button_puck.scad   -D 'part="base"'
