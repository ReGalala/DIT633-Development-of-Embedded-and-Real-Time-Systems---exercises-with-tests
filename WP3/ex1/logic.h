/*
 * logic.h – EX1: LED Blink + Button
 *
 * Students implement update_leds() in their main Arduino sketch.
 * For testing, they extract that logic into this standalone function.
 *
 * Behaviour required by instructions:
 *   - LED1 toggles every 1000 ms (blink)
 *   - LED2 is ON when button is pressed, OFF otherwise
 */

#ifndef LOGIC_H
#define LOGIC_H

#define LED1_PIN 13
#define LED2_PIN 12
#define BUTTON_PIN 2

/*
 * Call once per simulated tick.
 *
 *   now_ms        – current time in milliseconds (from millis())
 *   button        – 1 if button pressed, 0 if not
 *   led1          – pointer to LED1 state (0=OFF, 1=ON), read and updated
 *   led2          – pointer to LED2 state (0=OFF, 1=ON), updated
 *   last_toggle   – pointer to timestamp of last LED1 toggle, updated
 */
void update_leds(unsigned long now_ms, int button, int *led1, int *led2,
                 unsigned long *last_toggle);

#endif
