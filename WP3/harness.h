/*
 * harness.h – Arduino simulation harness for WP3
 *
 * Replaces all Arduino API calls with pure-C equivalents.
 * Include this BEFORE any student logic files in test_main.c.
 *
 * Usage in test_main.c:
 *   #include "harness.h"
 *   // set time:   sim_set_time(1000);
 *   // set pin in: sim_set_input_pin(BUTTON_PIN, HIGH);
 *   // read pin:   sim_get_pin(LED1_PIN)  → 0 or 1
 */

#ifndef HARNESS_H
#define HARNESS_H

#include <stdint.h>
#include <stdio.h>

/* ── Arduino constants ───────────────────────────────────── */
#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
#define true 1
#define false 0

/* ── Simulated state ─────────────────────────────────────── */
static int _pin[20] = {0};
static unsigned long _sim_ms = 0;

/* ── Simulation control (call from tests) ────────────────── */
static inline void sim_set_time(unsigned long ms) { _sim_ms = ms; }
static inline void sim_advance(unsigned long ms) { _sim_ms += ms; }
static inline void sim_set_input_pin(int pin, int v) { _pin[pin] = v; }
static inline int sim_get_pin(int pin) { return _pin[pin]; }
static inline void sim_reset(void) {
  for (int i = 0; i < 20; i++)
    _pin[i] = 0;
  _sim_ms = 0;
}

/* ── Arduino API mocks ───────────────────────────────────── */
static inline unsigned long millis(void) { return _sim_ms; }
static inline void delay(unsigned long ms) { _sim_ms += ms; }
static inline void pinMode(int pin, int mode) {
  (void)pin;
  (void)mode;
}
static inline void digitalWrite(int pin, int val) { _pin[pin] = (val ? 1 : 0); }
static inline int digitalRead(int pin) { return _pin[pin]; }
/* analogRead: student must provide adc_to_temp() separately */

/* ── Simple test helpers ─────────────────────────────────── */
static int _pass = 0, _fail = 0;

#define ASSERT_EQ(label, got, expected)                                        \
  do {                                                                         \
    if ((got) == (expected)) {                                                 \
      printf("✅ PASS  %s\n", label);                                          \
      _pass++;                                                                 \
    } else {                                                                   \
      printf("❌ FAIL  %s  (got %d, expected %d)\n", label, (int)(got),        \
             (int)(expected));                                                 \
      _fail++;                                                                 \
    }                                                                          \
  } while (0)

#define ASSERT_NEAR(label, got, expected, tol)                                 \
  do {                                                                         \
    float _g = (got), _e = (expected), _t = (tol);                             \
    if (_g >= _e - _t && _g <= _e + _t) {                                      \
      printf("✅ PASS  %s\n", label);                                          \
      _pass++;                                                                 \
    } else {                                                                   \
      printf("❌ FAIL  %s  (got %.2f, expected %.2f ±%.2f)\n", label, _g, _e,  \
             _t);                                                              \
      _fail++;                                                                 \
    }                                                                          \
  } while (0)

#define TEST_SUMMARY() printf("\nResults: %d passed, %d failed\n", _pass, _fail)

#endif /* HARNESS_H */
