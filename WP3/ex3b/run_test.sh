#!/bin/bash

# EX3b: Keyboard Scanning – Simulation Tests
#
# HOW TO USE:
#   1. Implement scan_keypad() and sim_press_key() in logic.c
#   2. Run: ./run_test.sh
#
# scan_keypad()        → drives rows LOW, reads column pins, returns key char
# sim_press_key(r, c)  → helper that makes the column go LOW when matching row
#                        is driven (simulates the keypad matrix circuit)

gcc test_main.c logic.c -o test_ex3b -I.. \
    || { echo "❌ Compilation failed"; exit 1; }

./test_ex3b
exit $?
