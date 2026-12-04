/*
 * dma_led.h
 *
 *  Created on: Nov 29, 2026
 *      Author: SCHMAVID
 */
#ifndef DMA_LED_H
#define DMA_LED_H

#include "main.h"

#define DMA_LED_COUNT 3

typedef struct
{
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} LED_Color;

extern const LED_Color LED_RED;
extern const LED_Color LED_GREEN;
extern const LED_Color LED_BLUE;
extern const LED_Color LED_OFF;

HAL_StatusTypeDef DMA_LED_Init(void);

void DMA_LED_SetPixel(uint8_t index, LED_Color color);

void DMA_LED_SetAll(LED_Color color);

void DMA_LED_Clear(void);

HAL_StatusTypeDef DMA_LED_Show(void);

void DMA_LED_Red(void);
void DMA_LED_Green(void);
void DMA_LED_Blue(void);
void DMA_LED_Off(void);

#endif
