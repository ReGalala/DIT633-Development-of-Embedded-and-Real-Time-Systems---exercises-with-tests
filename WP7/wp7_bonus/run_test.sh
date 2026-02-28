#!/bin/bash

# wp7_bonus: Fibonacci Sequence (linked list, no recursion)
#
# Takes one command-line argument N and outputs the N-th Fibonacci number.
# Based on the example: main.exe 5 → 3
# Sequence (1-indexed input, 0-based Fibonacci):
#   N=1 → 0,  N=2 → 1,  N=3 → 1,  N=4 → 2,  N=5 → 3
#   N=6 → 5,  N=7 → 8,  N=8 → 13, N=9 → 21, N=10 → 55

gcc main.c -o main || { echo "❌ Compilation failed"; exit 1; }

PASS=0
FAIL=0

run_test() {
    local num=$1
    local n_arg=$2
    local expected=$3

    echo "Running Test $num (main $n_arg → expected $expected)..."
    result=$(./main "$n_arg" 2>/dev/null | tr -d '[:space:]')

    if [ "$result" = "$expected" ]; then
        echo "✅ Test $num passed (got $result)"
        PASS=$((PASS+1))
    else
        echo "❌ Test $num failed (expected $expected, got $result)"
        FAIL=$((FAIL+1))
    fi
}

run_error_test() {
    local num=$1
    local desc=$2
    shift 2

    echo "Running Test $num ($desc → error expected)..."
    ./main "$@" > /dev/null 2>&1
    if [ $? -ne 0 ]; then
        echo "✅ Test $num passed (non-zero exit for invalid input)"
        PASS=$((PASS+1))
    else
        echo "❌ Test $num failed (expected error exit)"
        FAIL=$((FAIL+1))
    fi
}

# ── Known Fibonacci values ────────────────────────────────────────────────────
# Sequence: 0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55, ...
#   input N → F[N-1]

run_test  1  "1"   "0"    #  F[0]  = 0
run_test  2  "2"   "1"    #  F[1]  = 1
run_test  3  "3"   "1"    #  F[2]  = 1
run_test  4  "4"   "2"    #  F[3]  = 2
run_test  5  "5"   "3"    #  F[4]  = 3  ← from instructions example
run_test  6  "6"   "5"    #  F[5]  = 5
run_test  7  "7"   "8"    #  F[6]  = 8
run_test  8  "8"   "13"   #  F[7]  = 13
run_test  9  "9"   "21"   #  F[8]  = 21
run_test 10  "10"  "34"   #  F[9]  = 34
run_test 11  "11"  "55"   #  F[10] = 55

# ── Error cases ───────────────────────────────────────────────────────────────
run_error_test 12 "no argument"
run_error_test 13 "too many args" "5" "6"
run_error_test 14 "non-numeric arg" "abc"
run_error_test 15 "negative N" "-1"
run_error_test 16 "zero N" "0"

echo ""
echo "Results: $PASS passed, $FAIL failed"
