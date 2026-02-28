#!/bin/bash

# EX3a: Temperature Meter V2.0 – Simulation Tests
#
# HOW TO USE:
#   1. Implement adc_to_temp() in logic.c
#   2. Run: ./run_test.sh
#
#   float adc_to_temp(int adc_value);
#   Formula: VOUT = adc * 5000.0 / 1024.0  →  Temp = (VOUT - 500.0) / 10.0

gcc test_main.c logic.c -o test_ex3a -I.. -lm \
    || { echo "❌ Compilation failed"; exit 1; }

./test_ex3a
exit $?
