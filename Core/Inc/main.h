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
#include "stm32f4xx_hal.h"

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
#define BTN_TEMP_Pin GPIO_PIN_0
#define BTN_TEMP_GPIO_Port GPIOC
#define BTN_PLUS_Pin GPIO_PIN_1
#define BTN_PLUS_GPIO_Port GPIOC
#define BTN_MINUS_Pin GPIO_PIN_2
#define BTN_MINUS_GPIO_Port GPIOC
#define BTN_SET_Pin GPIO_PIN_3
#define BTN_SET_GPIO_Port GPIOC
#define NTC_HOT_Pin GPIO_PIN_0
#define NTC_HOT_GPIO_Port GPIOA
#define NTC_COLD_Pin GPIO_PIN_1
#define NTC_COLD_GPIO_Port GPIOA
#define VBAT_SENSE_Pin GPIO_PIN_4
#define VBAT_SENSE_GPIO_Port GPIOA
#define BTN_TIME_Pin GPIO_PIN_4
#define BTN_TIME_GPIO_Port GPIOC
#define BTN_RESET_Pin GPIO_PIN_5
#define BTN_RESET_GPIO_Port GPIOC
#define FAN_HOT_EN_Pin GPIO_PIN_0
#define FAN_HOT_EN_GPIO_Port GPIOB
#define FAN_COLD_EN_Pin GPIO_PIN_1
#define FAN_COLD_EN_GPIO_Port GPIOB
#define BUZZER_Pin GPIO_PIN_12
#define BUZZER_GPIO_Port GPIOB
#define LED_MODE_R_Pin GPIO_PIN_13
#define LED_MODE_R_GPIO_Port GPIOB
#define LED_MODE_G_Pin GPIO_PIN_14
#define LED_MODE_G_GPIO_Port GPIOB
#define LED_MODE_B_Pin GPIO_PIN_15
#define LED_MODE_B_GPIO_Port GPIOB
#define LED_BAT_R_Pin GPIO_PIN_6
#define LED_BAT_R_GPIO_Port GPIOC
#define LED_BAT_G_Pin GPIO_PIN_7
#define LED_BAT_G_GPIO_Port GPIOC
#define LED_BAT_B_Pin GPIO_PIN_8
#define LED_BAT_B_GPIO_Port GPIOC
#define PELTIER_GATE_Pin GPIO_PIN_8
#define PELTIER_GATE_GPIO_Port GPIOA
#define ADXL_INT1_Pin GPIO_PIN_10
#define ADXL_INT1_GPIO_Port GPIOA
#define ADXL_INT1_EXTI_IRQn EXTI15_10_IRQn

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
