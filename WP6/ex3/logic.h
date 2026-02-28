/*
 * logic.h – EX3: Stargate (24-pixel NeoPixel ring + 4×4 keypad)
 *
 * A Stargate address has 7 digits (entered via keypad).
 * Behaviour:
 *   - Each of the first 6 accepted digits "locks in" 2 LEDs on the ring.
 *   - The 7th digit only locks in if the full address is valid.
 *   - Invalid 7th digit → error animation; valid → 7th pair lights up.
 *
 * Ring: RING_SIZE = 24 pixels. First 12 positions are used for locking (6×2).
 * The remaining 12 are used for animation (not tested here).
 *
 * Valid addresses (define your own list in logic.c):
 *   {1,2,3,4,5,6,7}, {7,6,5,4,3,2,1}, {1,3,5,7,2,4,6}
 */

#ifndef LOGIC_H
#define LOGIC_H

#define RING_SIZE 24
#define ADDRESS_LEN 7
#define MAX_VALID_ADDR 8 /* max entries in the valid-address table */

/*
 * is_valid_address(digits, len)
 *   Returns 1 if the 7-digit array matches a known valid address, 0 otherwise.
 */
int is_valid_address(const int digits[], int len);

/*
 * leds_locked_for_digit(digit_num)
 *   Returns how many ring LEDs should be constantly ON after `digit_num`
 *   digits have locked in.
 *   Formula: digit_num * 2  (2 LEDs per locked digit, max 14 for all 7)
 */
int leds_locked_for_digit(int digit_num);

/*
 * keypad_to_digit(key)
 *   Maps a single keypad character to a Stargate address digit (1–16).
 *   '1'–'9' → 1–9,  'A'→10, 'B'→11, 'C'→12, 'D'→13, '*'→14, '0'→15, '#'→16
 *   Returns -1 for invalid/unsupported keys.
 */
int keypad_to_digit(char key);

/*
 * address_complete(digits_entered)
 *   Returns 1 if all 7 digits have been entered, 0 otherwise.
 */
int address_complete(int digits_entered);

#endif
