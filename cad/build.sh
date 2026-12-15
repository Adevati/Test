#!/usr/bin/env bash
# Regenerates every STL in cad/stl/ (needs OpenSCAD 2021.01 or newer).
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p stl
build() { echo "-> stl/$1.stl"; openscad -q -o "stl/$1.stl" "${@:3}" "$2"; }
# Two-gate tablet timer: printer fit test, then one box per gate (docs/gate_box.md)
build fit_test             fit_test.scad
build stacked_box_body        stacked_box.scad -D 'part="body"'
build stacked_box_lid_start   stacked_box.scad -D 'part="lid"' -D 'label="START"'
build stacked_box_lid_finish  stacked_box.scad -D 'part="lid"' -D 'label="FINISH"'
build stacked_box_cradle      stacked_box.scad -D 'part="cradle"'
# The other box shapes we compared (gate_box.scad, flush_box.scad, sensor_box.scad)
# are not built; stacked_box.scad borrows the cradle and helpers from gate_box.scad.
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
