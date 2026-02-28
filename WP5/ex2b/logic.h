/*
 * logic.h – EX2b: Temperature and Light Meter
 * Same requirement as WP3 EX2.
 *
 * Normal dependency table:
 *   temp < -12°C           → light  0%        GREEN if match
 *   -12°C to  0°C          → light  1%-20%    GREEN if match
 *    0°C  to 20°C          → light 21%-60%    GREEN if match
 *   >= 21°C                → light 61%-100%   GREEN if match
 *   Temp too high for light → LED_RED
 *   Temp too low  for light → LED_YELLOW
 */

#ifndef LOGIC_H
#define LOGIC_H

#define LED_GREEN 0
#define LED_RED 1
#define LED_YELLOW 2

#define LED_GREEN_PIN 9
#define LED_RED_PIN 10
#define LED_YELLOW_PIN 11

/*
 * classify(temp_c, light_pct)
 *   Returns LED_GREEN, LED_RED, or LED_YELLOW.
 */
int classify(float temp_c, int light_pct);

/*
 * apply_leds(result)
 *   Drives Green/Red/Yellow pins; one HIGH, others LOW.
 */
void apply_leds(int result);

#endif
