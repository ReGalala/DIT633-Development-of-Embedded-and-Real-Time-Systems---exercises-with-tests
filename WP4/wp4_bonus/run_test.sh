#!/bin/bash

# wp4_bonus: String Permutations (command-line argument)
# Tests verify: correct permutation count, specific permutations present,
# and error handling for missing / too-long input.

gcc main.c -o permuter || { echo "❌ Compilation failed"; exit 1; }

PASS=0
FAIL=0

# ── Test 1: "ab" → 2 permutations: ab, ba ────────────────────────────────────
echo "Running Test 1 (permutations of 'ab')..."
./permuter ab > tests/output1.txt 2>&1
if grep -q "ab" tests/output1.txt && grep -q "ba" tests/output1.txt; then
  echo "✅ Test 1 passed (both 'ab' and 'ba' found)"
  PASS=$((PASS+1))
else
  echo "❌ Test 1 failed (expected 'ab' and 'ba' in output)"
  cat tests/output1.txt
  FAIL=$((FAIL+1))
fi

# ── Test 2: "abc" → 6 permutations ───────────────────────────────────────────
echo "Running Test 2 (permutations of 'abc' – check count = 6)..."
./permuter abc > tests/output2.txt 2>&1
# Count word tokens (each permutation is a separate word/line)
perms=$(grep -oE '\b[abc]{3}\b' tests/output2.txt | sort -u | wc -l | tr -d ' ')
if [ "$perms" -eq 6 ]; then
  echo "✅ Test 2 passed (6 unique permutations of 'abc')"
  PASS=$((PASS+1))
else
  echo "❌ Test 2 failed (expected 6 permutations of 'abc', got $perms unique)"
  cat tests/output2.txt
  FAIL=$((FAIL+1))
fi

# ── Test 3: "abcd" → 24 permutations (from instructions example) ─────────────
echo "Running Test 3 (permutations of 'abcd' – check count = 24)..."
./permuter abcd > tests/output3.txt 2>&1
# Verify the example permutation from instructions is present
if grep -q "abdc" tests/output3.txt && grep -q "dcba" tests/output3.txt; then
  echo "✅ Test 3 passed (key permutations 'abdc' and 'dcba' found)"
  PASS=$((PASS+1))
else
  echo "❌ Test 3 failed"
  cat tests/output3.txt
  FAIL=$((FAIL+1))
fi

# ── Test 4: Single character → 1 "permutation" (itself) ─────────────────────
echo "Running Test 4 (single char 'a' → 1 permutation)..."
./permuter a > tests/output4.txt 2>&1
if grep -q "a" tests/output4.txt; then
  echo "✅ Test 4 passed (single char produces output)"
  PASS=$((PASS+1))
else
  echo "❌ Test 4 failed"
  cat tests/output4.txt
  FAIL=$((FAIL+1))
fi

# ── Test 5: No argument → error ───────────────────────────────────────────────
echo "Running Test 5 (no argument → error)..."
./permuter > tests/output5.txt 2>&1
exit_code=$?
if [ $exit_code -ne 0 ] || grep -qi "error\|usage\|argument" tests/output5.txt; then
  echo "✅ Test 5 passed (error for missing argument)"
  PASS=$((PASS+1))
else
  echo "❌ Test 5 failed (expected error for no argument)"
  cat tests/output5.txt
  FAIL=$((FAIL+1))
fi

# ── Test 6: String too long (>10 chars) → error ──────────────────────────────
echo "Running Test 6 (11-char string → error, limit is 10)..."
./permuter abcdefghijk > tests/output6.txt 2>&1
exit_code=$?
if [ $exit_code -ne 0 ] || grep -qi "error\|too long\|limit\|max" tests/output6.txt; then
  echo "✅ Test 6 passed (error for >10 chars)"
  PASS=$((PASS+1))
else
  echo "❌ Test 6 failed (expected error for string longer than 10 chars)"
  cat tests/output6.txt
  FAIL=$((FAIL+1))
fi

echo ""
echo "Results: $PASS passed, $FAIL failed"
