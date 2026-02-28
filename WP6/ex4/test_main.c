/*
 * test_main.c – EX4: Pulse Oximeter (simulation tests)
 *
 * Compile:  gcc test_main.c logic.c -o test_ex4 -I../../WP3
 * Run:      ./test_ex4
 *
 * No MAX30100 sensor needed. Tests the pure classification and
 * formatting logic that processes the sensor readings.
 *
 * Thresholds (from logic.h):
 *   SpO2: >= 95% → NORMAL,  90-94 → WARNING,  < 90 → CRITICAL
 *   BPM:  60-100 → NORMAL,  < 60  → BRADYCARDIA, > 100 → TACHYCARDIA
 */

#include "../../WP3/harness.h"
#include "logic.h"
#include <string.h>

int main(void) {
  char buf[64];
  printf("=== EX4: Pulse Oximeter Tests ===\n\n");

  /* ── classify_spo2() ─────────────────────────────────────── */
  printf("--- classify_spo2() ---\n");

  ASSERT_EQ("SpO2=100% → NORMAL", classify_spo2(100), SPO2_NORMAL);
  ASSERT_EQ("SpO2= 99% → NORMAL", classify_spo2(99), SPO2_NORMAL);
  ASSERT_EQ("SpO2= 95% → NORMAL", classify_spo2(95), SPO2_NORMAL);
  ASSERT_EQ("SpO2= 94% → WARNING", classify_spo2(94), SPO2_WARNING);
  ASSERT_EQ("SpO2= 92% → WARNING", classify_spo2(92), SPO2_WARNING);
  ASSERT_EQ("SpO2= 90% → WARNING", classify_spo2(90), SPO2_WARNING);
  ASSERT_EQ("SpO2= 89% → CRITICAL", classify_spo2(89), SPO2_CRITICAL);
  ASSERT_EQ("SpO2= 80% → CRITICAL", classify_spo2(80), SPO2_CRITICAL);
  ASSERT_EQ("SpO2=  0% → CRITICAL", classify_spo2(0), SPO2_CRITICAL);

  printf("\n--- classify_heartrate() ---\n");

  ASSERT_EQ("BPM=  60 → NORMAL", classify_heartrate(60), HR_NORMAL);
  ASSERT_EQ("BPM=  72 → NORMAL", classify_heartrate(72), HR_NORMAL);
  ASSERT_EQ("BPM= 100 → NORMAL", classify_heartrate(100), HR_NORMAL);
  ASSERT_EQ("BPM=  59 → BRADYCARDIA", classify_heartrate(59), HR_BRADYCARDIA);
  ASSERT_EQ("BPM=  40 → BRADYCARDIA", classify_heartrate(40), HR_BRADYCARDIA);
  ASSERT_EQ("BPM=   0 → BRADYCARDIA", classify_heartrate(0), HR_BRADYCARDIA);
  ASSERT_EQ("BPM= 101 → TACHYCARDIA", classify_heartrate(101), HR_TACHYCARDIA);
  ASSERT_EQ("BPM= 150 → TACHYCARDIA", classify_heartrate(150), HR_TACHYCARDIA);

  printf("\n--- format_reading() ---\n");

  format_reading(98, 72, buf, sizeof(buf));
  ASSERT_EQ("format contains 'SpO2'", (strstr(buf, "SpO2") != NULL), 1);
  ASSERT_EQ("format contains '98'", (strstr(buf, "98") != NULL), 1);
  ASSERT_EQ("format contains 'BPM'",
            (strstr(buf, "BPM") != NULL || strstr(buf, "bpm") != NULL), 1);
  ASSERT_EQ("format contains '72'", (strstr(buf, "72") != NULL), 1);

  format_reading(85, 45, buf, sizeof(buf));
  ASSERT_EQ("format '85,45' contains '85'", (strstr(buf, "85") != NULL), 1);
  ASSERT_EQ("format '85,45' contains '45'", (strstr(buf, "45") != NULL), 1);

  printf("\n--- Combined status ---\n");

  /* Normal reading */
  ASSERT_EQ("SpO2=98, BPM=72: both NORMAL",
            classify_spo2(98) == SPO2_NORMAL &&
                classify_heartrate(72) == HR_NORMAL,
            1);

  /* Emergency reading */
  ASSERT_EQ("SpO2=85, BPM=140: SPO2_CRITICAL + TACHYCARDIA",
            classify_spo2(85) == SPO2_CRITICAL &&
                classify_heartrate(140) == HR_TACHYCARDIA,
            1);

  printf("\n");
  TEST_SUMMARY();
  return _fail > 0 ? 1 : 0;
}
