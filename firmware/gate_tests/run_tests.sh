#!/usr/bin/env bash
# Builds and runs the gate logic tests on a PC (g++), then rebuilds page.h.
set -euo pipefail
cd "$(dirname "$0")"
g++ -std=gnu++17 -Wall -Wextra -Werror -O1 -I../Gate -o /tmp/gate_tests \
    test_core.cpp ../Gate/core.cpp ../Gate/tfluna.cpp
/tmp/gate_tests
