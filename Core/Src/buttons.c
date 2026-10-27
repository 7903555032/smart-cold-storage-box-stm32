/*
 * buttons.c
 *
 *  Created on: 27-Oct-2026
 *      Author: BIT
 */
#include "buttons.h"

static GPIO_TypeDef *const btn_port[BUTTON_COUNT] = {
    BTN_TEMP_GPIO_Port, BTN_PLUS_GPIO_Port, BTN_MINUS_GPIO_Port,
    BTN_SET_GPIO_Port,  BTN_TIME_GPIO_Port, BTN_RESET_GPIO_Port
};
static const uint16_t btn_pin[BUTTON_COUNT] = {
    BTN_TEMP_Pin, BTN_PLUS_Pin, BTN_MINUS_Pin,
    BTN_SET_Pin,  BTN_TIME_Pin, BTN_RESET_Pin
};

static uint8_t          history[BUTTON_COUNT];     /* last 8 samples, 1 = pressed */
static uint8_t          is_down[BUTTON_COUNT];
static volatile uint8_t press_event[BUTTON_COUNT]; /* shared with the main loop */
static uint8_t          tick_count;

static void Buttons_Scan(void)
{
    for (uint8_t i = 0; i < BUTTON_COUNT; i++)
    {
        /* buttons are wired to GND, so pressed = pin reads LOW */
        uint8_t raw = (HAL_GPIO_ReadPin(btn_port[i], btn_pin[i]) == GPIO_PIN_RESET) ? 1U : 0U;
        history[i] = (uint8_t)((history[i] << 1) | raw);

        if ((history[i] & 0x0F) == 0x0F)           /* 4 samples in a row pressed */
        {
            if (!is_down[i]) { is_down[i] = 1U; press_event[i] = 1U; }
        }
        else if ((history[i] & 0x0F) == 0x00)      /* 4 samples in a row released */
        {
            is_down[i] = 0U;
        }
    }
}

void Buttons_Tick1ms(void)
{
    if (++tick_count >= 5U)       /* scan every 5 ms */
    {
        tick_count = 0U;
        Buttons_Scan();
    }
}

uint8_t Buttons_WasPressed(button_id_t id)
{
    if (press_event[id]) { press_event[id] = 0U; return 1U; }
    return 0U;
}


