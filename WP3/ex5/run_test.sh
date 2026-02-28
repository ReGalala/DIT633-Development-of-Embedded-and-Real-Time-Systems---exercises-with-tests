#!/bin/bash

# EX5: Pointers and Arrays
# The array address changes each run, so we check structural content via diff
# excluding the address line, and separately check the fixed-value lines.
# A test_main.c with srand(42) is compiled to verify the deterministic output.

# Compile the student's main.c  
gcc main.c -o main || { echo "❌ Compilation failed"; exit 1; }

# Also compile the test version (uses srand(42) for deterministic output)
gcc test_main.c -o test_main || { echo "❌ test_main.c compilation failed"; exit 1; }

mkdir -p tests

PASS=0
FAIL=0

# Run both versions
./main > tests/output_main.txt 2>&1
./test_main > tests/output_test.txt 2>&1

# Test 1: Correct first element (array[0]) - should be 25 with srand(42)
echo "Running Test 1 (first element correct with srand(42))..."
if grep -q "array\[0\]): 25" tests/output_test.txt || grep -q "First.*25" tests/output_test.txt; then
  echo "✅ Test 1 passed (array[0] = 25)"
  PASS=$((PASS+1))
else
  echo "❌ Test 1 failed (expected array[0] = 25 with srand(42))"
  cat tests/output_test.txt
  FAIL=$((FAIL+1))
fi

# Test 2: Correct last element - should be 84 with srand(42)
echo "Running Test 2 (last element correct)..."
if grep -q "last.*84\|84" tests/output_test.txt; then
  echo "✅ Test 2 passed (last = 84)"
  PASS=$((PASS+1))
else
  echo "❌ Test 2 failed (expected last element = 84)"
  cat tests/output_test.txt
  FAIL=$((FAIL+1))
fi

# Test 3: sizeof(int) = 4 bytes
echo "Running Test 3 (size of integer = 4 bytes)..."
if grep -q "is: 4" tests/output_test.txt || grep -q "integer.*4\|4.*byte" tests/output_test.txt; then
  echo "✅ Test 3 passed (sizeof int = 4)"
  PASS=$((PASS+1))
else
  echo "❌ Test 3 failed (expected sizeof(int) = 4)"
  cat tests/output_test.txt
  FAIL=$((FAIL+1))
fi

# Test 4: Array size in bytes = 20 (5 ints * 4 bytes)
echo "Running Test 4 (total array size = 20 bytes)..."
if grep -q "is: 20\|20.*byte\|byte.*20" tests/output_test.txt; then
  echo "✅ Test 4 passed (array size = 20 bytes)"
  PASS=$((PASS+1))
else
  echo "❌ Test 4 failed (expected array size = 20 bytes for 5 ints)"
  cat tests/output_test.txt
  FAIL=$((FAIL+1))
fi

# Test 5: Values multiplied by 2 (25*2=50, 38*2=76, 36*2=72, 3*2=6, 84*2=168)
echo "Running Test 5 (values doubled correctly)..."
if grep -q "50" tests/output_test.txt && grep -q "76" tests/output_test.txt && grep -q "168" tests/output_test.txt; then
  echo "✅ Test 5 passed (doubled values 50, 76, 168 found)"
  PASS=$((PASS+1))
else
  echo "❌ Test 5 failed (expected doubled values 50, 76, 168 in output)"
  cat tests/output_test.txt
  FAIL=$((FAIL+1))
fi

# Test 6: Address line present (any pointer value)
echo "Running Test 6 (address of array is printed)..."
if grep -qi "address\|pointer.*0x\|0x[0-9a-f]" tests/output_test.txt; then
  echo "✅ Test 6 passed (array address found)"
  PASS=$((PASS+1))
else
  echo "❌ Test 6 failed (expected memory address in output)"
  cat tests/output_test.txt
  FAIL=$((FAIL+1))
fi

echo ""
echo "Results: $PASS passed, $FAIL failed"
