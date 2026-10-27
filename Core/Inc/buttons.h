/*
 * Buttons.h
 *
 *  Created on: 27-Oct-2026
 *      Author: BIT
 */

#ifndef BUTTONS_H
#define BUTTONS_H

#include "main.h"

typedef enum {
    BUTTON_TEMP = 0,
    BUTTON_PLUS,
    BUTTON_MINUS,
    BUTTON_SET,
    BUTTON_TIME,
    BUTTON_RESET,
    BUTTON_COUNT
} button_id_t;

void    Buttons_Tick1ms(void);               /* call from SysTick, every 1 ms */
uint8_t Buttons_WasPressed(button_id_t id);  /* 1 once per press, then clears */

#endif/* INC_BUTTONS_H_ */
