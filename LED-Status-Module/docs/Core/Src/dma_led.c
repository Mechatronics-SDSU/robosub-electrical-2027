/*
 * dma_led.c
 *
 *  Created on: Dec 24, 2026
 *      Author: david
 */


#include "dma_led.h"

#define WS2812_BITS_PER_LED   24
#define WS2812_RESET_SLOTS    50
#define WS2812_BUFFER_LENGTH  (WS2812_BITS_PER_LED + WS2812_RESET_SLOTS)

#define WS2812_LOGIC_0        25
#define WS2812_LOGIC_1        50

static TIM_HandleTypeDef *led_timer;
static uint32_t led_pwm_buffer[WS2812_BUFFER_LENGTH];
static LED_Color current_color;
static volatile uint8_t led_busy = 0;

const LED_Color LED_OFF   = {0,   0,   0};
const LED_Color LED_RED   = {255, 0,   0};
const LED_Color LED_GREEN = {0,   255, 0};
const LED_Color LED_BLUE  = {0,   0,   255};
const LED_Color LED_YELLOW  = {255, 255, 0};
const LED_Color LED_CYAN    = {0, 255, 255};
const LED_Color LED_MAGENTA = {255, 0, 255};
const LED_Color LED_WHITE   = {255, 255, 255};

static void DMA_LED_EncodeColor(LED_Color color)
{
    uint32_t index = 0;

    /*
     * WS2812B expects color order:
     * Green, Red, Blue
     */
    uint8_t color_bytes[3] =
    {
        color.green,
        color.red,
        color.blue
    };

    for (uint32_t byte = 0; byte < 3; byte++)
    {
        for (int bit = 7; bit >= 0; bit--)
        {
            if (color_bytes[byte] & (1 << bit))
            {
                led_pwm_buffer[index++] = WS2812_LOGIC_1;
            }
            else
            {
                led_pwm_buffer[index++] = WS2812_LOGIC_0;
            }
        }
    }

    /*
     * Keep the data line low after the 24 data bits.
     * This provides the WS2812B reset/latch time.
     */
    while (index < WS2812_BUFFER_LENGTH)
    {
        led_pwm_buffer[index++] = 0;
    }
}

void DMA_LED_Init(TIM_HandleTypeDef *timer)
{
    led_timer = timer;
    current_color = LED_OFF;

    DMA_LED_EncodeColor(current_color);
}

void DMA_LED_SetColor(LED_Color color)
{
    current_color = color;
    DMA_LED_EncodeColor(current_color);
}

void DMA_LED_SetRGB(uint8_t red, uint8_t green, uint8_t blue)
{
    LED_Color color =
    {
        .red = red,
        .green = green,
        .blue = blue
    };

    DMA_LED_SetColor(color);
}

void DMA_LED_Show(void)
{
    if (led_timer == NULL || led_busy)
    {
        return;
    }

    led_busy = 1;

    HAL_TIM_PWM_Start_DMA(
        led_timer,
        TIM_CHANNEL_1,
        led_pwm_buffer,
        WS2812_BUFFER_LENGTH
    );
}

void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
    if (htim == led_timer)
    {
        HAL_TIM_PWM_Stop_DMA(
            led_timer,
            TIM_CHANNEL_1
        );

        led_busy = 0;
    }
}
