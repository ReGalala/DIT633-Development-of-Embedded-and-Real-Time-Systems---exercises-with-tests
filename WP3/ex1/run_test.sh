#!/bin/bash

# EX1: LED Blink + Button – Simulation Tests
#
# HOW TO USE:
#   1. Write your Arduino logic in logic.c (implement update_leds())
#   2. Run this script: ./run_test.sh
#
# The function to implement (in logic.c):
#   void update_leds(unsigned long now_ms, int button,
#                    int *led1, int *led2, unsigned long *last_toggle);
#
# No Arduino board needed – harness.h provides the simulation.

gcc test_main.c logic.c -o test_ex1 -I.. \
    || { echo "❌ Compilation failed"; exit 1; }

./test_ex1
exit $?
