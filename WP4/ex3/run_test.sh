#!/bin/bash
# EX3: NeoPixel Ring + Overflow LED – Simulation Tests
gcc test_main.c logic.c -o test_ex3 -I../../WP3 \
    || { echo "❌ Compilation failed"; exit 1; }
./test_ex3; exit $?
