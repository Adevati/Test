#!/usr/bin/env bash
# Builds and runs the PC unit tests, then the compile check.
set -euo pipefail
cd "$(dirname "$0")/.."
out=$(mktemp -d)
g++ -std=gnu++17 -O1 -Wall -Wextra -Werror -ITimingGate \
  test_host/test_main.cpp TimingGate/gfx.cpp TimingGate/tfluna.cpp TimingGate/race.cpp \
  -o "$out/tests"
"$out/tests" "${1:-$out/preview.txt}"
./test_host/compile_check.sh
