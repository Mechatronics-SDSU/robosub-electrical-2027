/*
 * i2c_protocol.c
 *
 *  Created on: Dec 24, 2026
 *      Author: david
 */


#include "i2c_protocol.h"
#include "dma_led.h"

void SLED_I2C_Process(I2C_HandleTypeDef *hi2c)
{
    uint8_t command;

    if (HAL_I2C_Slave_Receive(hi2c, &command, 1, 10) != HAL_OK)
    {
        return;
    }

    switch (command)
    {
        case SLED_CMD_OFF:
            DMA_LED_SetColor(LED_OFF);
            break;

        case SLED_CMD_RED:
            DMA_LED_SetColor(LED_RED);
            break;

        case SLED_CMD_GREEN:
            DMA_LED_SetColor(LED_GREEN);
            break;

        case SLED_CMD_BLUE:
            DMA_LED_SetColor(LED_BLUE);
            break;

        default:
            return;
        case SLED_CMD_YELLOW:
            DMA_LED_SetColor(LED_YELLOW);
            break;

        case SLED_CMD_CYAN:
            DMA_LED_SetColor(LED_CYAN);
            break;

        case SLED_CMD_MAGENTA:
            DMA_LED_SetColor(LED_MAGENTA);
            break;

        case SLED_CMD_WHITE:
            DMA_LED_SetColor(LED_WHITE);
            break;
    }

    DMA_LED_Show();
}
