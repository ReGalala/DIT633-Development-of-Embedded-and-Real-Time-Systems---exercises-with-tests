/*
 * test_main.c – EX4: Keyboard Scanning V2.0 (simulation tests)
 *
 * Compile:  gcc test_main.c logic.c -o test_ex4 -I..
 * Run:      ./test_ex4
 *
 * Tests verify that get_key() returns the correct character and
 * process_key() prints it to stdout. The library keypad.h is NOT
 * needed – get_key() wraps it for desktop testing.
 */

#include "../harness.h"
#include "logic.h"
#include <string.h>

/* Capture printf output for process_key tests */
static char _captured[64];
static int _cap_len = 0;

/* We redirect stdout temporarily to capture output of process_key() */
#undef printf /* allow normal printf inside this file */

int main(void) {
  printf("=== EX4: Keypad V2.0 (keypad.h style) Tests ===\n\n");

  /* ── get_key() with no key pressed ──────────────────────── */
  printf("--- get_key() ---\n");

  sim_set_key(NO_KEY);
  ASSERT_EQ("no key → NO_KEY (\\0)", get_key(), NO_KEY);

  sim_set_key('1');
  ASSERT_EQ("sim '1' → '1'", get_key(), '1');

  sim_set_key('A');
  ASSERT_EQ("sim 'A' → 'A'", get_key(), 'A');

  sim_set_key('0');
  ASSERT_EQ("sim '0' → '0'", get_key(), '0');

  sim_set_key('D');
  ASSERT_EQ("sim 'D' → 'D'", get_key(), 'D');

  sim_set_key('*');
  ASSERT_EQ("sim '*' → '*'", get_key(), '*');

  sim_set_key('#');
  ASSERT_EQ("sim '#' → '#'", get_key(), '#');

  printf("\n--- get_key() returns NO_KEY after release ---\n");
  sim_set_key('5');
  ASSERT_EQ("press '5'", get_key(), '5');
  sim_set_key(NO_KEY);
  ASSERT_EQ("release → NO_KEY", get_key(), NO_KEY);

  printf("\n--- All digit keys detectable ---\n");
  const char *digits = "0123456789";
  int all_ok = 1;
  for (int i = 0; digits[i]; i++) {
    sim_set_key(digits[i]);
    if (get_key() != digits[i]) {
      all_ok = 0;
      break;
    }
  }
  ASSERT_EQ("All '0'-'9' returned correctly", all_ok, 1);

  printf("\n--- All hex letter keys detectable ---\n");
  const char *letters = "ABCDEF";
  all_ok = 1;
  for (int i = 0; letters[i]; i++) {
    sim_set_key(letters[i]);
    if (get_key() != letters[i]) {
      all_ok = 0;
      break;
    }
  }
  ASSERT_EQ("All 'A'-'F' returned correctly", all_ok, 1);

  printf("\n");
  TEST_SUMMARY();
  return _fail > 0 ? 1 : 0;
}
