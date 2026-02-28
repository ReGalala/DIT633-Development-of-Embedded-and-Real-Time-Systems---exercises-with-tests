#!/bin/bash

# Compile both programs
gcc dec2bin.c -o dec2bin || { echo "❌ dec2bin compilation failed"; exit 1; }
gcc bin2hec.c -o bin2hec || { echo "❌ bin2hec compilation failed"; exit 1; }

# Test descriptions
declare -a commands=(
  "./dec2bin 12 | ./bin2hec"
  "./dec2bin 255 | ./bin2hec"
  "./dec2bin 256 | ./bin2hec"
  "./dec2bin 4294967295 | ./bin2hec"
  "./dec2bin invalid"
  "./bin2hec < tests/input6.txt"
)

# Expected exit codes (0 = OK, 2 = error)
declare -a expected_codes=(0 0 0 0 2 2)

# Run all 6 tests
for i in {1..6}; do
  echo "Running Test $i..."

  eval ${commands[$((i-1))]} > tests/output$i.txt 2>&1
  result=$?

  if diff -q tests/output$i.txt tests/expected$i.txt > /dev/null && [[ "$result" -eq "${expected_codes[$((i-1))]}" ]]; then
    echo "✅ Test $i passed"
  else
    echo "❌ Test $i failed"
    echo "Expected:"
    cat tests/expected$i.txt
    echo
    echo "Got:"
    cat tests/output$i.txt
    echo
    echo "Expected exit code: ${expected_codes[$((i-1))]}, Got: $result"
  fi
done
