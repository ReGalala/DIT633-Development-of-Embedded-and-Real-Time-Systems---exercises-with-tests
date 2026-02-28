#!/bin/bash
# EX2: Analog Timer – Simulation Tests
gcc test_main.c logic.c -o test_ex2 -I../../WP3 \
    || { echo "❌ Compilation failed"; exit 1; }
./test_ex2; exit $?
