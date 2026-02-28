#!/bin/bash

# Compile the program
gcc main.c -o main || { echo "❌ Compilation failed"; exit 1; }

# Loop through all test cases
for i in {1..5}; do
  echo "Running Test $i..."
  ./main < tests/input$i.txt > tests/output$i.txt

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
