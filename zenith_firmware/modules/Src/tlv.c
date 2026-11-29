/*
 * tlv.c
 *
 *  Created on: Nov 26, 2026
 *      Author: avo45
 */

#include <stddef.h>
#include <stdint.h>

#include "tlv.h"
#include "motors.h"

int read_tlv(const uint8_t *blob, uint16_t *data) {

	// read blob and verify start byte
	if (blob == NULL || blob[0] != 0xAA) {
		return -1;
	}

	uint8_t length = 0;

	// retrieve length bytes
	length = blob[2];

	// retrieve data based on length value
	if (length == 1) {
	        *data = blob[3];
	    }
	else if (length == 2) {
	    // big endian interpretation: 05 DC -> 0x05DC
	        *data = ((uint16_t)blob[3] << 8) | blob[4];
	    }
	else {
	        return -1;
	    }

	return 0;
	// TO DO: implement crc checksum
}

int read_motor_tlv(const uint8_t *blob, uint16_t *motor_values)
{
    if (blob == NULL || motor_values == NULL) {
        return -1;
    }

    if (blob[0] != TLV_START_BYTE ||
        blob[1] != SET_ALL_MOTORS ||
        blob[2] != MOTOR_PAYLOAD_LENGTH) {
        return -1;
    }

    for (uint8_t i = 0; i < MOTOR_COUNT; i++) {
        motor_values[i] =
            ((uint16_t)blob[3 + (i * 2)] << 8) |
            (uint16_t)blob[4 + (i * 2)];
    }
    return 0;
}
