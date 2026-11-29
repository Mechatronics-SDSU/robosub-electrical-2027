/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32g4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define DEBUG_LED_Pin GPIO_PIN_13
#define DEBUG_LED_GPIO_Port GPIOC
#define WS2812_LED_Pin GPIO_PIN_2
#define WS2812_LED_GPIO_Port GPIOC
#define ESC5_TIM3_CH1_Pin GPIO_PIN_6
#define ESC5_TIM3_CH1_GPIO_Port GPIOA
#define ESC6_TIM3_CH2_Pin GPIO_PIN_7
#define ESC6_TIM3_CH2_GPIO_Port GPIOA
#define ESC7_TIM3_CH3_Pin GPIO_PIN_0
#define ESC7_TIM3_CH3_GPIO_Port GPIOB
#define ESC8_TIM3_CH4_Pin GPIO_PIN_1
#define ESC8_TIM3_CH4_GPIO_Port GPIOB
#define ESC_KILL_Pin GPIO_PIN_14
#define ESC_KILL_GPIO_Port GPIOE
#define DVL_EN_Pin GPIO_PIN_15
#define DVL_EN_GPIO_Port GPIOE
#define COMP_OUTPUT_Pin GPIO_PIN_12
#define COMP_OUTPUT_GPIO_Port GPIOB
#define ESC4_TIM4_CH1_Pin GPIO_PIN_6
#define ESC4_TIM4_CH1_GPIO_Port GPIOB
#define ESC3_TIM4_CH2_Pin GPIO_PIN_7
#define ESC3_TIM4_CH2_GPIO_Port GPIOB
#define ESC2_TIM4_CH3_Pin GPIO_PIN_8
#define ESC2_TIM4_CH3_GPIO_Port GPIOB
#define ESC1_TIM4_CH4_Pin GPIO_PIN_9
#define ESC1_TIM4_CH4_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
