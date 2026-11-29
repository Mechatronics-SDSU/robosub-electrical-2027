/*
 * command.c
 *
 *  Created on: Nov 26, 2026
 *      Author: alice vo
 */

#include <stdbool.h>
#include <stddef.h>

#include "command.h"
#include "motors.h"
#include "tlv.h"
#include "actuators.h"
#include "battery.h"
#include "gpio.h"
#include "usb_serial.h"

static bool power_state = false;

int handle_packet(const uint8_t *packet,
                     uint16_t packet_length)
{
    if (packet == NULL || packet_length < 3) {
        return -1;
    }

    uint16_t data;

    switch (packet[1]) {
		case SET_ALL_MOTORS:
		{
			uint16_t motor_values[MOTOR_COUNT];

			if (packet_length != 3 + MOTOR_PAYLOAD_LENGTH) {
				return -1;
			}

			if (read_motor_tlv(packet, motor_values) != 0) {
				return -1;
			}

			return update_motors(motor_values);
		}

		case GET_BATTERY:
		{
			if (read_tlv(packet, &data) != 0) {
				return -1;
			}
			uint16_t voltage_mv = (uint16_t)(get_battery_voltage() * 1000.0f);

			uint8_t voltage_data[2] = {
			    (uint8_t)(voltage_mv >> 8),       // high byte
			    (uint8_t)(voltage_mv & 0xFF)      // low byte
			};

			// send vbat value in mv back to orin
			if (transmit_packet(voltage_data) != 0) {
				return -1;
			}
			return 0;
		}

		case GET_BAR02:
		{
			if (read_tlv(packet, &data) != 0) {
				return -1;
			}
			/* need to implement get_bar02()
			uint8_t bar02_data = get_bar02();

			// send bar02 data back to orin
			if(transmit_packet(bar02_data) != 0) {
				return -1;
			}
			*/
			return 0;
		}

		case KILL_STATE:
		{
			if (read_tlv(packet, &data) != 0) {
				return -1;
			}

			if (data) {
				motor_kill();
			} else {
				motor_release();
			}

			return 0;
		}

		case POWER_OFF_STATE:
			if (read_tlv(packet, &data) != 0) {
				return -1;
			}

			if (data) {
				motor_kill(); // ESC_KILL high
				HAL_GPIO_WritePin(GPIOE, GPIO_PIN_15, GPIO_PIN_SET); // DVL_EN high
			} else {
				motor_release(); // ESC KILL low
				HAL_GPIO_WritePin(GPIOE, GPIO_PIN_15, GPIO_PIN_RESET); // DVL_EN low
			}
			return 0;

		case SERVO1:
			if (read_tlv(packet, &data) != 0) {
				return -1;
			}
			servo1_set_pwm(data);
			return 0;

		case SERVO2:
			if (read_tlv(packet, &data) != 0) {
				return -1;
			}
			servo2_set_pwm(data);
			return 0;

		case DROPPER:
			if (read_tlv(packet, &data) != 0) {
				return -1;
			}
			dropper_set_pwm(data);
			return 0;

		case TORPEDO:
			if (read_tlv(packet, &data) != 0) {
				return -1;
			}
			torpedo_set_pwm(data);
			return 0;

		default:
			// Unknown TLV type
			return -1;
	}
}
