#!/bin/bash

# EX2: Temperature and Light Meter – Simulation Tests
#
# HOW TO USE:
#   1. Implement classify() and apply_leds() in logic.c
#   2. Run: ./run_test.sh
#
#   int classify(float temp_c, int light_pct);  → LED_GREEN / LED_RED / LED_YELLOW
#   void apply_leds(int result);                → drives LED pins

gcc test_main.c logic.c -o test_ex2 -I.. \
    || { echo "❌ Compilation failed"; exit 1; }

./test_ex2
exit $?
