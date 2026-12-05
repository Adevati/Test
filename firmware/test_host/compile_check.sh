#!/usr/bin/env bash
# Compile-checks every firmware source on a PC against stub headers, for both
# unit types, both scoreboard kits, and both Arduino-ESP32 core generations (2.x / IDF 4.4 and
# 3.x / IDF 5). Catches typos and type errors; it does NOT replace a real build.
set -euo pipefail
cd "$(dirname "$0")/.."
SRC=TimingGate
fail=0
# unit:kit  1:1 = scoreboard, one-gate kit   1:0 = scoreboard, full kit   0:1 = gate head
for combo in 1:1 1:0 0:1; do
  unit=${combo%%:*}; kit=${combo#*:}
  for core in "2 ESP_IDF_VERSION_VAL(4,4,7)" "3 ESP_IDF_VERSION_VAL(5,1,4)"; do
    major=${core%% *}; idf=${core#* }
    for f in "$SRC"/*.cpp; do
      if ! g++ -std=gnu++17 -fsyntax-only -Wall -Wextra -Werror -Wno-unused-parameter \
          -DARDUINO=10819 -DBUILD_DISPLAY_UNIT=$unit -DONE_GATE_KIT=$kit \
          -DESP_ARDUINO_VERSION_MAJOR=$major "-DESP_IDF_VERSION=$idf" \
          -Itest_host/stubs -I"$SRC" -x c++ "$f"; then
        echo "FAIL: $f (display=$unit kit=$kit core=$major)"; fail=1
      fi
    done
    # the .ino is plain C++ too
    g++ -std=gnu++17 -fsyntax-only -Itest_host/stubs -I"$SRC" -x c++ "$SRC/TimingGate.ino" || fail=1
    echo "checked display=$unit one_gate_kit=$kit core=$major"
  done
done
exit $fail
