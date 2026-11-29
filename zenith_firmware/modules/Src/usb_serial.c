/*
 * usb_serial.c
 *
 * handles receiving UART data
 *
 *  Created on: Nov 26, 2026
 *      Author: alice vo
 */

#include "usb_serial.h"
#include "tlv.h"
#include "usart.h"

int receive_packet(UART_HandleTypeDef *huart,
                   uint8_t *buffer,
                   uint16_t buffer_size,
                   uint32_t timeout)
{
    HAL_StatusTypeDef status;

    if (huart == NULL || buffer == NULL || buffer_size < 3) {
        return -1;
    }

    // receive start byte, type, and length
    status = HAL_UART_Receive(huart, buffer, 3, timeout);

    if (status != HAL_OK) {
        return -1;
    }

    if (buffer[0] != TLV_START_BYTE) {
        return -1;
    }

    uint8_t payload_length = buffer[2];

    // prevent writing past the receive buffer
    if ((uint16_t)(3 + payload_length) > buffer_size) {
        return -1;
    }

    // receive the payload if payload exists
    if(payload_length > 0) {
		status = HAL_UART_Receive(
			huart,
			&buffer[3],
			payload_length,
			timeout
		);

		if (status != HAL_OK) {
			return -1;
		}
    }

    // return the total packet length
    return (int)(3 + payload_length);
}

int transmit_packet(uint8_t* data) {
	if (data == NULL) {
		return -1;
	}

	// send 2 bytes
	HAL_StatusTypeDef status = HAL_UART_Transmit(
	    &huart1,
	    data,
	    2,
	    100
	);

	if (status != HAL_OK) {
	    return -1;
	}

	return 0;
}
