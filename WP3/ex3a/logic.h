/*
 * logic.h – EX3a: Temperature Meter V2.0 (Analog ADC)
 *
 * The Arduino reads voltage on A0 from a temperature sensor.
 * Students implement the ADC-to-temperature conversion formula:
 *
 *   VOUT (mV) = ADC_value × 5000 / 1024
 *   Temperature (°C) = (VOUT − 500) / 10
 *
 * This file declares the pure conversion function (no Arduino API
 * calls), making it testable without hardware.
 */

#ifndef LOGIC_H
#define LOGIC_H

#define TEMP_OUT_PIN A0 /* analog input (defined for reference) */

/*
 * adc_to_temp(adc_value)
 *   adc_value – raw 10-bit ADC reading (0–1023) from analogRead(A0)
 *   Returns temperature in degrees Celsius as a float.
 *
 *   Formula:
 *     vout_mv = adc_value * 5000.0f / 1024.0f
 *     temp    = (vout_mv - 500.0f) / 10.0f
 */
float adc_to_temp(int adc_value);

#endif
