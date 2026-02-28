/*
 * logic.h – EX2: Analog Timer (seconds, interrupt-driven servo)
 *
 * Core logic: map elapsed seconds (0-59) to a servo angle (0-180°).
 * The servo sweeps one full rotation per minute.
 *
 * In the real sketch a timer ISR increments a counter each second.
 * Here we test the pure mapping function offline.
 */

#ifndef LOGIC_H
#define LOGIC_H

/*
 * seconds_to_angle(seconds)
 *   Maps 0-59 seconds to 0-180 degrees (linear interpolation).
 *   Formula: angle = seconds * 180 / 59
 *
 *   Returns an int (degrees, 0-180).
 */
int seconds_to_angle(int seconds);

/*
 * format_time(seconds, buf, buf_size)
 *   Formats elapsed seconds as "MM:SS" into buf.
 *   e.g. 65 seconds → "01:05"
 *   (Used for serial output in the real sketch.)
 */
void format_time(int total_seconds, char *buf, int buf_size);

#endif
