/*
 * logic.h – EX4: Keyboard Scanning V2.0 (using keypad.h interface)
 *
 * Same 4×4 matrix keypad as EX3b, but now using the keypad.h library
 * abstraction. The core logic (reading a key, printing its value)
 * is tested here independently of the Arduino board.
 *
 * For desktop simulation:
 *   - Keypad object is replaced by a function get_key() that reads
 *     from a simulated key state.
 *   - Students implement process_key(char key) to handle a detected key.
 */

#ifndef LOGIC_H
#define LOGIC_H

#define NO_KEY '\0' /* keypad.h convention: no key pressed */

/*
 * get_key() – simulates Keypad::getKey()
 *   Returns the currently pressed key character ('0'-'9', 'A'-'D', '*','#')
 *   or NO_KEY ('\0') if nothing is pressed.
 */
char get_key(void);

/*
 * process_key(key)
 *   Called when a key is detected. Should print the key to serial output.
 *   For testing, output goes to stdout via printf().
 */
void process_key(char key);

/* Test helper: set which key is "pressed" in the simulation */
void sim_set_key(char key);

#endif
