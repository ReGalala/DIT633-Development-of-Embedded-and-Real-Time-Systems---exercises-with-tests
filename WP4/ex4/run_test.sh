#!/bin/bash

# EX4: Sorting Lists (search_number + selection sort)
# Standard C program — fully deterministic, tested with diff.

gcc main.c -o main || { echo "❌ Compilation failed"; exit 1; }

PASS=0
FAIL=0

# Test 1: search for number that exists → correct index
echo "Running Test 1 (search 34, found at index 2)..."
./main < tests/input1.txt > tests/output1.txt 2>&1
if diff -q tests/output1.txt tests/expected1.txt > /dev/null 2>&1; then
  echo "✅ Test 1 passed"
  PASS=$((PASS+1))
else
  echo "❌ Test 1 failed"
  echo "Expected:"; cat tests/expected1.txt
  echo "Got:";      cat tests/output1.txt
  FAIL=$((FAIL+1))
fi

# Test 2: search for number not in array → -1
echo "Running Test 2 (search 99, not found → -1)..."
./main < tests/input2.txt > tests/output2.txt 2>&1
if diff -q tests/output2.txt tests/expected2.txt > /dev/null 2>&1; then
  echo "✅ Test 2 passed"
  PASS=$((PASS+1))
else
  echo "❌ Test 2 failed"
  echo "Expected:"; cat tests/expected2.txt
  echo "Got:";      cat tests/output2.txt
  FAIL=$((FAIL+1))
fi

# Test 3: search for first element → index 0
echo "Running Test 3 (search 1, found at index 0)..."
./main < tests/input3.txt > tests/output3.txt 2>&1
if diff -q tests/output3.txt tests/expected3.txt > /dev/null 2>&1; then
  echo "✅ Test 3 passed"
  PASS=$((PASS+1))
else
  echo "❌ Test 3 failed"
  echo "Expected:"; cat tests/expected3.txt
  echo "Got:";      cat tests/output3.txt
  FAIL=$((FAIL+1))
fi

# Test 4: sort the array and print it
echo "Running Test 4 (sort array, print result)..."
./main < tests/input4.txt > tests/output4.txt 2>&1
if diff -q tests/output4.txt tests/expected4.txt > /dev/null 2>&1; then
  echo "✅ Test 4 passed"
  PASS=$((PASS+1))
else
  echo "Trying grep-based check for Test 4..."
  if grep -q "1 2 3 5 10 12 13 23 34 67" tests/output4.txt || \
     grep -q "1, 2, 3, 5, 10, 12, 13, 23, 34, 67" tests/output4.txt; then
    echo "✅ Test 4 passed (sorted sequence found)"
    PASS=$((PASS+1))
  else
    echo "❌ Test 4 failed (expected sorted: 1 2 3 5 10 12 13 23 34 67)"
    echo "Expected:"; cat tests/expected4.txt
    echo "Got:";      cat tests/output4.txt
    FAIL=$((FAIL+1))
  fi
fi

# Test 5: search for last element
echo "Running Test 5 (search 10, found before sort at index 9)..."
./main < tests/input5.txt > tests/output5.txt 2>&1
if diff -q tests/output5.txt tests/expected5.txt > /dev/null 2>&1; then
  echo "✅ Test 5 passed"
  PASS=$((PASS+1))
else
  echo "❌ Test 5 failed"
  echo "Expected:"; cat tests/expected5.txt
  echo "Got:";      cat tests/output5.txt
  FAIL=$((FAIL+1))
fi

echo ""
echo "Results: $PASS passed, $FAIL failed"
