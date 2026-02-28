/*
 * logic.h – EX1: Temperature → LED Bar (5 LEDs, interrupt-driven)
 *
 * Core logic: given a temperature, compute how many LEDs (0-5) should be ON.
 * The mapping is defined by configurable thresholds.
 *
 * In the real Arduino sketch the reading happens in a timer ISR.
 * Here we test the pure classification function offline.
 */

#ifndef LOGIC_H
#define LOGIC_H

/* 5 LED pins */
#define LED1_PIN 8
#define LED2_PIN 9
#define LED3_PIN 10
#define LED4_PIN 11
#define LED5_PIN 12

/* Default thresholds (°C).  Students may change these in their sketch. */
#define THRESH_1 10 /* >= 0  and  < THRESH_1  → 1 LED  */
#define THRESH_2 20 /* >= THRESH_1 and < THRESH_2 → 2 LEDs */
#define THRESH_3 30 /* >= THRESH_2 and < THRESH_3 → 3 LEDs */
#define THRESH_4 40 /* >= THRESH_3 and < THRESH_4 → 4 LEDs */
                    /* >= THRESH_4                → 5 LEDs */

/*
 * temp_to_led_count(temp_c)
 *   Maps a temperature (°C) to the number of LEDs that should be ON (0-5).
 *   Students define their own thresholds – the tests use the defaults above.
 */
int temp_to_led_count(float temp_c);

/*
 * apply_leds(count)
 *   Turns ON the first `count` LED pins and turns the rest OFF.
 *   Uses digitalWrite() from harness.h.
 */
void apply_leds(int count);

#endif
