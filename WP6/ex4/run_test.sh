#!/bin/bash
# EX4: Pulse Oximeter – Simulation Tests (WP6)
gcc test_main.c logic.c -o test_ex4 -I../../WP3 \
    || { echo "❌ Compilation failed"; exit 1; }
./test_ex4; exit $?
