/*
 * actuators.c
 *
 *  Created on: Nov 26, 2026
 *      Author: alice vo
 */

#include "actuators.h"
#include "main.h"
#include "tim.h"
#include <stdint.h>

/*
 * TO DO: configure pwm channels
 *
 */

void actuators_init(void) {
	dropper_set_pwm(DROPPER_NEUTRAL_PWM);
	grabber_set_pwm(GRABBER_NEUTRAL_PWM);
	torpedo_set_pwm(TORPEDO_ARMED_PWM);

	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_4);
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim5, TIM_CHANNEL_2);
}

void dropper_set_pwm(uint16_t pulse_width) {
	if (pulse_width < DROPPER_MIN_PWM || pulse_width > DROPPER_MAX_PWM) {
		return;
	}

	__HAL_TIM_SET_COMPARE(
			&htim1,
			TIM_CHANNEL_4,
			pulse_width
		);
}

void grabber_set_pwm(uint16_t pulse_width) {
	if (pulse_width < GRABBER_MIN_PWM || pulse_width > GRABBER_MAX_PWM) {
		return;
	}

	__HAL_TIM_SET_COMPARE(
			&htim2,
			TIM_CHANNEL_1,
			pulse_width
		);
}

void torpedo_set_pwm(uint16_t pulse_width) {
	if (pulse_width < TORPEDO_MIN_PWM || pulse_width > TORPEDO_MAX_PWM) {
		return;
	}

	__HAL_TIM_SET_COMPARE(
			&htim5,
			TIM_CHANNEL_2,
			pulse_width
		);
}

void servo1_set_pwm(uint16_t pulse_width) {
	return; // do we even have this

	if (pulse_width < ACTUATOR_MIN_PWM || pulse_width > ACTUATOR_MAX_PWM) {
		return;
	}

	__HAL_TIM_SET_COMPARE(
			&htim1,
			TIM_CHANNEL_4, // will be diff timer n channel
			pulse_width
		);
}

void servo2_set_pwm(uint16_t pulse_width) {
	return; // do we even have this

	if (pulse_width < ACTUATOR_MIN_PWM || pulse_width > ACTUATOR_MAX_PWM) {
		return;
	}

	__HAL_TIM_SET_COMPARE(
			&htim1,
			TIM_CHANNEL_4, // will be diff timer n channel
			pulse_width
		);
}
