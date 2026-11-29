/*
 * command.h
 *
 * determines what the command means and calls the correct subsystem
 *
 *  Created on: Nov 26, 2026
 *      Author: alice vo
 */

#ifndef INC_COMMAND_H_
#define INC_COMMAND_H_

#include <stdint.h>

/**
 * @brief Handles a received TLV command packet.
 *
 * Determines the command type and dispatches the packet to the
 * appropriate subsystem. Motor packets are decoded and passed to the
 * motor-control module, while kill, power, servo, dropper, and torpedo
 * commands are handled by their respective modules.
 *
 * The packet must use the following format:
 *
 *     [START] [TYPE] [LENGTH] [PAYLOAD...]
 *
 * @param packet        Pointer to the complete received TLV packet.
 * @param packet_length Total packet length in bytes.
 *
 * @return 0 if the packet was valid and the command was handled.
 * @return -1 if the packet is NULL, too short, invalid, has an
 *              unsupported type, or contains an invalid payload length.
 */
int handle_packet(const uint8_t *packet, uint16_t packet_length);

#endif /* INC_COMMAND_H_ */
