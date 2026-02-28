/*
 * logic.h – EX2: Temperature and Light Meter
 *
 * Core logic: classify a (temperature, light) pair as NORMAL,
 * TOO_HOT (temp too high for measured light), or TOO_COLD.
 *
 * Normal dependency table (from instructions):
 *   Temp < -12°C        → Light  0%
 *   -12°C .. 0°C        → Light  1% – 20%
 *    0°C .. 20°C        → Light 21% – 60%
 *   >= 21°C             → Light 61% – 100%
 */

#ifndef LOGIC_H
#define LOGIC_H

#define LED_GREEN 0  /* normal dependency */
#define LED_RED 1    /* temperature too HIGH for given light */
#define LED_YELLOW 2 /* temperature too LOW  for given light */

#define LED_GREEN_PIN 9
#define LED_RED_PIN 10
#define LED_YELLOW_PIN 11

/*
 * classify(temp_c, light_pct)
 *   temp_c    – temperature in degrees Celsius (float)
 *   light_pct – light intensity 0–100 (int)
 *
 * Returns LED_GREEN, LED_RED, or LED_YELLOW.
 */
int classify(float temp_c, int light_pct);

/*
 * apply_leds(result)
 *   Drives the three LED pins according to classify() result.
 *   Uses digitalWrite() from harness.h.
 */
void apply_leds(int result);

#endif
