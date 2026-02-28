#!/bin/bash
# EX2a: Temperature Meter 5 LEDs – Simulation Tests (WP5)
gcc test_main.c logic.c -o test_ex2a -I../../WP3 \
    || { echo "❌ Compilation failed"; exit 1; }
./test_ex2a; exit $?
