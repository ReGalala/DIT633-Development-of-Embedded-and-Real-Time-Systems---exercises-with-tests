/*
 * logic.h – EX1: LED Blink + Button (WP5)
 * Identical requirement to WP3 EX1 and WP4 EX1.
 *
 * Behaviour:
 *   - LED1 toggles every 1000 ms
 *   - LED2 mirrors the button state immediately
 */

#ifndef LOGIC_H
#define LOGIC_H

#define LED1_PIN 13
#define LED2_PIN 12
#define BUTTON_PIN 2

/*
 * update_leds(now_ms, button, led1, led2, last_toggle)
 *   now_ms      – current simulated time in milliseconds
 *   button      – 1 pressed / 0 released
 *   led1        – pointer to LED1 state, toggled every 1000 ms
 *   led2        – pointer to LED2 state, set equal to button
 *   last_toggle – pointer to timestamp of last LED1 toggle
 */
void update_leds(unsigned long now_ms, int button, int *led1, int *led2,
                 unsigned long *last_toggle);

#endif
