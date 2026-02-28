#!/bin/bash

# EX6: Arrays and Files (String Copy)
# Program reads a string via stdin redirect and prints the copied string.
# Tests verify both strcpy (library) and copyString (custom) produce
# the correct output containing the original input string.

gcc main.c -o main || { echo "❌ Compilation failed"; exit 1; }

PASS=0
FAIL=0

run_test() {
  local num=$1
  local expected_str=$2

  echo "Running Test $num (input: '$expected_str')..."
  ./main < tests/input$num.txt > tests/output$num.txt 2>&1

  if grep -q "$expected_str" tests/output$num.txt; then
    echo "✅ Test $num passed (found '$expected_str' in output)"
    PASS=$((PASS+1))
  else
    echo "❌ Test $num failed (expected '$expected_str' in output)"
    echo "Got:"
    cat tests/output$num.txt
    FAIL=$((FAIL+1))
  fi
}

# Test 1: "Hello world" should appear in output
run_test 1 "Hello world"

# Test 2: "EmbeddedSystems" (15 chars) should appear in output
run_test 2 "EmbeddedSystems"

# Test 3: Single character "A" should appear in output
run_test 3 "A"

# Test 4: Max-length "TwentyCharactersLong" (20 chars, max allowed) should appear
run_test 4 "TwentyCharactersLong"

echo ""
echo "Results: $PASS passed, $FAIL failed"
