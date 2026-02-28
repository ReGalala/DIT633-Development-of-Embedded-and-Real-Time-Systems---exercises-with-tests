#!/bin/bash
# EX3: Stargate – Simulation Tests (WP6)
gcc test_main.c logic.c -o test_ex3 -I../../WP3 \
    || { echo "❌ Compilation failed"; exit 1; }
./test_ex3; exit $?
