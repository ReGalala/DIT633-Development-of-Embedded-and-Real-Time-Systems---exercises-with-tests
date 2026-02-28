#!/bin/bash

# EX4: Keyboard Scanning V2.0 – Simulation Tests
#
# HOW TO USE:
#   1. Implement get_key(), process_key(), and sim_set_key() in logic.c
#   2. Run: ./run_test.sh
#
# get_key()           → wraps keypad.h getKey(); returns pressed char or '\0'
# process_key(key)    → handles a detected key (prints to serial/stdout)
# sim_set_key(key)    → test helper to simulate a key press

gcc test_main.c logic.c -o test_ex4 -I.. \
    || { echo "❌ Compilation failed"; exit 1; }

./test_ex4
exit $?
