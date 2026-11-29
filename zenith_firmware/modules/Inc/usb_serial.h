/*
 * usb_serial.h
 *
 *  Created on: Nov 25, 2026
 *      Author: alice vo
 */

#ifndef INC_USB_SERIAL_H_
#define INC_USB_SERIAL_H_

#include "stm32g4xx_hal.h"
#include <stdint.h>

/**
 * @brief Receives one variable-length TLV packet over UART.
 *
 * The function first receives the three-byte TLV header:
 *
 *     [START] [TYPE] [LENGTH]
 *
 * It then uses the length field to receive the payload bytes. The
 * complete packet is stored in @p buffer.
 *
 * This is a blocking function. It returns when the complete packet is
 * received or when the specified timeout expires.
 *
 * @param huart       Pointer to the UART peripheral handle.
 * @param buffer      Destination buffer for the received packet.
 * @param buffer_size Total capacity of @p buffer in bytes.
 *                    This must be large enough for the header and
 *                    maximum expected payload.
 * @param timeout     Maximum wait time for each UART reception,
 *                    specified in milliseconds.
 *
 * @return The total packet length in bytes if reception succeeds.
 * @return -1 if an argument is NULL, the start byte is invalid, the
 *           packet exceeds the buffer capacity, or UART reception fails.
 */
int receive_packet(UART_HandleTypeDef *huart,
                   uint8_t *buffer,
                   uint16_t buffer_size,
                   uint32_t timeout);


/**
 * @brief Transmits a two-byte packet to the orin
 *
 * This function performs a blocking UART transmission. The caller must
 * provide a valid buffer containing at least two bytes. The input buffer
 * is not modified.
 *
 * @param data Pointer to the two-byte transmission buffer.
 *
 * @return 0 if the two bytes were transmitted successfully.
 * @return -1 if data is NULL or the UART transmission fails.
 */
int transmit_packet(uint8_t* data);

#endif /* INC_USB_SERIAL_H_ */
