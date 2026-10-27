/*
 * leds.c
 *
 *  Created on: 28-Oct-2026
 *      Author: BIT
 */

#include "leds.h"

/* Common-anode LED: a LOW pin turns that color ON */
static void set_rgb(uint8_t r, uint8_t g, uint8_t b)
{
    HAL_GPIO_WritePin(LED_MODE_R_GPIO_Port, LED_MODE_R_Pin, r ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED_MODE_G_GPIO_Port, LED_MODE_G_Pin, g ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED_MODE_B_GPIO_Port, LED_MODE_B_Pin, b ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

void Leds_SetMode(mode_led_t color)
{
    switch (color)
    {
    case MODE_LED_GREEN: set_rgb(0, 1, 0); break;
    case MODE_LED_BLUE:  set_rgb(0, 0, 1); break;
    case MODE_LED_RED:   set_rgb(1, 0, 0); break;
    default:             set_rgb(0, 0, 0); break;
    }
}


