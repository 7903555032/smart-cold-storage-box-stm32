/*
 * leds.h
 *
 *  Created on: 28-Oct-2026
 *      Author: BIT
 */

#ifndef LEDS_H
#define LEDS_H

#include "main.h"

typedef enum {
    MODE_LED_OFF = 0,
    MODE_LED_GREEN,
    MODE_LED_BLUE,
    MODE_LED_RED
} mode_led_t;

void Leds_SetMode(mode_led_t color);

#endif/* INC_LEDS_H_ */
