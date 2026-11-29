/*
 * battery.h
 *
 *  Created on: Nov 27, 2026
 *      Author: alice vo
 */

#ifndef INC_BATTERY_H_
#define INC_BATTERY_H_

#include "main.h"

/**
 * @brief Reads the raw ADC value from the battery-voltage input.
 *
 * Starts ADC1, waits for the ADC conversion to complete, and returns
 * the raw conversion result from ADC1_IN7.
 *
 * @return Raw ADC conversion value.
 * @return 0 if the ADC conversion could not be started or completed.
 */
uint32_t read_vbat_adc(void);

/**
 * @brief Measures the battery voltage.
 *
 * Converts the raw ADC1_IN7 reading into the voltage present at the
 * ADC pin and applies the configured voltage-divider ratio to
 * calculate the original battery voltage.
 *
 * @return Battery voltage in volts.
 */
float get_battery_voltage(void);

#endif /* INC_BATTERY_H_ */
