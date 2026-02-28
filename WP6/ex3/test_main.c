/*
 * test_main.c – EX3: Stargate (simulation tests)
 *
 * Compile:  gcc test_main.c logic.c -o test_ex3 -I../../WP3
 * Run:      ./test_ex3
 *
 * Tests verify:
 *   (a) is_valid_address() accepts known valid addresses and rejects invalid
 *   (b) leds_locked_for_digit() returns 2× the digit count (up to 14)
 *   (c) keypad_to_digit() maps all keypad keys to correct digit values
 *   (d) address_complete() returns 1 only when exactly 7 digits entered
 */

#include "../../WP3/harness.h"
#include "logic.h"

int main(void) {
  printf("=== EX3: Stargate Tests ===\n\n");

  /* ── (a) is_valid_address() ──────────────────────────────── */
  printf("--- (a) Address validation ---\n");

  /* Valid addresses (from logic.h comments) */
  int addr1[] = {1, 2, 3, 4, 5, 6, 7};
  int addr2[] = {7, 6, 5, 4, 3, 2, 1};
  int addr3[] = {1, 3, 5, 7, 2, 4, 6};
  ASSERT_EQ("{1,2,3,4,5,6,7} → valid", is_valid_address(addr1, 7), 1);
  ASSERT_EQ("{7,6,5,4,3,2,1} → valid", is_valid_address(addr2, 7), 1);
  ASSERT_EQ("{1,3,5,7,2,4,6} → valid", is_valid_address(addr3, 7), 1);

  /* Invalid addresses */
  int inv1[] = {1, 2, 3, 4, 5, 6, 8}; /* last digit wrong */
  int inv2[] = {0, 0, 0, 0, 0, 0, 0}; /* all zeros */
  int inv3[] = {7, 6, 5, 4, 3, 2, 2}; /* close but wrong */
  ASSERT_EQ("{1,2,3,4,5,6,8} → invalid", is_valid_address(inv1, 7), 0);
  ASSERT_EQ("{0,0,0,0,0,0,0} → invalid", is_valid_address(inv2, 7), 0);
  ASSERT_EQ("{7,6,5,4,3,2,2} → invalid", is_valid_address(inv3, 7), 0);

  /* Wrong length → invalid */
  ASSERT_EQ("6-digit address → invalid", is_valid_address(addr1, 6), 0);

  printf("\n--- (b) leds_locked_for_digit() ---\n");

  ASSERT_EQ("0 digits locked → 0 LEDs", leds_locked_for_digit(0), 0);
  ASSERT_EQ("1 digit  locked → 2 LEDs", leds_locked_for_digit(1), 2);
  ASSERT_EQ("2 digits locked → 4 LEDs", leds_locked_for_digit(2), 4);
  ASSERT_EQ("3 digits locked → 6 LEDs", leds_locked_for_digit(3), 6);
  ASSERT_EQ("6 digits locked → 12 LEDs", leds_locked_for_digit(6), 12);
  ASSERT_EQ("7 digits locked → 14 LEDs", leds_locked_for_digit(7), 14);
  /* Never exceeds ring size */
  ASSERT_EQ("result <= RING_SIZE", leds_locked_for_digit(7) <= RING_SIZE, 1);

  printf("\n--- (c) keypad_to_digit() ---\n");

  ASSERT_EQ("'1' → 1", keypad_to_digit('1'), 1);
  ASSERT_EQ("'5' → 5", keypad_to_digit('5'), 5);
  ASSERT_EQ("'9' → 9", keypad_to_digit('9'), 9);
  ASSERT_EQ("'0' → 15", keypad_to_digit('0'), 15);
  ASSERT_EQ("'A' → 10", keypad_to_digit('A'), 10);
  ASSERT_EQ("'B' → 11", keypad_to_digit('B'), 11);
  ASSERT_EQ("'C' → 12", keypad_to_digit('C'), 12);
  ASSERT_EQ("'D' → 13", keypad_to_digit('D'), 13);
  ASSERT_EQ("'*' → 14", keypad_to_digit('*'), 14);
  ASSERT_EQ("'#' → 16", keypad_to_digit('#'), 16);
  ASSERT_EQ("'?' → -1 (invalid)", keypad_to_digit('?'), -1);

  printf("\n--- (d) address_complete() ---\n");

  ASSERT_EQ("0 digits → not complete", address_complete(0), 0);
  ASSERT_EQ("6 digits → not complete", address_complete(6), 0);
  ASSERT_EQ("7 digits → complete", address_complete(7), 1);
  ASSERT_EQ("8 digits → complete", address_complete(8), 1); /* overflow safe */

  printf("\n");
  TEST_SUMMARY();
  return _fail > 0 ? 1 : 0;
}
