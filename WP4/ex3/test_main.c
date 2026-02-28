/*
 * test_main.c – EX3: NeoPixel Ring + Overflow LED (simulation tests)
 *
 * Compile:  gcc test_main.c logic.c -o test_ex3 -I../../WP3
 * Run:      ./test_ex3
 *
 * RING_SIZE = 12 pixels (from logic.h).
 * Tests verify:
 *   (a) sensor_to_pixel_count() maps 0-100% correctly to 0-12 pixels
 *   (b) overflow_led_state() is ON only when pixel_count >= RING_SIZE
 *   (c) apply_display() sets sim_pixels and sim_overflow correctly
 */

#include "../../WP3/harness.h"
#include "logic.h"

int main(void) {
  printf("=== EX3: NeoPixel Ring + Overflow LED Tests ===\n\n");

  /* ── sensor_to_pixel_count() ─────────────────────────────── */
  printf("--- sensor_to_pixel_count() ---\n");

  ASSERT_EQ("  0% → 0 pixels", sensor_to_pixel_count(0), 0);
  ASSERT_EQ("  8% → 0 pixels (floor)", sensor_to_pixel_count(8), 0);
  ASSERT_EQ("  9% → 1 pixel", sensor_to_pixel_count(9), 1);
  ASSERT_EQ(" 50% → 6 pixels", sensor_to_pixel_count(50), 6);
  ASSERT_EQ(" 75% → 9 pixels", sensor_to_pixel_count(75), 9);
  ASSERT_EQ("100% → 12 pixels (full)", sensor_to_pixel_count(100), RING_SIZE);

  /* Clamped to RING_SIZE even if somehow >100 */
  ASSERT_EQ("result never > RING_SIZE", sensor_to_pixel_count(100) <= RING_SIZE,
            1);

  /* Monotonicity */
  int mono = 1;
  for (int v = 0; v < 99; v++) {
    if (sensor_to_pixel_count(v) > sensor_to_pixel_count(v + 1)) {
      mono = 0;
      break;
    }
  }
  ASSERT_EQ("pixel count monotonically non-decreasing", mono, 1);

  printf("\n--- overflow_led_state() ---\n");

  ASSERT_EQ(" 0 pixels → overflow OFF", overflow_led_state(0), 0);
  ASSERT_EQ("11 pixels → overflow OFF", overflow_led_state(RING_SIZE - 1), 0);
  ASSERT_EQ("12 pixels → overflow ON", overflow_led_state(RING_SIZE), 1);

  printf("\n--- apply_display() updates sim state ---\n");

  apply_display(0);
  ASSERT_EQ("apply(0): sim_pixels=0", sim_pixels, 0);
  ASSERT_EQ("apply(0): sim_overflow=0", sim_overflow, 0);

  apply_display(6);
  ASSERT_EQ("apply(6): sim_pixels=6", sim_pixels, 6);
  ASSERT_EQ("apply(6): sim_overflow=0", sim_overflow, 0);

  apply_display(RING_SIZE);
  ASSERT_EQ("apply(12): sim_pixels=12", sim_pixels, RING_SIZE);
  ASSERT_EQ("apply(12): sim_overflow=1", sim_overflow, 1);

  printf("\n--- Full pipeline (sensor → display) ---\n");

  apply_display(sensor_to_pixel_count(50));
  ASSERT_EQ("50%: 6 pixels, no overflow", sim_pixels, 6);
  ASSERT_EQ("50%: overflow OFF", sim_overflow, 0);

  apply_display(sensor_to_pixel_count(100));
  ASSERT_EQ("100%: 12 pixels, overflow ON", sim_pixels, RING_SIZE);
  ASSERT_EQ("100%: overflow LED is ON", sim_overflow, 1);

  printf("\n");
  TEST_SUMMARY();
  return _fail > 0 ? 1 : 0;
}
