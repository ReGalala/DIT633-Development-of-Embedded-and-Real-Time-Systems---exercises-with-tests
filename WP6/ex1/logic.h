/*
 * logic.h – EX1: Parking Assistance System (single Arduino)
 *
 * Hardware (pins from instructions):
 *   Ultrasonic: SIG = pin 7
 *   Speaker:    pin 9
 *   LEDs:       pins 2, 3, 4, 5  (4 red LEDs)
 *
 * Requirements:
 *   - Detect obstacles 25–200 cm
 *   - LED 1 lights at <= 200cm, all 4 at <= 30cm
 *   - Tone activates at <= 250cm (gets "more annoying" the closer)
 *   - Danger zone (< 25cm): all LEDs blink, super-annoying tone
 *
 * LED mapping (students may choose; tests use these defaults):
 *   > 200cm        → 0 LEDs (out of range)
 *   101–200cm      → 1 LED
 *    61–100cm      → 2 LEDs
 *    31– 60cm      → 3 LEDs
 *   <= 30cm        → 4 LEDs
 */

#ifndef LOGIC_H
#define LOGIC_H

#define LED1_PIN 2
#define LED2_PIN 3
#define LED3_PIN 4
#define LED4_PIN 5
#define SPEAKER_PIN 9
#define TRIGGER_PIN 7

/* Distance thresholds (cm) */
#define DIST_MAX 200     /* detection range maximum */
#define DIST_TONE 250    /* tone activates below this */
#define DIST_ALL_LEDS 30 /* all 4 LEDs below this    */
#define DIST_DANGER 25   /* danger zone below this   */

/*
 * echo_to_distance(echo_us)
 *   Converts raw ultrasonic echo duration (microseconds) to distance in cm.
 *   Formula: distance = echo_us / 58.0   (speed-of-sound approximation)
 */
float echo_to_distance(unsigned long echo_us);

/*
 * distance_to_led_count(dist_cm)
 *   Returns number of LEDs to light (0–4):
 *     > 200cm  → 0
 *     101–200  → 1
 *      61–100  → 2
 *      31–60   → 3
 *     <= 30    → 4
 */
int distance_to_led_count(float dist_cm);

/*
 * tone_active(dist_cm)
 *   Returns 1 if the speaker should produce a tone (dist_cm <= DIST_TONE),
 *   0 otherwise.
 */
int tone_active(float dist_cm);

/*
 * is_danger_zone(dist_cm)
 *   Returns 1 if dist_cm < DIST_DANGER (all LEDs blink, panic tone),
 *   0 otherwise.
 */
int is_danger_zone(float dist_cm);

/*
 * apply_leds(count)
 *   Sets LED pins 2–5: first `count` HIGH, rest LOW.
 */
void apply_leds(int count);

#endif
