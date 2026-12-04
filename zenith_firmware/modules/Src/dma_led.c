/*
 * dma_led.c
 *
 *  Created on: Nov 29, 2026
 *      Author: SCHMAVID
 */
#include "dma_led.h"
#include "tim.h"

#define WS2812_BITS_PER_LED 24
#define WS2812_RESET_SLOTS  64

#define DMA_LED_BUFFER_SIZE \
    ((DMA_LED_COUNT * WS2812_BITS_PER_LED) + WS2812_RESET_SLOTS)

const LED_Color LED_RED   = {255, 0, 0};
const LED_Color LED_GREEN = {0, 255, 0};
const LED_Color LED_BLUE  = {0, 0, 255};
const LED_Color LED_OFF   = {0, 0, 0};

static LED_Color led_data[DMA_LED_COUNT];

static uint32_t dma_buffer[DMA_LED_BUFFER_SIZE];

static uint32_t duty_zero;
static uint32_t duty_one;

HAL_StatusTypeDef DMA_LED_Init(void)
{
    DMA_LED_Clear();

    uint32_t timer_period =
        __HAL_TIM_GET_AUTORELOAD(&htim20) + 1;

    duty_zero = (timer_period * 33) / 100;
    duty_one  = (timer_period * 66) / 100;

    return HAL_OK;
}

void DMA_LED_SetPixel(uint8_t index, LED_Color color)
{
    if (index >= DMA_LED_COUNT)
    {
        return;
    }

    led_data[index] = color;
}

void DMA_LED_SetAll(LED_Color color)
{
    for (uint8_t i = 0; i < DMA_LED_COUNT; i++)
    {
        led_data[i] = color;
    }

    DMA_LED_Show();
}

void DMA_LED_Clear(void)
{
    for (uint8_t i = 0; i < DMA_LED_COUNT; i++)
    {
        led_data[i] = LED_OFF;
    }
}

HAL_StatusTypeDef DMA_LED_Show(void)
{
    uint32_t buffer_index = 0;

    for (uint8_t led = 0; led < DMA_LED_COUNT; led++)
    {
        uint8_t grb[3] =
        {
            led_data[led].green,
            led_data[led].red,
            led_data[led].blue
        };

        for (uint8_t color = 0; color < 3; color++)
        {
            for (int8_t bit = 7; bit >= 0; bit--)
            {
                if ((grb[color] >> bit) & 1)
                {
                    dma_buffer[buffer_index] = duty_one;
                }
                else
                {
                    dma_buffer[buffer_index] = duty_zero;
                }

                buffer_index++;
            }
        }
    }

    for (uint8_t i = 0; i < WS2812_RESET_SLOTS; i++)
    {
        dma_buffer[buffer_index] = 0;
        buffer_index++;
    }

    return HAL_TIM_PWM_Start_DMA(
        &htim20,
        TIM_CHANNEL_2,
        dma_buffer,
        DMA_LED_BUFFER_SIZE
    );
}

void DMA_LED_Red(void)
{
    DMA_LED_SetAll(LED_RED);
}

void DMA_LED_Green(void)
{
    DMA_LED_SetAll(LED_GREEN);
}

void DMA_LED_Blue(void)
{
    DMA_LED_SetAll(LED_BLUE);
}

void DMA_LED_Off(void)
{
    DMA_LED_SetAll(LED_OFF);
}

void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM20)
    {
        HAL_TIM_PWM_Stop_DMA(
            &htim20,
            TIM_CHANNEL_2
        );
    }
}

/*
 * DMA_LED.C CHEAT SHEET
 *
 * PURPOSE:
 * Controls WS2812B LEDs using timer PWM and DMA.
 *
 * DMA_LED_Init():
 * - Clears the LED color data.
 * - Reads the timer period.
 * - Calculates PWM duty cycles for a 0 bit and a 1 bit.
 *
 * DMA_LED_SetPixel():
 * - Selects one LED.
 * - Stores its red, green, and blue values.
 * - Saves them internally in GRB order.
 *
 * DMA_LED_Clear():
 * - Sets every LED color to zero.
 * - Turns the LEDs off when DMA_LED_Show() is called.
 *
 * DMA_LED_Show():
 * - Converts each color into 24 bits.
 * - Uses 8 bits for green, 8 for red, and 8 for blue.
 * - Converts each bit into a PWM duty cycle.
 * - Adds zero-duty entries for the reset period.
 * - Starts the DMA transfer through TIM20 channel 2.
 *
 * HAL_TIM_PWM_PulseFinishedCallback():
 * - Runs when the DMA transmission finishes.
 * - Stops the PWM DMA transfer.
 *
 * IMPORTANT VARIABLES:
 *
 * led_data[]:
 * Stores the color values for each LED.
 *
 * dma_buffer[]:
 * Stores the PWM values sent to the WS2812B.
 *
 * duty_zero:
 * PWM value used to transmit a 0 bit.
 *
 * duty_one:
 * PWM value used to transmit a 1 bit.
 *
 * DMA_LED_COUNT:
 * Number of LEDs in the daisy chain.
 *
 * OVERALL FLOW:
 *
 * Set colors
 *
 * Convert colors into GRB bits
 *
 * Convert bits into PWM values
 *
 * Store PWM values in DMA buffer
 *
 * Send buffer through TIM20 PWM
 *
 * WS2812B LEDs display the colors
 */
