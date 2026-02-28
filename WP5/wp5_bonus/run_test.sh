#!/bin/bash

# wp5_bonus: Elevator Status Byte (bitpacking via command-line args)
#
# Byte layout: [engine_on:1][floor_pos:3][door_pos:2][brake1:1][brake2:1]
# Usage: ./main engine_on floor_pos door_pos brake1 brake2
#
# Valid ranges: engine_on 0-1, floor_pos 0-7, door_pos 0-3, brake1 0-1, brake2 0-1

gcc main.c -o main || { echo "❌ Compilation failed"; exit 1; }

PASS=0
FAIL=0

run_test() {
    local num=$1
    local desc=$2
    local args=$3
    local expected=$4

    echo "Running Test $num ($desc)..."
    result=$(./main $args 2>/dev/null)
    exit_code=$?

    # Check that expected hex string appears in output
    if echo "$result" | grep -qi "$expected"; then
        echo "✅ Test $num passed (got '$result', expected '$expected')"
        PASS=$((PASS+1))
    else
        echo "❌ Test $num failed"
        echo "   Args:     $args"
        echo "   Expected: $expected"
        echo "   Got:      $result"
        FAIL=$((FAIL+1))
    fi
}

run_error_test() {
    local num=$1
    local desc=$2
    local args=$3

    echo "Running Test $num ($desc → error expected)..."
    ./main $args > /dev/null 2>&1
    exit_code=$?
    if [ $exit_code -ne 0 ]; then
        echo "✅ Test $num passed (exit code $exit_code for invalid input)"
        PASS=$((PASS+1))
    else
        echo "❌ Test $num failed (expected non-zero exit for: $args)"
        FAIL=$((FAIL+1))
    fi
}

# ── Valid inputs ──────────────────────────────────────────────────────────────
# Byte:  [engine_on:1][floor_pos:3][door_pos:2][brake1:1][brake2:1]
# Test 1: 1 7 1 1 0 → 1|111|01|1|0 = 11110110 = 0xF6  (from instructions)
run_test 1 "example from instructions: 1 7 1 1 0" "1 7 1 1 0" "0xF6"

# Test 2: 0 0 0 0 0 → 00000000 = 0x00  (all zero)
run_test 2 "all zeros: 0 0 0 0 0" "0 0 0 0 0" "0x00"

# Test 3: 1 0 3 1 1 → 1|000|11|1|1 = 10001111 = 0x8F
run_test 3 "engine on, floor 0, door open, both brakes: 1 0 3 1 1" "1 0 3 1 1" "0x8F"

# Test 4: 0 7 3 0 0 → 0|111|11|0|0 = 01111100 = 0x7C
run_test 4 "engine off, floor 7, door 3, no brakes: 0 7 3 0 0" "0 7 3 0 0" "0x7C"

# Test 5: 1 4 2 0 1 → 1|100|10|0|1 = 11001001 = 0xC9
run_test 5 "engine on, floor 4, door 2, brake2 only: 1 4 2 0 1" "1 4 2 0 1" "0xC9"

# ── Error cases ───────────────────────────────────────────────────────────────

# Test 6: Too few arguments (4 instead of 5)
run_error_test 6 "too few arguments" "1 7 1 1"

# Test 7: Too many arguments (6 instead of 5)
run_error_test 7 "too many arguments" "1 7 1 1 0 99"

# Test 8: No arguments
run_error_test 8 "no arguments" ""

# Test 9: engine_on out of range (2, valid: 0-1)
run_error_test 9 "engine_on=2 (invalid, max 1)" "2 7 1 1 0"

# Test 10: floor_pos out of range (8, valid: 0-7)
run_error_test 10 "floor_pos=8 (invalid, max 7)" "1 8 1 1 0"

# Test 11: door_pos out of range (4, valid: 0-3)
run_error_test 11 "door_pos=4 (invalid, max 3)" "1 7 4 1 0"

# Test 12: brake1 out of range (2, valid: 0-1)
run_error_test 12 "brake1=2 (invalid, max 1)" "1 7 1 2 0"

# Test 13: Non-numeric argument
run_error_test 13 "non-numeric argument 'abc'" "1 abc 1 1 0"

echo ""
echo "Results: $PASS passed, $FAIL failed"
