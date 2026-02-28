#include <stdio.h>
#include <stdlib.h>

#define MAX 5

// ============================================================
// This file is the test driver for EX5 - Pointers and Arrays.
// It mirrors the structure required by the instructions, using
// a fixed seed (srand(42)) for deterministic and testable output.
//
// The student's implementation should follow the same output
// format. This file is compiled by run_test.sh:
//   gcc test_main.c -o test_main
// ============================================================

int main(void) {
  int array[MAX];
  int *ptr = array;

  srand(42); // Fixed seed for reproducible, testable output

  // Fill array with random integers from 1 to 99
  for (int i = 0; i < MAX; i++) {
    array[i] = (rand() % 99) + 1;
  }

  // Required output lines (as per instructions)
  printf("The value of the address of the array (pointer) is: %p\n",
         (void *)array);
  printf("First integer in the array is (array[0]): %d\n", array[0]);
  printf("The last integer in the array is: %d\n", array[MAX - 1]);
  printf("The size of an integer (number of bytes) is: %zu\n", sizeof(int));
  printf("The size of the whole array in bytes is: %zu\n", sizeof(array));

  // Print each value and its double using a pointer
  printf("\nArray values and their doubles:\n");
  for (int i = 0; i < MAX; i++) {
    printf("Value: %d, Value * 2: %d\n", *(ptr + i), *(ptr + i) * 2);
  }

  return 0;
}

// Expected output with srand(42), MAX=5 (all values 1-99):
//   array[0] = 25, array[1] = 38, array[2] = 36, array[3] = 3, array[4] = 84
//   Doubles:  50, 76, 72, 6, 168
