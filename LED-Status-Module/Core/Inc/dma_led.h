/*
 * dma_led.h
 *
 *  Created on: Dec 24, 2026
 *      Author: david
 */

#ifndef INC_DMA_LED_H_
#define INC_DMA_LED_H_



#endif /* INC_DMA_LED_H_ */


#ifndef DMA_LED_H
#define DMA_LED_H

#include "main.h"
#include <stdint.h>

#define LED_COUNT 1

typedef struct
{
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} LED_Color;

extern const LED_Color LED_OFF;
extern const LED_Color LED_RED;
extern const LED_Color LED_GREEN;
extern const LED_Color LED_BLUE;
extern const LED_Color LED_YELLOW;
extern const LED_Color LED_CYAN;
extern const LED_Color LED_MAGENTA;
extern const LED_Color LED_WHITE;

void DMA_LED_Init(TIM_HandleTypeDef *timer);
void DMA_LED_SetColor(LED_Color color);
void DMA_LED_SetRGB(uint8_t red, uint8_t green, uint8_t blue);
void DMA_LED_Show(void);
void DMA_LED_Off(void);
void DMA_LED_Red(void);
void DMA_LED_Green(void);
void DMA_LED_Blue(void);
void DMA_LED_Yellow(void);
void DMA_LED_Cyan(void);
void DMA_LED_Magenta(void);
void DMA_LED_White(void);

#endif
