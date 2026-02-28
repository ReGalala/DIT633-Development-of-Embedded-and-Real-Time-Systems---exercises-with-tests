#!/bin/bash
# EX2: Two-Arduino Parking Sensor – Simulation Tests (WP6)
gcc test_main.c logic.c -o test_ex2 -I../../WP3 -lm \
    || { echo "❌ Compilation failed"; exit 1; }
./test_ex2; exit $?
