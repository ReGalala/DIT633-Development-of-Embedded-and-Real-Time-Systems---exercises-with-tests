/*
 * logic.h – EX2: Parking Sensor System with Two Arduino Boards
 *
 * The sensing and actuating functions are separated:
 *
 * SENSING side (measures echo, sends integer distance over serial):
 *   echo_to_distance()   – converts echo µs → cm (same formula as EX1)
 *   serialize_distance() – formats distance as a decimal string for Serial
 *
 * ACTUATING side (receives integer distance, drives LEDs + speaker):
 *   parse_distance()         – parses received serial string → int cm
 *   distance_to_led_count()  – same mapping as EX1
 *   tone_active()            – same as EX1
 *   is_danger_zone()         – same as EX1
 *   apply_leds()             – same as EX1
 */

#ifndef LOGIC_H
#define LOGIC_H

#define LED1_PIN 2
#define LED2_PIN 3
#define LED3_PIN 4
#define LED4_PIN 5
#define SPEAKER_PIN 9

#define DIST_MAX 200
#define DIST_TONE 250
#define DIST_ALL_LEDS 30
#define DIST_DANGER 25

/* ── Sensing-side functions ─────────────────────────────────────────── */

/*
 * echo_to_distance(echo_us)
 *   Formula: distance_cm = echo_us / 58.0
 */
float echo_to_distance(unsigned long echo_us);

/*
 * serialize_distance(dist_cm, buf, buf_size)
 *   Writes the integer distance as a decimal ASCII string into buf.
 *   e.g. dist_cm=123.4 → buf="123"
 */
void serialize_distance(float dist_cm, char *buf, int buf_size);

/* ── Actuating-side functions (identical logic to EX1) ──────────────── */

int parse_distance(const char *serial_data); /* "123" → 123  */
int distance_to_led_count(float dist_cm);
int tone_active(float dist_cm);
int is_danger_zone(float dist_cm);
void apply_leds(int count);

#endif
