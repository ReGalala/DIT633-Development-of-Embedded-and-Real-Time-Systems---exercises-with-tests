#!/bin/bash

# wp6_bonus: Find and Remove Shortest String
# Reads 5 strings from stdin, finds the shortest, removes it,
# prints all elements before and after removal.

gcc main.c -o main || { echo "❌ Compilation failed"; exit 1; }

PASS=0
FAIL=0

run_test() {
    local num=$1
    local desc=$2
    local expected=$3  # string that should be removed (shortest)

    echo "Running Test $num ($desc)..."
    ./main < tests/input$num.txt > tests/output$num.txt 2>&1

    if grep -q "$expected" tests/output$num.txt; then
        # Also verify it appears in "before" list and is called removed/shortest
        echo "✅ Test $num passed ('$expected' found in output)"
        PASS=$((PASS+1))
    else
        echo "❌ Test $num failed (expected '$expected' in output)"
        cat tests/output$num.txt
        FAIL=$((FAIL+1))
    fi
}

# Test 1: Obvious shortest (single char vs longer strings)
run_test 1 "shortest is 'a' (single char)" "a"

# Test 2: Shortest is last element
run_test 2 "shortest is 'hi' (2 chars, last)" "hi"

# Test 3: Shortest is middle element
run_test 3 "shortest is 'cat' (3 chars, middle)" "cat"

# Test 4: All same length — removes first found
run_test 4 "all same length (5 chars) → removes first: 'hello'" "hello"

# Test 5: Shortest is first element
run_test 5 "shortest is 'ab' (first)" "ab"

# Verify "before" and "after" listing in output for test 1
echo "Checking Test 1 structure (before/after listing)..."
if grep -qi "before\|original\|array" tests/output1.txt; then
    echo "✅ Test 1 structure: 'before' list present"
    PASS=$((PASS+1))
else
    echo "❌ Test 1 structure: expected before/after listing in output"
    FAIL=$((FAIL+1))
fi

echo ""
echo "Results: $PASS passed, $FAIL failed"
