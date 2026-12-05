#!/usr/bin/env bash
# Regenerates every STL in cad/stl/ (needs OpenSCAD 2021.01 or newer).
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p stl
build() { echo "-> stl/$1.stl"; openscad -q -o "stl/$1.stl" "${@:3}" "$2"; }
build gate_head_body   gate_head.scad     -D 'part="body"'
build gate_head_lid    gate_head.scad     -D 'part="lid"'
build pole_socket      pole_socket.scad
build base_box         base_box.scad      -D 'part="box"'
build base_box_lid     base_box.scad      -D 'part="lid"'
build display_mount    display_mount.scad
build visor_bracket    visor_bracket.scad
build button_puck      button_puck.scad   -D 'part="puck"'
build button_puck_base button_puck.scad   -D 'part="base"'
build tripod_adapter   tripod_adapter.scad
