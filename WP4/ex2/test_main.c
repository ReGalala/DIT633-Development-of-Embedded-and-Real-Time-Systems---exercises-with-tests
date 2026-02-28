/*
 * test_main.c – EX2: Analog Timer (simulation tests)
 *
 * Compile:  gcc test_main.c logic.c -o test_ex2 -I../../WP3
 * Run:      ./test_ex2
 *
 * Tests verify:
 *   (a) seconds_to_angle() maps 0-59 s to 0-180° correctly
 *   (b) format_time() produces correct MM:SS string output
 */

#include "../../WP3/harness.h"
#include "logic.h"
#include <string.h>

int main(void) {
  char buf[16];
  printf("=== EX2: Analog Timer Tests ===\n\n");

  /* ── seconds_to_angle() ─────────────────────────────────── */
  printf("--- seconds_to_angle() ---\n");

  ASSERT_EQ("  0 s →   0°", seconds_to_angle(0), 0);
  ASSERT_EQ(" 59 s → 180°", seconds_to_angle(59), 180);

  /* Mid-range: 30 s ≈ 91° (30*180/59 = 91.5 → floor 91 or round 92) */
  int mid = seconds_to_angle(30);
  ASSERT_EQ("30 s in [91,92]", (mid == 91 || mid == 92), 1);

  /* 15 s ≈ 45° (15*180/59 = 45.76 → 45 or 46) */
  int q1 = seconds_to_angle(15);
  ASSERT_EQ("15 s in [45,46]", (q1 == 45 || q1 == 46), 1);

  /* 45 s ≈ 137° (45*180/59 = 137.28 → 137) */
  int q3 = seconds_to_angle(45);
  ASSERT_EQ("45 s in [136,138]", (q3 >= 136 && q3 <= 138), 1);

  /* Monotonicity: angle must increase with seconds */
  int all_mono = 1;
  for (int s = 0; s < 58; s++) {
    if (seconds_to_angle(s) > seconds_to_angle(s + 1)) {
      all_mono = 0;
      break;
    }
  }
  ASSERT_EQ("angle is monotonically non-decreasing", all_mono, 1);

  /* Bounds: always in [0, 180] */
  int in_bounds = 1;
  for (int s = 0; s <= 59; s++) {
    int a = seconds_to_angle(s);
    if (a < 0 || a > 180) {
      in_bounds = 0;
      break;
    }
  }
  ASSERT_EQ("angle always in [0, 180]", in_bounds, 1);

  printf("\n--- format_time() ---\n");

  format_time(0, buf, sizeof(buf));
  ASSERT_EQ("  0 s → '00:00'", strcmp(buf, "00:00"), 0);

  format_time(59, buf, sizeof(buf));
  ASSERT_EQ(" 59 s → '00:59'", strcmp(buf, "00:59"), 0);

  format_time(60, buf, sizeof(buf));
  ASSERT_EQ(" 60 s → '01:00'", strcmp(buf, "01:00"), 0);

  format_time(65, buf, sizeof(buf));
  ASSERT_EQ(" 65 s → '01:05'", strcmp(buf, "01:05"), 0);

  format_time(3661, buf, sizeof(buf));
  ASSERT_EQ("3661 s → '61:01' (or wrapped)", strlen(buf) >= 5, 1);

  printf("\n");
  TEST_SUMMARY();
  return _fail > 0 ? 1 : 0;
}
