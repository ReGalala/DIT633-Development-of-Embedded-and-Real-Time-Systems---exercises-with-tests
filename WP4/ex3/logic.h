/*
 * logic.h – EX3: NeoPixel Ring + Overflow LED
 *
 * Core logic: map a sensor reading (0-100%) to a number of NeoPixel LEDs
 * that should be lit (0-RING_SIZE), plus an overflow (red) LED.
 *
 * The ring has RING_SIZE pixels. When all pixels are ON the extra red LED
 * also turns ON (indicating the limit has been reached).
 */

#ifndef LOGIC_H
#define LOGIC_H

#define RING_SIZE 12  /* typical NeoPixel ring pixel count */
#define RED_LED_PIN 7 /* standard red overflow LED pin     */

/*
 * sensor_to_pixel_count(value_pct)
 *   Maps a sensor reading (0-100%) to the number of NeoPixel pixels
 * (0-RING_SIZE). Linear: count = value_pct * RING_SIZE / 100   (rounded down)
 */
int sensor_to_pixel_count(int value_pct);

/*
 * overflow_led_state(pixel_count)
 *   Returns 1 (ON) if pixel_count >= RING_SIZE (all pixels lit → overflow),
 *   returns 0 (OFF) otherwise.
 */
int overflow_led_state(int pixel_count);

/*
 * apply_display(pixel_count)
 *   Uses the simulation harness to record how many pixels are lit and
 *   whether the overflow LED is ON. Stores results in sim_pixels and
 *   sim_overflow for test inspection.
 */
void apply_display(int pixel_count);

/* Test-accessible simulation state */
extern int sim_pixels;   /* pixels currently ON (set by apply_display) */
extern int sim_overflow; /* overflow LED state  (set by apply_display) */

#endif
