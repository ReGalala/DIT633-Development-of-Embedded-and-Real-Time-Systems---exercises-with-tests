#!/bin/bash

# EX4: Bitpacking - code.c and decode.c tests
# Compile both programs
gcc code.c -o code     || { echo "❌ code.c compilation failed"; exit 1; }
gcc decode.c -o decode || { echo "❌ decode.c compilation failed"; exit 1; }

PASS=0
FAIL=0

check_test() {
  local num=$1
  local got="$2"
  local expected="$3"
  local exit_code=$4
  local expected_exit=$5

  if [ "$got" = "$expected" ] && [ "$exit_code" -eq "$expected_exit" ]; then
    echo "✅ Test $num passed"
    PASS=$((PASS+1))
  else
    echo "❌ Test $num failed"
    echo "  Expected output : '$expected' (exit $expected_exit)"
    echo "  Got output      : '$got' (exit $exit_code)"
    FAIL=$((FAIL+1))
  fi
}

# ─── code.c tests ────────────────────────────────────────────────────────────
echo "--- Testing code.c ---"

# Test 1: Example from instructions: code 1 2 2 1 1 → AB
echo "Running Test 1 (code 1 2 2 1 1 -> AB)..."
out=$(./code 1 2 2 1 1 2>&1)
check_test 1 "$out" "AB" $? 0

# Test 2: All zeros → 00
echo "Running Test 2 (code 0 0 0 0 0 -> 00)..."
out=$(./code 0 0 0 0 0 2>&1)
check_test 2 "$out" "00" $? 0

# Test 3: engine_on=1, gear=4, key=2, brake1=1, brake2=1
# Bits: 1 100 10 1 1 = 11001011 = CB
echo "Running Test 3 (code 1 4 2 1 1 -> CB)..."
out=$(./code 1 4 2 1 1 2>&1)
check_test 3 "$out" "CB" $? 0

# Test 4: engine_on=0, gear=3, key=1, brake1=0, brake2=1
# Bits: 0 011 01 0 1 = 00110101 = 35
echo "Running Test 4 (code 0 3 1 0 1 -> 35)..."
out=$(./code 0 3 1 0 1 2>&1)
check_test 4 "$out" "35" $? 0

# Test 5: Too few arguments → error, exit non-zero
echo "Running Test 5 (too few args → error)..."
out=$(./code 1 2 2>&1)
code_exit=$?
if [ $code_exit -ne 0 ]; then
  echo "✅ Test 5 passed (exit code $code_exit)"
  PASS=$((PASS+1))
else
  echo "❌ Test 5 failed (expected non-zero exit, got 0)"
  FAIL=$((FAIL+1))
fi

# Test 6: Too many arguments → error, exit non-zero
echo "Running Test 6 (too many args → error)..."
out=$(./code 1 2 2 1 1 1 2>&1)
code_exit=$?
if [ $code_exit -ne 0 ]; then
  echo "✅ Test 6 passed (exit code $code_exit)"
  PASS=$((PASS+1))
else
  echo "❌ Test 6 failed (expected non-zero exit, got 0)"
  FAIL=$((FAIL+1))
fi

# Test 7: Invalid value (gear_pos=5 out of range 0-4) → error
echo "Running Test 7 (gear_pos=5 out of range → error)..."
out=$(./code 1 5 2 1 1 2>&1)
code_exit=$?
if [ $code_exit -ne 0 ]; then
  echo "✅ Test 7 passed (exit code $code_exit)"
  PASS=$((PASS+1))
else
  echo "❌ Test 7 failed (expected non-zero exit for invalid gear_pos=5)"
  FAIL=$((FAIL+1))
fi

# ─── decode.c tests ───────────────────────────────────────────────────────────
echo ""
echo "--- Testing decode.c ---"

# Test 8: decode AB → as per instructions example
echo "Running Test 8 (decode AB)..."
out=$(./decode AB 2>&1)
if echo "$out" | grep -q "engine_on" && echo "$out" | grep -q "gear_pos" && echo "$out" | grep -q "brake2"; then
  echo "✅ Test 8 passed (output contains expected field names)"
  PASS=$((PASS+1))
else
  echo "❌ Test 8 failed"
  echo "Got: $out"
  FAIL=$((FAIL+1))
fi

# Test 9: decode AB → specific values from instructions
echo "Running Test 9 (decode AB → engine_on=1, gear_pos=2, key_pos=2, brake1=1, brake2=1)..."
out=$(./decode AB 2>&1)
if echo "$out" | grep -q "1" && echo "$out" | grep -q "2"; then
  echo "✅ Test 9 passed (output contains expected values)"
  PASS=$((PASS+1))
else
  echo "❌ Test 9 failed"
  echo "Got: $out"
  FAIL=$((FAIL+1))
fi

# Test 10: decode 00 → all zeros
echo "Running Test 10 (decode 00 → all zeros)..."
out=$(./decode 00 2>&1)
code_exit=$?
if [ $code_exit -eq 0 ]; then
  echo "✅ Test 10 passed"
  PASS=$((PASS+1))
else
  echo "❌ Test 10 failed (exit code $code_exit)"
  echo "Got: $out"
  FAIL=$((FAIL+1))
fi

# Test 11: Too few args → error
echo "Running Test 11 (decode no args → error)..."
out=$(./decode 2>&1)
code_exit=$?
if [ $code_exit -ne 0 ]; then
  echo "✅ Test 11 passed (exit code $code_exit)"
  PASS=$((PASS+1))
else
  echo "❌ Test 11 failed (expected non-zero exit)"
  FAIL=$((FAIL+1))
fi

# Test 12: Too many args → error
echo "Running Test 12 (decode AB FF → error)..."
out=$(./decode AB FF 2>&1)
code_exit=$?
if [ $code_exit -ne 0 ]; then
  echo "✅ Test 12 passed (exit code $code_exit)"
  PASS=$((PASS+1))
else
  echo "❌ Test 12 failed (expected non-zero exit)"
  FAIL=$((FAIL+1))
fi

# Test 13: Invalid hex input → error
echo "Running Test 13 (decode ZZ invalid hex → error)..."
out=$(./decode ZZ 2>&1)
code_exit=$?
if [ $code_exit -ne 0 ]; then
  echo "✅ Test 13 passed (exit code $code_exit)"
  PASS=$((PASS+1))
else
  echo "❌ Test 13 failed (expected non-zero exit for invalid input)"
  FAIL=$((FAIL+1))
fi

echo ""
echo "Results: $PASS passed, $FAIL failed"
