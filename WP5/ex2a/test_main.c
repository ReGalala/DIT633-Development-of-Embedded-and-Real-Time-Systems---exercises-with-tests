/*
 * test_main.c – EX2a: Temperature Meter 5 LEDs (WP5 simulation tests)
 *
 * Compile:  gcc test_main.c logic.c -o test_ex2a -I../../WP3
 * Run:      ./test_ex2a
 */

#include "../../WP3/harness.h"
#include "logic.h"

int main(void) {
  printf("=== EX2a: Temperature → LED Count Tests ===\n\n");

  printf("--- temp_to_led_count() ---\n");
  ASSERT_EQ("temp=-10°C → 0 LEDs", temp_to_led_count(-10.0f), 0);
  ASSERT_EQ("temp=  0°C → 1 LED", temp_to_led_count(0.0f), 1);
  ASSERT_EQ("temp=  5°C → 1 LED", temp_to_led_count(5.0f), 1);
  ASSERT_EQ("temp=  9°C → 1 LED", temp_to_led_count(9.0f), 1);
  ASSERT_EQ("temp= 10°C → 2 LEDs", temp_to_led_count(10.0f), 2);
  ASSERT_EQ("temp= 15°C → 2 LEDs", temp_to_led_count(15.0f), 2);
  ASSERT_EQ("temp= 20°C → 3 LEDs", temp_to_led_count(20.0f), 3);
  ASSERT_EQ("temp= 25°C → 3 LEDs", temp_to_led_count(25.0f), 3);
  ASSERT_EQ("temp= 30°C → 4 LEDs", temp_to_led_count(30.0f), 4);
  ASSERT_EQ("temp= 39°C → 4 LEDs", temp_to_led_count(39.0f), 4);
  ASSERT_EQ("temp= 40°C → 5 LEDs", temp_to_led_count(40.0f), 5);
  ASSERT_EQ("temp= 99°C → 5 LEDs", temp_to_led_count(99.0f), 5);

  printf("\n--- apply_leds() drives correct pins ---\n");

  sim_reset();
  apply_leds(0);
  ASSERT_EQ("0 LEDs: LED1 LOW", sim_get_pin(LED1_PIN), 0);
  ASSERT_EQ("0 LEDs: LED5 LOW", sim_get_pin(LED5_PIN), 0);

  sim_reset();
  apply_leds(3);
  ASSERT_EQ("3 LEDs: LED1 HIGH", sim_get_pin(LED1_PIN), 1);
  ASSERT_EQ("3 LEDs: LED2 HIGH", sim_get_pin(LED2_PIN), 1);
  ASSERT_EQ("3 LEDs: LED3 HIGH", sim_get_pin(LED3_PIN), 1);
  ASSERT_EQ("3 LEDs: LED4 LOW", sim_get_pin(LED4_PIN), 0);
  ASSERT_EQ("3 LEDs: LED5 LOW", sim_get_pin(LED5_PIN), 0);

  sim_reset();
  apply_leds(5);
  ASSERT_EQ("5 LEDs: LED5 HIGH", sim_get_pin(LED5_PIN), 1);

  printf("\n--- Full pipeline (25°C → 3 LEDs) ---\n");
  sim_reset();
  apply_leds(temp_to_led_count(25.0f));
  ASSERT_EQ("25°C: LED3 HIGH", sim_get_pin(LED3_PIN), 1);
  ASSERT_EQ("25°C: LED4 LOW", sim_get_pin(LED4_PIN), 0);

  printf("\n");
  TEST_SUMMARY();
  return _fail > 0 ? 1 : 0;
}
