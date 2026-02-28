#!/bin/bash
# EX2b: Temperature and Light Meter – Simulation Tests (WP5)
gcc test_main.c logic.c -o test_ex2b -I../../WP3 \
    || { echo "❌ Compilation failed"; exit 1; }
./test_ex2b; exit $?
