#!/bin/bash

# Compile the program
gcc main.c -o guess || { echo "❌ Compilation failed"; exit 1; }

# Fixed target numbers for testing
declare -a targets=(42 75 50 25 15)

# Run tests
for i in {1..5}; do
  echo "Running Test $i..."

  ./guess ${targets[$((i-1))]} < tests/input$i.txt > tests/output$i.txt

  if diff -q tests/output$i.txt tests/expected$i.txt > /dev/null; then
    echo "✅ Test $i passed"
  else
    echo "❌ Test $i failed"
    echo "Expected:"
    cat tests/expected$i.txt
    echo
    echo "Got:"
    cat tests/output$i.txt
    echo
  fi
done