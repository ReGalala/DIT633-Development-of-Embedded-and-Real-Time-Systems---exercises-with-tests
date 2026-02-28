/*
 * test_main.c – EX3b: Keyboard Scanning (simulation tests)
 *
 * Compile:  gcc test_main.c logic.c -o test_ex3b -I..
 * Run:      ./test_ex3b
 *
 * The test simulates key presses by driving the appropriate column LOW
 * when the matching row is driven LOW (reflecting the pull-up keypad circuit).
 *
 * Expected key mapping:
 *   (row=0,col=0)='1',  (0,1)='2',  (0,2)='3',  (0,3)='A'
 *   (row=1,col=0)='4',  (1,1)='5',  (1,2)='6',  (1,3)='B'
 *   (row=2,col=0)='7',  (2,1)='8',  (2,2)='9',  (2,3)='C'
 *   (row=3,col=0)='*',  (3,1)='0',  (3,2)='#',  (3,3)='D'
 */

#include "../harness.h"
#include "logic.h"

int main(void) {
  printf("=== EX3b: Keypad Scan Tests ===\n\n");

  /* ── No key pressed → NO_KEY ─────────────────────────────── */
  printf("--- No key pressed ---\n");
  sim_reset();
  ASSERT_EQ("No key pressed → NO_KEY", scan_keypad(), NO_KEY);

  printf("\n");

  /* ── Row 0: keys 1, 2, 3, A ──────────────────────────────── */
  printf("--- Row 0: 1 2 3 A ---\n");

  sim_reset();
  sim_press_key(0, 0);
  ASSERT_EQ("(0,0) → '1'", scan_keypad(), '1');

  sim_reset();
  sim_press_key(0, 1);
  ASSERT_EQ("(0,1) → '2'", scan_keypad(), '2');

  sim_reset();
  sim_press_key(0, 2);
  ASSERT_EQ("(0,2) → '3'", scan_keypad(), '3');

  sim_reset();
  sim_press_key(0, 3);
  ASSERT_EQ("(0,3) → 'A'", scan_keypad(), 'A');

  printf("\n");

  /* ── Row 1: keys 4, 5, 6, B ──────────────────────────────── */
  printf("--- Row 1: 4 5 6 B ---\n");

  sim_reset();
  sim_press_key(1, 0);
  ASSERT_EQ("(1,0) → '4'", scan_keypad(), '4');

  sim_reset();
  sim_press_key(1, 1);
  ASSERT_EQ("(1,1) → '5'", scan_keypad(), '5');

  sim_reset();
  sim_press_key(1, 2);
  ASSERT_EQ("(1,2) → '6'", scan_keypad(), '6');

  sim_reset();
  sim_press_key(1, 3);
  ASSERT_EQ("(1,3) → 'B'", scan_keypad(), 'B');

  printf("\n");

  /* ── Row 2: keys 7, 8, 9, C ──────────────────────────────── */
  printf("--- Row 2: 7 8 9 C ---\n");

  sim_reset();
  sim_press_key(2, 0);
  ASSERT_EQ("(2,0) → '7'", scan_keypad(), '7');

  sim_reset();
  sim_press_key(2, 1);
  ASSERT_EQ("(2,1) → '8'", scan_keypad(), '8');

  sim_reset();
  sim_press_key(2, 2);
  ASSERT_EQ("(2,2) → '9'", scan_keypad(), '9');

  sim_reset();
  sim_press_key(2, 3);
  ASSERT_EQ("(2,3) → 'C'", scan_keypad(), 'C');

  printf("\n");

  /* ── Row 3: keys *, 0, #, D ──────────────────────────────── */
  printf("--- Row 3: * 0 # D ---\n");

  sim_reset();
  sim_press_key(3, 0);
  ASSERT_EQ("(3,0) → '*'", scan_keypad(), '*');

  sim_reset();
  sim_press_key(3, 1);
  ASSERT_EQ("(3,1) → '0'", scan_keypad(), '0');

  sim_reset();
  sim_press_key(3, 2);
  ASSERT_EQ("(3,2) → '#'", scan_keypad(), '#');

  sim_reset();
  sim_press_key(3, 3);
  ASSERT_EQ("(3,3) → 'D'", scan_keypad(), 'D');

  printf("\n");

  /* ── Key releases and re-presses ────────────────────────── */
  printf("--- Release and re-press ---\n");

  sim_reset();
  sim_press_key(0, 0);
  ASSERT_EQ("press '1'", scan_keypad(), '1');
  sim_reset();
  ASSERT_EQ("release → NO_KEY", scan_keypad(), NO_KEY);
  sim_press_key(2, 2);
  ASSERT_EQ("press '9'", scan_keypad(), '9');

  printf("\n");
  TEST_SUMMARY();
  return _fail > 0 ? 1 : 0;
}
