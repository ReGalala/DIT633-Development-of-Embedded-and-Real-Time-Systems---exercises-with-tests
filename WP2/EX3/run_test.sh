#!/bin/bash

# EX3: Binary Files - Person Database tests
# Tests are run sequentially; each test uses its own input.
# Since exact prompts vary by implementation, grep-based checks verify key output.

gcc main.c -o main || { echo "❌ Compilation failed"; exit 1; }

PASS=0
FAIL=0

run_test() {
  local num=$1
  local desc=$2
  local check_pattern=$3

  echo "Running Test $num ($desc)..."
  # Remove any leftover db file before each test
  rm -f persons.bin database.bin *.bin 2>/dev/null

  ./main < tests/input$num.txt > tests/output$num.txt 2>&1

  if grep -qi "$check_pattern" tests/output$num.txt; then
    echo "✅ Test $num passed"
    PASS=$((PASS+1))
  else
    echo "❌ Test $num failed (expected to find: '$check_pattern')"
    cat tests/output$num.txt
    FAIL=$((FAIL+1))
  fi
}

# Test 1: Create new file and exit - should not crash
echo "Running Test 1 (create new file and exit)..."
rm -f *.bin 2>/dev/null
./main < tests/input1.txt > tests/output1.txt 2>&1
if [ $? -ne 139 ]; then
  echo "✅ Test 1 passed (program did not crash)"
  PASS=$((PASS+1))
else
  echo "❌ Test 1 failed (program crashed)"
  FAIL=$((FAIL+1))
fi

# Test 2: Create file then add a person - should succeed
run_test 2 "add person" "anna\|svensson\|19901212"

# Test 3: Create, add 2 persons, print all - both names should appear
echo "Running Test 3 (print all persons)..."
rm -f *.bin 2>/dev/null
./main < tests/input3.txt > tests/output3.txt 2>&1
if grep -qi "anna" tests/output3.txt && grep -qi "erik" tests/output3.txt; then
  echo "✅ Test 3 passed"
  PASS=$((PASS+1))
else
  echo "❌ Test 3 failed (expected both Anna and Erik in output)"
  cat tests/output3.txt
  FAIL=$((FAIL+1))
fi

# Test 4: Search by first name - "Anna" should appear in output
run_test 4 "search by first name" "anna"

# Test 5: Search by family name - "Svensson" should appear in output
run_test 5 "search by family name" "svensson"

echo ""
echo "Results: $PASS passed, $FAIL failed"
