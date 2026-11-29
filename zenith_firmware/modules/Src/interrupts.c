/*
 * interrupts.c
 *
 *  Created on: Nov 27, 2026
 *      Author: alice vo
 */

#include "main.h"
#include "interrupts.h"
#include "motors.h"


void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
	if (GPIO_Pin != GPIO_PIN_15) {
	    return;
	}

	if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_15) == GPIO_PIN_SET) {
		// if FAULT pin is set high, set the int and ext pins either low or high idk because henry fuggin forgot
		// TODO set int and ext pins
	}
	else {
		// if FAULT pin is set low
		// TODO set int and ext pins
	}
}
