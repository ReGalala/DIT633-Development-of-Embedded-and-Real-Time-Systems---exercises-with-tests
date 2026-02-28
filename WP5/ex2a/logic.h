/*
 * logic.h – EX2a: Temperature Meter (5 LEDs)
 * Same requirement as WP4 EX1.
 */

#ifndef LOGIC_H
#define LOGIC_H

#define LED1_PIN 8
#define LED2_PIN 9
#define LED3_PIN 10
#define LED4_PIN 11
#define LED5_PIN 12

/* Temperature thresholds (°C) — students may adjust these */
#define THRESH_1 10
#define THRESH_2 20
#define THRESH_3 30
#define THRESH_4 40

/*
 * temp_to_led_count(temp_c)
 *   Returns number of LEDs to light (0-5):
 *     < 0°C         → 0
 *     0 – THRESH_1  → 1
 *     THRESH_1–2    → 2
 *     THRESH_2–3    → 3
 *     THRESH_3–4    → 4
 *     >= THRESH_4   → 5
 */
int temp_to_led_count(float temp_c);

/*
 * apply_leds(count)
 *   Sets LED pins 8–12 HIGH for the first `count`, LOW for the rest.
 */
void apply_leds(int count);

#endif
