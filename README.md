# DIT633 – Development of Embedded and Real-Time Systems

This repository contains exercise templates and automated tests for the course
**DIT633 Development of Embedded and Real-Time Systems** at the University of Gothenburg.

> **⚠️ This repository does not contain solutions.**  
> You are expected to write your own implementation for each exercise.
> The tests are here to help you verify that your solution is correct.

---

## How to use this repository

1. **Read the instructions** — open the `instructions.txt` inside the relevant exercise folder.
2. **Implement your solution** — create the required source file(s) as described in the instructions.
3. **Run the tests** — use the `run_test.sh` script in the exercise folder.

---

## Solving an exercise

Each exercise folder contains:

| File | Purpose |
|---|---|
| `instructions.txt` | Full exercise description + exact functions to implement |
| `run_test.sh` | Automated test script |
| `logic.h` *(Arduino exercises only)* | Function signatures you must implement in `logic.c` |
| `test_main.c` *(Arduino exercises only)* | Test driver compiled by `run_test.sh` |
| `tests/input*.txt` *(standard C exercises)* | Test inputs fed to your program via stdin |
| `tests/expected*.txt` *(where applicable)* | Expected output for `diff`-based tests |

### Standard C exercises (WP1, WP2, WP4 EX4, WP5 bonus, WP6 bonus, WP7 bonus)

1. Create `main.c` (or the file named in `instructions.txt`) in the exercise folder.
2. Run the test script — it compiles and tests your program automatically.

### Arduino / Simulation exercises (WP3, WP4 EX1-EX3, WP5, WP6 EX1-EX4)

Arduino exercises cannot be run on a real board in CI, so the core logic is
extracted into pure C functions and tested without any hardware:

1. Create `logic.c` in the exercise folder.
2. Implement the functions declared in `logic.h` (exact signatures and behaviour are in `instructions.txt`).
3. Run the test script — it compiles `test_main.c + logic.c` and runs the simulation.

> **No Arduino board, Arduino IDE, or any library is needed to run these tests.**  
> The shared file `WP3/harness.h` provides mock implementations of `millis()`,
> `digitalWrite()`, `digitalRead()`, and `delay()`.

---

## Running the tests

```bash
# Navigate to the exercise folder, then:
chmod +x run_test.sh   # only needed the first time
./run_test.sh
```

A passing run looks like:
```
✅ PASS  t=1000: LED1 toggled ON
✅ PASS  t=2000: LED1 toggled OFF
...
Results: 18 passed, 0 failed
```

A failing test shows the expected vs. actual value so you know exactly what to fix.

---

## Work Package overview

| WP | Exercises | Type | Topics |
|---|---|---|---|
| **WP1** | EX1–EX5, bonus | Standard C | I/O, arrays, files, bitpacking, strings |
| **WP2** | EX1–EX4 | Standard C | Robot, linked list, binary files, bitpacking |
| **WP3** | EX1–EX4 | Arduino (simulation) | LED blink, temp/light sensor, analog ADC, keypad |
| **WP3** | EX5–EX6, bonus | Standard C | Pointers/arrays, string copy, matrix addition |
| **WP4** | EX1–EX3 | Arduino (simulation) | Timer interrupts, servo/timer, NeoPixel ring |
| **WP4** | EX4, bonus | Standard C | Search + selection sort, string permutations |
| **WP5** | EX1, EX2a, EX2b | Arduino (simulation) | LED blink, temp meter, temp/light meter |
| **WP5** | bonus | Standard C | Elevator status byte (bitpacking) |
| **WP6** | EX1–EX4 | Arduino (simulation) | Parking sensor, two-Arduino system, Stargate, pulse oximeter |
| **WP6** | bonus | Standard C | Find and remove shortest string |
| **WP7** | bonus | Standard C | Fibonacci sequence via linked list |

---

## Requirements

- **GCC** (or any standard C compiler available as `gcc`)
- **bash** shell (macOS/Linux)
- For WP3–WP6 simulation tests: no extra libraries needed

> For Arduino exercises, the automated tests verify the *logic* only.
> The actual hardware wiring (TinkerCad / physical board) must be built and tested separately.
