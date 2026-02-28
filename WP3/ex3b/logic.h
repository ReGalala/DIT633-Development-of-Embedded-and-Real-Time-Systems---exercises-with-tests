/*
 * logic.h – EX3b: Keyboard Scanning (without keypad.h)
 *
 * 4×4 matrix keypad connected:
 *   Rows (output)   → Port B bits 0-3  (Arduino pins 8-11)
 *   Columns (input) → Port D bits 0-3  (Arduino pins 2-5, with pull-ups)
 *
 * Key layout:
 *   Row 0: 1  2  3  A
 *   Row 1: 4  5  6  B
 *   Row 2: 7  8  9  C
 *   Row 3: *  0  #  D   → mapped as: *=0xE, #=0xF in hex display
 *
 * Scanning algorithm:
 *   1. Drive one row LOW, keep others HIGH.
 *   2. Read all 4 column pins.
 *   3. If a column reads LOW → key at (row, col) is pressed.
 *   4. Repeat for each row.
 */

#ifndef LOGIC_H
#define LOGIC_H

/* Row pins (output) */
#define ROW0_PIN 8
#define ROW1_PIN 9
#define ROW2_PIN 10
#define ROW3_PIN 11

/* Column pins (input with pull-up, LOW when key pressed) */
#define COL0_PIN 2
#define COL1_PIN 3
#define COL2_PIN 4
#define COL3_PIN 5

/* Return values */
#define NO_KEY -1 /* no key pressed */

/*
 * scan_keypad()
 *   Drives each row LOW in turn, reads the column pins.
 *   Returns the character of the pressed key, or NO_KEY if none pressed.
 *   Key characters: '0'-'9', 'A'-'F'  (using common hex keypad mapping).
 */
int scan_keypad(void);

/*
 * For testing: instead of actually doing digitalRead/Write,
 * use the simulation helpers below.
 *
 * sim_press_key(row, col) simulates a key press at (row, col)
 * by setting the correct column pin LOW when the matching row is driven LOW.
 * Call sim_reset() to release all keys.
 */
void sim_press_key(int row, int col);

#endif
