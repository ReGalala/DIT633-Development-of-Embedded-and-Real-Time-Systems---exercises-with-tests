/*
 * test_main.c – EX1: LED Blink + Button (WP5 simulation tests)
 *
 * Compile:  gcc test_main.c logic.c -o test_ex1 -I../../WP3
 * Run:      ./test_ex1
 *
 * Tests: (a) LED1 toggles every 1000 ms, (b) LED2 follows button, (c) both
 * together
 */

#include "../../WP3/harness.h"
#include "logic.h"

int main(void) {
  int led1, led2;
  unsigned long last_toggle;

  printf("=== EX1: LED Blink + Button Tests ===\n\n");

  printf("--- (a) LED1 blink every 1000 ms ---\n");
  led1 = 0;
  led2 = 0;
  last_toggle = 0;

  update_leds(0, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=0   : LED1 OFF", led1, 0);
  update_leds(999, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=999 : LED1 still OFF", led1, 0);
  update_leds(1000, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=1000: LED1 toggled ON", led1, 1);
  update_leds(1999, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=1999: LED1 stays ON", led1, 1);
  update_leds(2000, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=2000: LED1 toggled OFF", led1, 0);
  update_leds(3000, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=3000: LED1 toggled ON again", led1, 1);

  printf("\n--- (b) LED2 follows button ---\n");
  led1 = 0;
  led2 = 0;
  last_toggle = 0;

  update_leds(0, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("button=0: LED2 OFF", led2, 0);
  update_leds(0, 1, &led1, &led2, &last_toggle);
  ASSERT_EQ("button=1: LED2 ON", led2, 1);
  update_leds(0, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("button=0: LED2 OFF again", led2, 0);
  update_leds(50, 1, &led1, &led2, &last_toggle);
  update_leds(100, 1, &led1, &led2, &last_toggle);
  ASSERT_EQ("button held: LED2 stays ON", led2, 1);

  printf("\n--- (c) Both simultaneously ---\n");
  led1 = 0;
  led2 = 0;
  last_toggle = 0;

  update_leds(500, 1, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=500  btn=1: LED1 OFF", led1, 0);
  ASSERT_EQ("t=500  btn=1: LED2 ON", led2, 1);
  update_leds(1000, 1, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=1000 btn=1: LED1 ON", led1, 1);
  ASSERT_EQ("t=1000 btn=1: LED2 ON", led2, 1);
  update_leds(1500, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=1500 btn=0: LED1 ON", led1, 1);
  ASSERT_EQ("t=1500 btn=0: LED2 OFF", led2, 0);
  update_leds(2000, 0, &led1, &led2, &last_toggle);
  ASSERT_EQ("t=2000 btn=0: LED1 OFF", led1, 0);
  ASSERT_EQ("t=2000 btn=0: LED2 OFF", led2, 0);

  printf("\n");
  TEST_SUMMARY();
  return _fail > 0 ? 1 : 0;
}
