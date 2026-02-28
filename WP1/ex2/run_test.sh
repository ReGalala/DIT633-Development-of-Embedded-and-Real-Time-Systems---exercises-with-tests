#!/bin/bash

# Compile the program
gcc -Wall main.c -o rotor || { echo "❌ Compilation failed"; exit 1; }

# Define test cases and their shift values
declare -a shifts=(13 13 13 6 6)

# Run tests 1 to 5
for i in {1..5}; do
  echo "Running Test $i..."

  ./rotor ${shifts[$((i-1))]} < tests/input$i.txt > tests/output$i.txt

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
