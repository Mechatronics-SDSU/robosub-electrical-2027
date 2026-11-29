/*
 * motors.h
 *
 * handles motor control logic
 *
 *  Created on: Nov 26, 2026
 *      Author: alice vo
 */

#ifndef INC_MOTORS_H_
#define INC_MOTORS_H_

#include <stdbool.h>
#include <stdint.h>

#define MOTOR_MIN_PULSE 1100
#define MOTOR_MAX_PULSE 1900
#define MOTOR_NEUTRAL_PWM 1500

#define MOTOR_COUNT          8
#define MOTOR_PAYLOAD_LENGTH (MOTOR_COUNT * 2)

/**
 * @brief Initializes all motor PWM outputs to neutral.
 *
 * Configures each motor output to a neutral pulse width of 1500
 * microseconds and starts PWM generation on all motor channels.
 * The timer initialization functions must be called before this
 * function.
 */
void motor_init(void);

/**
 * @brief Updates the PWM command for all motors.
 *
 * @param motor_vals Pointer to an array containing 8 motor
 *                   PWM values, ordered from motor 0 through motor 7.
 *
 * @return 0 if the motor outputs were updated successfully.
 * @return -1 if motor_vals is NULL or a motor value is invalid.
 */
int update_motors(uint16_t* motor_vals);


/**
 * @brief Updates motors to neutral PWM value and sets motors_killed to 1
 *
 * @note motors_killed: 0, motors are on
 * 		 motors_killed: 1, motors are off
 */
void motor_kill(void);

/**
 * @brief updates motors_killed to 0
 */
void motor_release(void);

/**
 * @brief return motor killed state
 */
bool motor_is_killed(void);

#endif /* INC_MOTORS_H_ */
