/*
 * test_main.c – EX2: Temperature and Light Meter (simulation tests)
 *
 * Compile:  gcc test_main.c logic.c -o test_ex2 -I..
 * Run:      ./test_ex2
 *
 * Tests verify classify() returns the correct LED signal for every
 * row in the normal-dependency table, plus boundary and deviation cases.
 */

#include "../harness.h"
#include "logic.h"

int main(void) {
  printf("=== EX2: Temperature & Light Classify Tests ===\n\n");

  /* ── Normal cases (GREEN) ────────────────────────────────── */
  printf("--- Normal dependency → GREEN ---\n");

  ASSERT_EQ("temp=-15, light=0   (very cold + dark)", classify(-15.0f, 0),
            LED_GREEN);
  ASSERT_EQ("temp=-6,  light=10  (-12..0 + 1-20%)", classify(-6.0f, 10),
            LED_GREEN);
  ASSERT_EQ("temp=10,  light=40  (0-20 + 21-60%)", classify(10.0f, 40),
            LED_GREEN);
  ASSERT_EQ("temp=25,  light=80  (>=21 + 61-100%)", classify(25.0f, 80),
            LED_GREEN);
  ASSERT_EQ("temp=0,   light=30  (boundary 0°C + 21-60%)", classify(0.0f, 30),
            LED_GREEN);
  ASSERT_EQ("temp=21,  light=70  (boundary 21°C)", classify(21.0f, 70),
            LED_GREEN);

  printf("\n");

  /* ── Temp too HIGH for light → RED ───────────────────────── */
  printf("--- Temp too high for light → RED ---\n");

  ASSERT_EQ("temp=25,  light=10  (hot but low light)", classify(25.0f, 10),
            LED_RED);
  ASSERT_EQ("temp=10,  light=0   (mild but zero light)", classify(10.0f, 0),
            LED_RED);
  ASSERT_EQ("temp=0,   light=0   (0°C but zero light)", classify(0.0f, 0),
            LED_RED);
  ASSERT_EQ("temp=21,  light=50  (hot but only 50% light)", classify(21.0f, 50),
            LED_RED);

  printf("\n");

  /* ── Temp too LOW for light → YELLOW ─────────────────────── */
  printf("--- Temp too low for light → YELLOW ---\n");

  ASSERT_EQ("temp=-15, light=50  (cold but bright)", classify(-15.0f, 50),
            LED_YELLOW);
  ASSERT_EQ("temp=-6,  light=80  (cool but very bright)", classify(-6.0f, 80),
            LED_YELLOW);
  ASSERT_EQ("temp=10,  light=90  (mild but too bright)", classify(10.0f, 90),
            LED_YELLOW);
  ASSERT_EQ("temp=-6,  light=21  (just above band)", classify(-6.0f, 21),
            LED_YELLOW);

  printf("\n");

  /* ── apply_leds sets correct pin ─────────────────────────── */
  printf("--- apply_leds drives correct pin ---\n");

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
