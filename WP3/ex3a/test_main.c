/*
 * test_main.c – EX3a: Temperature Meter V2.0 (simulation tests)
 *
 * Compile:  gcc test_main.c logic.c -o test_ex3a -I.. -lm
 * Run:      ./test_ex3a
 *
 * Formula from instructions:
 *   VOUT (mV) = ADC × 5000 / 1024
 *   Temp (°C) = (VOUT − 500) / 10
 *
 * All ASSERT_NEAR checks allow ±0.1°C to handle float rounding.
 */

#include "../harness.h"
#include "logic.h"
#include <math.h>

int main(void) {
  printf("=== EX3a: ADC → Temperature Conversion Tests ===\n\n");

  /* ── Known conversion values ─────────────────────────────
   * ADC=0    → VOUT=0 mV      → Temp = (0 - 500)/10 = -50.0°C
   * ADC=102  → VOUT≈497.1 mV  → Temp ≈ (497.1-500)/10 = -0.3°C
   * ADC=204  → VOUT≈994.1 mV  → Temp ≈ (994.1-500)/10 ≈ 49.4°C
   * ADC=512  → VOUT=2500 mV   → Temp = (2500-500)/10 = 200.0°C
   * ADC=205  → VOUT≈999 mV    → Temp ≈ (999-500)/10 ≈ 49.9°C
   * Sensor 0°C → expects VOUT=500mV → ADC = 500*1024/5000 = 102.4 ≈ 102
   * Sensor 25°C→ expects VOUT=750mV → ADC = 750*1024/5000 = 153.6 ≈ 154
   * ─────────────────────────────────────────────────────── */

  printf("--- Conversion accuracy ---\n");

  /* ADC = 0 → -50.0°C */
  ASSERT_NEAR("ADC=0   → -50.0°C", adc_to_temp(0), -50.0f, 0.1f);

  /* ADC = 102 ≈ 0°C sensor point */
  ASSERT_NEAR("ADC=102 →  ≈-0.3°C", adc_to_temp(102), -0.29f, 0.15f);

  /* ADC = 154 ≈ 25°C room temperature */
  {
    float expected = (154 * 5000.0f / 1024.0f - 500.0f) / 10.0f;
    ASSERT_NEAR("ADC=154 → ~25°C", adc_to_temp(154), expected, 0.1f);
  }

  /* ADC = 204 ≈ 49.4°C */
  {
    float expected = (204 * 5000.0f / 1024.0f - 500.0f) / 10.0f;
    ASSERT_NEAR("ADC=204 → ~49.4°C", adc_to_temp(204), expected, 0.1f);
  }

  /* ADC = 1023 (max) */
  {
    float expected = (1023 * 5000.0f / 1024.0f - 500.0f) / 10.0f;
    ASSERT_NEAR("ADC=1023 → max", adc_to_temp(1023), expected, 0.1f);
  }

  printf("\n--- Monotonicity (higher ADC → higher temp) ---\n");

  /* Temperature must increase with ADC */
  ASSERT_EQ("temp(100) < temp(200)", adc_to_temp(100) < adc_to_temp(200), 1);
  ASSERT_EQ("temp(200) < temp(500)", adc_to_temp(200) < adc_to_temp(500), 1);
  ASSERT_EQ("temp(500) < temp(1023)", adc_to_temp(500) < adc_to_temp(1023), 1);

  printf("\n--- Known zero-crossing ---\n");
  /* Sensor shows 0°C when VOUT = 500 mV, ADC ≈ 102 */
  ASSERT_EQ("adc_to_temp(102) is negative (just below 0°C)",
            adc_to_temp(102) < 0.0f, 1);
  ASSERT_EQ("adc_to_temp(103) is positive (just above 0°C)",
            adc_to_temp(103) > 0.0f, 1);

  printf("\n");
  TEST_SUMMARY();
  return _fail > 0 ? 1 : 0;
}
