/*
 * test_main.c – EX2b: Temperature and Light Meter (WP5 simulation tests)
 *
 * Compile:  gcc test_main.c logic.c -o test_ex2b -I../../WP3
 * Run:      ./test_ex2b
 *
 * Tests all four normal-dependency rows, deviations, boundary values,
 * and apply_leds() pin driving.
 */

#include "../../WP3/harness.h"
#include "logic.h"

int main(void) {
  printf("=== EX2b: Temperature & Light Classify Tests ===\n\n");

  printf("--- Normal dependency → GREEN ---\n");
  ASSERT_EQ("temp=-15, light=0   → GREEN", classify(-15.0f, 0), LED_GREEN);
  ASSERT_EQ("temp=-6,  light=10  → GREEN", classify(-6.0f, 10), LED_GREEN);
  ASSERT_EQ("temp=10,  light=40  → GREEN", classify(10.0f, 40), LED_GREEN);
  ASSERT_EQ("temp=25,  light=80  → GREEN", classify(25.0f, 80), LED_GREEN);
  ASSERT_EQ("temp=0,   light=30  → GREEN", classify(0.0f, 30), LED_GREEN);
  ASSERT_EQ("temp=21,  light=70  → GREEN", classify(21.0f, 70), LED_GREEN);

  printf("\n--- Temp too high for light → RED ---\n");
  ASSERT_EQ("temp=25,  light=10  → RED", classify(25.0f, 10), LED_RED);
  ASSERT_EQ("temp=10,  light=0   → RED", classify(10.0f, 0), LED_RED);
  ASSERT_EQ("temp=0,   light=0   → RED", classify(0.0f, 0), LED_RED);
  ASSERT_EQ("temp=21,  light=50  → RED", classify(21.0f, 50), LED_RED);

  printf("\n--- Temp too low for light → YELLOW ---\n");
  ASSERT_EQ("temp=-15, light=50  → YELLOW", classify(-15.0f, 50), LED_YELLOW);
  ASSERT_EQ("temp=-6,  light=80  → YELLOW", classify(-6.0f, 80), LED_YELLOW);
  ASSERT_EQ("temp=10,  light=90  → YELLOW", classify(10.0f, 90), LED_YELLOW);

  printf("\n--- apply_leds() drives correct pin ---\n");
  apply_leds(LED_GREEN);
  ASSERT_EQ("GREEN  pin HIGH", sim_get_pin(LED_GREEN_PIN), 1);
  ASSERT_EQ("RED    pin LOW", sim_get_pin(LED_RED_PIN), 0);
  ASSERT_EQ("YELLOW pin LOW", sim_get_pin(LED_YELLOW_PIN), 0);

  apply_leds(LED_RED);
  ASSERT_EQ("RED    pin HIGH", sim_get_pin(LED_RED_PIN), 1);
  ASSERT_EQ("GREEN  pin LOW", sim_get_pin(LED_GREEN_PIN), 0);

  apply_leds(LED_YELLOW);
  ASSERT_EQ("YELLOW pin HIGH", sim_get_pin(LED_YELLOW_PIN), 1);
  ASSERT_EQ("RED    pin LOW", sim_get_pin(LED_RED_PIN), 0);

  printf("\n");
  TEST_SUMMARY();
  return _fail > 0 ? 1 : 0;
}
