/*
 * test_main.c – EX1: LED Blink + Button  (simulation tests)
 *
 * Compile and run with:
 *   gcc test_main.c logic.c -o test_ex1 -lm
 *
 * The student implements update_leds() in logic.c.
 * No Arduino board or library is needed.
 *
 * Tests:
 *   (a) LED1 toggles exactly every 1000 ms
 *   (b) LED2 follows button state immediately
 *   (c) Both behaviours work together simultaneously
 */

#include "../harness.h" /* Arduino mock + ASSERT_EQ */
#include "logic.h"

int main(void) {
  int led1, led2;
  unsigned long last_toggle;

  printf("=== EX1: LED Blink + Button Tests ===\n\n");

  /* ────────────────────────────────────────────────────────────
   * (a) LED1 toggles every 1000 ms
   * ──────────────────────────────────────────────────────────── */
  printf("--- (a) LED1 blink every 1000 ms ---\n");

  led1 = 0;
  led2 = 0;
  last_toggle = 0;

  /* t=0: LED1 starts OFF, no toggle yet */
  update_leds(0, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=0    : LED1 is OFF", led1, 0);

  /* t=999: still under 1000 ms, should NOT toggle */
  update_leds(999, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=999  : LED1 still OFF (no toggle yet)", led1, 0);

  /* t=1000: exactly 1000 ms, LED1 should toggle ON */
  update_leds(1000, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=1000 : LED1 toggled ON", led1, 1);

  /* t=1999: 999 ms since last toggle, should stay ON */
  update_leds(1999, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=1999 : LED1 stays ON (not yet 2000 ms)", led1, 1);

  /* t=2000: another 1000 ms elapsed, LED1 toggles OFF */
  update_leds(2000, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=2000 : LED1 toggled OFF", led1, 0);

  /* t=3000: LED1 toggles ON again */
  update_leds(3000, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=3000 : LED1 toggled ON again", led1, 1);

  printf("\n");

  /* ────────────────────────────────────────────────────────────
   * (b) LED2 follows button state immediately
   * ──────────────────────────────────────────────────────────── */
  printf("--- (b) LED2 follows button ---\n");

  led1 = 0;
  led2 = 0;
  last_toggle = 0;

  /* button not pressed → LED2 OFF */
  update_leds(0, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("button=0: LED2 is OFF", led2, 0);

  /* button pressed → LED2 ON, same tick */
  update_leds(0, 1, &led1, &led2, &last_toggle);
  ASSERT_EQ("button=1: LED2 is ON", led2, 1);

  /* button released → LED2 OFF immediately */
  update_leds(0, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("button=0: LED2 is OFF again", led2, 0);

  /* button held for multiple ticks → LED2 stays ON */
  update_leds(50, 1, &led1, &led2, &last_toggle);
  update_leds(100, 1, &led1, &led2, &last_toggle);
  update_leds(200, 1, &led1, &led2, &last_toggle);
  ASSERT_EQ("button held: LED2 stays ON", led2, 1);

  printf("\n");

  /* ────────────────────────────────────────────────────────────
   * (c) Both behaviours work together
   * ──────────────────────────────────────────────────────────── */
  printf("--- (c) Both working simultaneously ---\n");

  led1 = 0;
  led2 = 0;
  last_toggle = 0;

  /* t=500, button=1: no LED1 toggle yet, LED2 ON */
  update_leds(500, 1, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=500  button=1: LED1 still OFF", led1, 0);
  ASSERT_EQ("t=500  button=1: LED2 ON", led2, 1);

  /* t=1000, button=1: LED1 toggles ON, LED2 still ON */
  update_leds(1000, 1, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=1000 button=1: LED1 ON", led1, 1);
  ASSERT_EQ("t=1000 button=1: LED2 ON", led2, 1);

  /* t=1500, button=0: LED1 stays ON (no toggle), LED2 goes OFF */
  update_leds(1500, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=1500 button=0: LED1 still ON", led1, 1);
  ASSERT_EQ("t=1500 button=0: LED2 OFF", led2, 0);

  /* t=2000, button=0: LED1 toggles OFF, LED2 stays OFF */
  update_leds(2000, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=2000 button=0: LED1 OFF", led1, 0);
  ASSERT_EQ("t=2000 button=0: LED2 OFF", led2, 0);

  printf("\n");
  TEST_SUMMARY();
  return _fail > 0 ? 1 : 0;
}
