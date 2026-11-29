/*
 * actuators.h
 *
 *  Created on: Nov 26, 2026
 *      Author: alice vo
 */

#ifndef INC_ACTUATORS_H_
#define INC_ACTUATORS_H_

#include <stdint.h>

/*
 * PWM macros in microseconds
 * TO DO: configure pwm channels
 */

#define DROPPER_MIN_PWM 	900
#define DROPPER_NEUTRAL_PWM 1500
#define DROPPER_MAX_PWM 	2100

#define TORPEDO_MIN_PWM 	900
#define TORPEDO_ARMED_PWM	1500
#define TORPEDO_MAX_PWM		2100

#define GRABBER_MIN_PWM 	1100
#define GRABBER_NEUTRAL_PWM 1500
#define GRABBER_MAX_PWM 	1900

#define ACTUATOR_MIN_PWM 	1100
#define ACTUATOR_NEUTRAL_PWM 1500
#define ACTUATOR_MAX_PWM 	1900

/**
 * @brief Initializes all actuator PWM outputs.
 *
 * Sets the actuators to their default safe positions and starts PWM
 * generation for the configured actuator timer channels.
 *
 * Timer initialization functions must be called before this function.
 */
void actuators_init(void);

/**
 * @brief Sets the dropper PWM pulse width.
 *
 * @param pulse_width PWM pulse width in timer ticks, corresponding to
 *                    the configured actuator time base.
 */
void dropper_set_pwm(uint16_t pulse_width);

/**
 * @brief Sets the grabber PWM pulse width.
 *
 * @param pulse_width PWM pulse width in timer ticks, corresponding to
 *                    the configured actuator time base.
 */
void grabber_set_pwm(uint16_t pulse_width);

/**
 * @brief Sets the torpedo PWM pulse width.
 *
 * @param pulse_width PWM pulse width in timer ticks, corresponding to
 *                    the configured actuator time base.
 */
void torpedo_set_pwm(uint16_t pulse_width);

/**
 * @brief Sets the first servo PWM pulse width.
 *
 * @param pulse_width PWM pulse width in timer ticks, corresponding to
 *                    the configured servo time base.
 */
void servo1_set_pwm(uint16_t pulse_width);

/**
 * @brief Sets the second servo PWM pulse width.
 *
 * @param pulse_width PWM pulse width in timer ticks, corresponding to
 *                    the configured servo time base.
 */
void servo2_set_pwm(uint16_t pulse_width);

#endif /* INC_ACTUATORS_H_ */
