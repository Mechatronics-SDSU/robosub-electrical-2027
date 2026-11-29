/*
 * motors.c
 *
 *  Created on: Nov 26, 2026
 *      Author: alice vo
 */
#include "motors.h"
#include "tim.h"
#include <stdbool.h>

static volatile bool motors_killed = false;

void motor_init(void) {
	uint16_t neutral_values[MOTOR_COUNT];

	for (uint8_t i = 0; i < MOTOR_COUNT; i++) {
		neutral_values[i] = MOTOR_NEUTRAL_PWM;
	}

	if(update_motors(neutral_values) != 0) {
		Error_Handler();
	}

	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_4);

	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4);
}

int update_motors(uint16_t* motor_vals){
	if (motor_vals == NULL || motors_killed) {
	        return -1;
	}

	for (uint8_t i = 0; i < MOTOR_COUNT; i++) {
		if (motor_vals[i] < MOTOR_MIN_PULSE || motor_vals[i] > MOTOR_MAX_PULSE) {
			return -1;
	    }
	}

	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_4, motor_vals[0]);
	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, motor_vals[1]);
	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, motor_vals[2]);
	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, motor_vals[3]);

	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, motor_vals[4]);
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, motor_vals[5]);
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, motor_vals[6]);
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, motor_vals[7]);

	return 0;
}

void motor_kill(void) {
	uint16_t neutral_values[MOTOR_COUNT];

	for (uint8_t i = 0; i < MOTOR_COUNT; i++) {
		neutral_values[i] = MOTOR_NEUTRAL_PWM;
	}

	if(update_motors(neutral_values) != 0) {
		Error_Handler();
	}

	motors_killed = true;

	// set ESC_KILL pin high
	HAL_GPIO_WritePin(GPIOE, GPIO_PIN_14, GPIO_PIN_SET);
}

void motor_release(void) {
	motors_killed = false;

	//set ESC_KILL pin low
	HAL_GPIO_WritePin(GPIOE, GPIO_PIN_14, GPIO_PIN_SET);
}

bool motor_is_killed(void) {
	return motors_killed;
}
