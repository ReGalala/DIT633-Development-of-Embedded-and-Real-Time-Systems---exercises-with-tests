/*
 * test_main.c – EX2: Parking Sensor – Two Arduino Boards (simulation tests)
 *
 * Compile:  gcc test_main.c logic.c -o test_ex2 -I../../WP3 -lm
 * Run:      ./test_ex2
 *
 * Tests verify:
 *   (a) Sensing side: echo_to_distance() + serialize_distance()
 *   (b) Actuating side: parse_distance() + LED/tone/danger logic
 *   (c) Round-trip: echo → serialise → parse → LEDs
 */

#include "../../WP3/harness.h"
#include "logic.h"
#include <string.h>

int main(void) {
  char buf[16];
  printf("=== EX2: Two-Arduino Parking Sensor Tests ===\n\n");

  /* ── (a) Sensing side ────────────────────────────────────── */
  printf("--- (a) Sensing: echo_to_distance() ---\n");
  ASSERT_NEAR("echo=580µs  → 10cm", echo_to_distance(580), 10.0f, 0.5f);
  ASSERT_NEAR("echo=5800µs → 100cm", echo_to_distance(5800), 100.0f, 1.0f);
  ASSERT_NEAR("echo=11600µs→ 200cm", echo_to_distance(11600), 200.0f, 1.0f);

  printf("\n--- (a) Sensing: serialize_distance() ---\n");
  serialize_distance(100.0f, buf, sizeof(buf));
  ASSERT_EQ("100cm serialises to '100'", strcmp(buf, "100"), 0);

  serialize_distance(30.0f, buf, sizeof(buf));
  ASSERT_EQ(" 30cm serialises to '30'", strcmp(buf, "30"), 0);

  serialize_distance(0.0f, buf, sizeof(buf));
  ASSERT_EQ("  0cm serialises to '0'", strcmp(buf, "0"), 0);

  /* ── (b) Actuating side ──────────────────────────────────── */
  printf("\n--- (b) Actuating: parse_distance() ---\n");
  ASSERT_EQ("parse '100' → 100", parse_distance("100"), 100);
  ASSERT_EQ("parse '30'  →  30", parse_distance("30"), 30);
  ASSERT_EQ("parse '250' → 250", parse_distance("250"), 250);
  ASSERT_EQ("parse '0'   →   0", parse_distance("0"), 0);

  printf("\n--- (b) Actuating: LED count from parsed distance ---\n");
  ASSERT_EQ("parse '200' → 1 LED", distance_to_led_count(parse_distance("200")),
            1);
  ASSERT_EQ("parse '30'  → 4 LEDs", distance_to_led_count(parse_distance("30")),
            4);
  ASSERT_EQ("parse '300' → 0 LEDs",
            distance_to_led_count(parse_distance("300")), 0);

  printf("\n--- (b) Actuating: tone and danger from parsed distance ---\n");
  ASSERT_EQ("parse '100' → tone ON", tone_active(parse_distance("100")), 1);
  ASSERT_EQ("parse '300' → tone OFF", tone_active(parse_distance("300")), 0);
  ASSERT_EQ("parse '24'  → DANGER", is_danger_zone(parse_distance("24")), 1);
  ASSERT_EQ("parse '25'  → not DANGER", is_danger_zone(parse_distance("25")),
            0);

  printf("\n--- (c) Round-trip: echo → serialize → parse → LED count ---\n");

  /* 1740µs → 30cm → serialize "30" → parse 30 → 4 LEDs */
  float dist = echo_to_distance(1740);
  serialize_distance(dist, buf, sizeof(buf));
  int received = parse_distance(buf);
  ASSERT_EQ("1740µs round-trip: 4 LEDs", distance_to_led_count(received), 4);

  /* 11600µs → 200cm → serialize "200" → parse 200 → 1 LED */
  dist = echo_to_distance(11600);
  serialize_distance(dist, buf, sizeof(buf));
  received = parse_distance(buf);
  ASSERT_EQ("11600µs round-trip: 1 LED", distance_to_led_count(received), 1);

  printf("\n");
  TEST_SUMMARY();
  return _fail > 0 ? 1 : 0;
}
