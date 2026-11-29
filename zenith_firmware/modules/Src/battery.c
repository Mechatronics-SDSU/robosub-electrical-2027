/*
 * battery.c
 *
 *  Created on: Nov 27, 2026
 *      Author: alice vo
 */

#include "battery.h"
#include "main.h"
#include "adc.h"

#define ADC_REFERENCE_VOLTAGE 3.3f
#define ADC_MAX_VALUE         4095.0f
#define VBAT_DIVIDER_RATIO	  5.272f

uint32_t read_vbat_adc(void)
{
    uint32_t adc_value = 0;

    if (HAL_ADC_Start(&hadc1) != HAL_OK) {
        return 0;
    }

    if (HAL_ADC_PollForConversion(&hadc1, 100) == HAL_OK) {
        adc_value = HAL_ADC_GetValue(&hadc1);
    }

    HAL_ADC_Stop(&hadc1);

    return adc_value;
}

float get_battery_voltage(void) {
	uint32_t adc_val = read_vbat_adc();

	float voltage = ((float)adc_val * ADC_REFERENCE_VOLTAGE) / ADC_MAX_VALUE;

	return voltage * VBAT_DIVIDER_RATIO;
}
