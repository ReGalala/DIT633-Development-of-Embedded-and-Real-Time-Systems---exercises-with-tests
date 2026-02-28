#!/bin/bash
# EX1: Temperature → LED Bar – Simulation Tests
gcc test_main.c logic.c -o test_ex1 -I../../WP3 \
    || { echo "❌ Compilation failed"; exit 1; }
./test_ex1; exit $?
