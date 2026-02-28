#!/bin/bash

# wp3_bonus: Matrix Addition using Pointers
# Tests 1-4 use diff against expected sum outputs.
# Tests 5-6 check error handling (oversized / invalid input).

gcc main.c -o main || { echo "❌ Compilation failed"; exit 1; }

PASS=0
FAIL=0

run_diff_test() {
  local num=$1
  local desc=$2

  echo "Running Test $num ($desc)..."
  ./main < tests/input$num.txt > tests/output$num.txt 2>&1

  # Try exact diff first
  if diff -q tests/output$num.txt tests/expected$num.txt > /dev/null 2>&1; then
    echo "✅ Test $num passed"
    PASS=$((PASS+1))
  else
    # Fallback: check that all expected numbers appear in output
    local expected_nums
    expected_nums=$(grep -oE '[0-9]+' tests/expected$num.txt | sort -u)
    local all_found=true
    for n in $expected_nums; do
      if ! grep -qw "$n" tests/output$num.txt; then
        all_found=false
        break
      fi
    done

    if $all_found; then
      echo "✅ Test $num passed (all expected values found)"
      PASS=$((PASS+1))
    else
      echo "❌ Test $num failed"
      echo "Expected:"
      cat tests/expected$num.txt
      echo "Got:"
      cat tests/output$num.txt
      FAIL=$((FAIL+1))
    fi
  fi
}

# Test 1: 2x2 — from instructions example: [1 2 / 4 5] + [9 8 / 6 5] = [10 10 / 10 10]
run_diff_test 1 "2x2: [1 2;4 5] + [9 8;6 5] = [10 10;10 10]"

# Test 2: 3x3 — [1..9] + [9..1] = all 10s
run_diff_test 2 "3x3: ascending + descending = all 10"

# Test 3: 1x1 — [7] + [3] = [10]
run_diff_test 3 "1x1 edge case: 7+3=10"

# Test 4: 4x4 — max allowed size, identity-style matrices
run_diff_test 4 "4x4: max size, identity-like matrices"

# Test 5: 5x5 — exceeds max (4x4) → must print error
echo "Running Test 5 (5x5 exceeds max size -> error)..."
./main < tests/input5.txt > tests/output5.txt 2>&1
exit_code=$?
if [ $exit_code -ne 0 ] || grep -qi "error\|invalid\|too large\|exceed\|max" tests/output5.txt; then
  echo "✅ Test 5 passed (error detected for 5x5 matrix)"
  PASS=$((PASS+1))
else
  echo "❌ Test 5 failed (expected error for matrix larger than 4x4)"
  cat tests/output5.txt
  FAIL=$((FAIL+1))
fi

# Test 6: Non-numeric element → must print error
echo "Running Test 6 (non-numeric element 'abc' -> error)..."
./main < tests/input6.txt > tests/output6.txt 2>&1
exit_code=$?
if [ $exit_code -ne 0 ] || grep -qi "error\|invalid\|not a number\|nan" tests/output6.txt; then
  echo "✅ Test 6 passed (error detected for invalid input)"
  PASS=$((PASS+1))
else
  echo "❌ Test 6 failed (expected error for non-numeric element 'abc')"
  cat tests/output6.txt
  FAIL=$((FAIL+1))
fi

echo ""
echo "Results: $PASS passed, $FAIL failed"
