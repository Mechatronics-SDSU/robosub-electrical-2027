/*
 * i2c_protocol.h
 *
 *  Created on: Dec 24, 2026
 *      Author: david
 */


#ifndef I2C_PROTOCOL_H
#define I2C_PROTOCOL_H

#include "main.h"

#define SLED_CMD_OFF    0x00
#define SLED_CMD_RED    0x01
#define SLED_CMD_GREEN  0x02
#define SLED_CMD_BLUE   0x03
#define SLED_CMD_YELLOW   0x04
#define SLED_CMD_CYAN     0x05
#define SLED_CMD_MAGENTA  0x06
#define SLED_CMD_WHITE    0x07

void SLED_I2C_Process(I2C_HandleTypeDef *hi2c);

#endif
