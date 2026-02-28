#!/bin/bash
# EX1: Parking Assistance System – Simulation Tests (WP6)
gcc test_main.c logic.c -o test_ex1 -I../../WP3 -lm \
    || { echo "❌ Compilation failed"; exit 1; }
./test_ex1; exit $?
