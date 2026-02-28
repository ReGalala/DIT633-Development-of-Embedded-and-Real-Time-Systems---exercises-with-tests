#!/bin/bash

# EX2: Linked List tests
# Test 1: Compile and run - check that 5 list entries are printed (random_list)
# Test 2: Check that add_first prepends correctly

# Compile the test-specific main (uses a fixed seed and tests add_first)
gcc test_main.c -o test_main || { echo "❌ Compilation failed"; exit 1; }

echo "Running Test 1 (random_list prints 5 entries)..."
./test_main > tests/output1.txt

# Check that output contains exactly 5 "Post nr" lines
count=$(grep -c "Post nr" tests/output1.txt)
if [ "$count" -eq 5 ]; then
  echo "✅ Test 1 passed"
else
  echo "❌ Test 1 failed: expected 5 list entries, got $count"
  cat tests/output1.txt
fi

echo "Running Test 2 (add_first sets first element)..."
./test_main > tests/output2.txt

# Check that "First after add_first: 42" appears in output
if grep -q "First after add_first: 42" tests/output2.txt; then
  echo "✅ Test 2 passed"
else
  echo "❌ Test 2 failed"
  echo "Expected line: 'First after add_first: 42'"
  echo "Got:"
  cat tests/output2.txt
fi

echo "Running Test 3 (add_first with value 0)..."
if grep -q "First after add_first: 0" tests/output2.txt; then
  echo "✅ Test 3 passed"
else
  echo "❌ Test 3 failed: could not find 'First after add_first: 0'"
  cat tests/output2.txt
fi

echo "Running Test 4 (add_first with value 100)..."
if grep -q "First after add_first: 100" tests/output2.txt; then
  echo "✅ Test 4 passed"
else
  echo "❌ Test 4 failed: could not find 'First after add_first: 100'"
  cat tests/output2.txt
fi
