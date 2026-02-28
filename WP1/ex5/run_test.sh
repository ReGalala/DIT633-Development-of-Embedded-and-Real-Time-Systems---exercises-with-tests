#!/bin/bash

# Compile the program
gcc histogram.c -o histogram || { echo "❌ Compilation failed"; exit 1; }

# Run tests 1 to 5
for i in {1..5}; do
  echo "Running Test $i..."

  ./histogram test < tests/input$i.txt > tests/output$i.txt 2>&1
  result=$?

  if diff -q tests/output$i.txt tests/expected$i.txt > /dev/null && [ $result -eq 0 ]; then
    echo "✅ Test $i passed"
  else
    echo "❌ Test $i failed"
    echo "Expected:"
    cat tests/expected$i.txt
    echo
    echo "Got:"
    cat tests/output$i.txt
    echo
    echo "Expected exit code: 0, Got: $result"
  fi
done
