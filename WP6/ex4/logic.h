/*
 * logic.h – EX4: Pulse Oximeter (MAX30100 sensor)
 *
 * The sensor provides SpO2 (blood-oxygen %) and heart rate (BPM).
 * This file declares pure classification functions that can be tested
 * without the actual sensor hardware.
 *
 * Clinical thresholds used here (adjust if course uses different values):
 *   SpO2: >= 95%  → NORMAL
 *         90–94%  → WARNING (low)
 *         < 90%   → CRITICAL
 *
 *   BPM:  60–100  → NORMAL
 *         < 60    → BRADYCARDIA (too slow)
 *         > 100   → TACHYCARDIA (too fast)
 */

#ifndef LOGIC_H
#define LOGIC_H

/* SpO2 status codes */
#define SPO2_NORMAL 0
#define SPO2_WARNING 1
#define SPO2_CRITICAL 2

/* Heart-rate status codes */
#define HR_NORMAL 0
#define HR_BRADYCARDIA 1
#define HR_TACHYCARDIA 2

/*
 * classify_spo2(spo2_pct)
 *   Returns SPO2_NORMAL, SPO2_WARNING, or SPO2_CRITICAL.
 */
int classify_spo2(int spo2_pct);

/*
 * classify_heartrate(bpm)
 *   Returns HR_NORMAL, HR_BRADYCARDIA, or HR_TACHYCARDIA.
 */
int classify_heartrate(int bpm);

/*
 * format_reading(spo2_pct, bpm, buf, buf_size)
 *   Formats a reading as "SpO2: XX% BPM: YYY" into buf.
 *   This is what the program would print to serial/display.
 */
void format_reading(int spo2_pct, int bpm, char *buf, int buf_size);

#endif
