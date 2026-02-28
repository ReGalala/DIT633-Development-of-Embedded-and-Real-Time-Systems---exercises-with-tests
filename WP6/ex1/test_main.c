/*
 * test_main.c – EX1: Parking Assistance System (simulation tests)
 *
 * Compile:  gcc test_main.c logic.c -o test_ex1 -I../../WP3 -lm
 * Run:      ./test_ex1
 *
 * Tests verify:
 *   (a) echo_to_distance() formula accuracy
 *   (b) distance_to_led_count() thresholds
 *   (c) tone_active() and is_danger_zone() boundaries
 *   (d) apply_leds() drives correct pins
 */

#include "../../WP3/harness.h"
#include "logic.h"

int main(void) {
  printf("=== EX1: Parking Assistance System Tests ===\n\n");

  /* ── (a) echo_to_distance() ──────────────────────────────── */
  printf("--- (a) echo_to_distance() formula ---\n");

  /* 0 µs → 0 cm */
  ASSERT_NEAR("echo=0µs     → 0cm", echo_to_distance(0), 0.0f, 0.5f);
  /* 580µs → 10cm  (580/58=10) */
  ASSERT_NEAR("echo=580µs   → 10cm", echo_to_distance(580), 10.0f, 0.5f);
  /* 1740µs → 30cm */
  ASSERT_NEAR("echo=1740µs  → 30cm", echo_to_distance(1740), 30.0f, 0.5f);
  /* 11600µs → 200cm */
  ASSERT_NEAR("echo=11600µs → 200cm", echo_to_distance(11600), 200.0f, 1.0f);
  /* 14500µs → 250cm */
  ASSERT_NEAR("echo=14500µs → 250cm", echo_to_distance(14500), 250.0f, 1.0f);
  /* Monotonicity */
  ASSERT_EQ("echo monotonic: 100<200µs → dist(100)<dist(200)",
            echo_to_distance(100) < echo_to_distance(200), 1);

  printf("\n--- (b) distance_to_led_count() ---\n");

  ASSERT_EQ("dist=300cm  → 0 LEDs (out of range)", distance_to_led_count(300),
            0);
  ASSERT_EQ("dist=201cm  → 0 LEDs", distance_to_led_count(201), 0);
  ASSERT_EQ("dist=200cm  → 1 LED  (at max range)", distance_to_led_count(200),
            1);
  ASSERT_EQ("dist=150cm  → 1 LED", distance_to_led_count(150), 1);
  ASSERT_EQ("dist=101cm  → 1 LED", distance_to_led_count(101), 1);
  ASSERT_EQ("dist=100cm  → 2 LEDs", distance_to_led_count(100), 2);
  ASSERT_EQ("dist= 61cm  → 2 LEDs", distance_to_led_count(61), 2);
  ASSERT_EQ("dist= 60cm  → 3 LEDs", distance_to_led_count(60), 3);
  ASSERT_EQ("dist= 35cm  → 3 LEDs", distance_to_led_count(35), 3);
  ASSERT_EQ("dist= 30cm  → 4 LEDs (all lit)", distance_to_led_count(30), 4);
  ASSERT_EQ("dist= 10cm  → 4 LEDs", distance_to_led_count(10), 4);

  printf("\n--- (c) tone_active() and is_danger_zone() ---\n");

  ASSERT_EQ("dist=300cm → tone OFF", tone_active(300), 0);
  ASSERT_EQ("dist=250cm → tone ON", tone_active(250), 1);
  ASSERT_EQ("dist=100cm → tone ON", tone_active(100), 1);
  ASSERT_EQ("dist= 10cm → tone ON", tone_active(10), 1);

  ASSERT_EQ("dist= 30cm → not danger", is_danger_zone(30), 0);
  ASSERT_EQ("dist= 25cm → not danger", is_danger_zone(25), 0);
  ASSERT_EQ("dist= 24cm → DANGER", is_danger_zone(24), 1);
  ASSERT_EQ("dist=  0cm → DANGER", is_danger_zone(0), 1);

  printf("\n--- (d) apply_leds() drives correct pins ---\n");

  sim_reset();
  apply_leds(0);
  ASSERT_EQ("0 LEDs: pin 2 LOW", sim_get_pin(LED1_PIN), 0);
  ASSERT_EQ("0 LEDs: pin 5 LOW", sim_get_pin(LED4_PIN), 0);

  sim_reset();
  apply_leds(2);
  ASSERT_EQ("2 LEDs: LED1 HIGH", sim_get_pin(LED1_PIN), 1);
  ASSERT_EQ("2 LEDs: LED2 HIGH", sim_get_pin(LED2_PIN), 1);
  ASSERT_EQ("2 LEDs: LED3 LOW", sim_get_pin(LED3_PIN), 0);
  ASSERT_EQ("2 LEDs: LED4 LOW", sim_get_pin(LED4_PIN), 0);

  sim_reset();
  apply_leds(4);
  ASSERT_EQ("4 LEDs: LED4 HIGH", sim_get_pin(LED4_PIN), 1);

  printf("\n--- (e) Full pipeline (echo → distance → LEDs) ---\n");

  /* echo=1740µs → ~30cm → 4 LEDs */
  int count = distance_to_led_count(echo_to_distance(1740));
  ASSERT_EQ("echo=1740µs → 30cm → 4 LEDs", count, 4);

  /* echo=11600µs → ~200cm → 1 LED */
  count = distance_to_led_count(echo_to_distance(11600));
  ASSERT_EQ("echo=11600µs → 200cm → 1 LED", count, 1);

  /* echo=15000µs → >250cm → 0 LEDs, no tone */
  float d = echo_to_distance(15000);
  ASSERT_EQ("echo=15000µs → out of range → 0 LEDs", distance_to_led_count(d),
            0);
  ASSERT_EQ("echo=15000µs → out of range → tone OFF", tone_active(d), 0);

  printf("\n");
  TEST_SUMMARY();
  return _fail > 0 ? 1 : 0;
}
