/*
 * tlv.h
 *
 * handles TLV parsing and retrieving data from the blob
 *
 *  Created on: Nov 26, 2026
 *      Author: alice vo
 */

#ifndef INC_TLV_H_
#define INC_TLV_H_

#include <stdint.h>

#define TLV_START_BYTE       0xAA
#define TLV_HEADER_LENGTH    3
#define TLV_MAX_PACKET_SIZE  32

typedef enum {
    KILL_STATE      = 0x08,
    POWER_OFF_STATE = 0x09,
    SERVO1          = 0x0A,
    SERVO2          = 0x0B,
    DROPPER         = 0x0C,
    TORPEDO         = 0x0D,

    // commands
    SET_ALL_MOTORS  = 0x10,
	GET_BATTERY 	= 0x11,
	GET_BAR02		= 0x12
} TLV_ID;

/**
 * @brief Parses a fixed-length TLV packet.
 *
 * The expected packet format is:
 *
 *     [0xAA] [TYPE] [LENGTH] [DATA0] [DATA1]
 *
 * The first byte must be the start byte 0xAA. The type and length
 * fields are each one byte. The length field must be either 1 or 2,
 * indicating how many data bytes are valid.
 *
 * If length is 1, DATA0 is stored in @p data and DATA1 is ignored.
 * If length is 2, DATA0 and DATA1 are combined into a uint16_t using
 * little-endian byte order.
 *
 * The caller must provide a buffer containing at least five bytes.
 *
 * @param blob  Pointer to the received five-byte packet.
 * @param data  Output pointer where the decoded data value is stored.
 *
 * @return  0 if the packet is valid and parsed successfully.
 * @return -1 if an argument is NULL, the start byte is invalid, or
 *           the length field is not 1 or 2.
 */
int read_tlv(const uint8_t *blob,
             uint16_t *data);

/**
 * @brief Parses an all-motors TLV packet.
 *
 * The expected packet format is:
 *
 *     [0xAA] [TYPE] [LENGTH] [M0H] [M0L] ... [M7H] [M7L]
 *
 * The type must be TLV_SET_ALL_MOTORS and the length must be 16,
 * because each of the eight motor values occupies two bytes.
 * Motor values are encoded in big-endian byte order.
 *
 * The caller must ensure that the complete packet has been received
 * before calling this function.
 *
 * @param blob          Pointer to the received motor TLV packet.
 * @param motor_values  Output array for the eight decoded motor values.
 *                      The array must contain at least MOTOR_COUNT elements.
 *
 * @return  0 if the packet is valid and successfully parsed.
 * @return -1 if an argument is NULL, the start byte is invalid, the
 *           type is incorrect, or the payload length is invalid.
 */
int read_motor_tlv(const uint8_t *blob, uint16_t *motor_values);

#endif /* INC_TLV_H_ */
