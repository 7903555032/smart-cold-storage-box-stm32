/*
 * app.c
 *
 *  Created on: 28-Oct-2026
 *      Author: BIT
 */
#include "app.h"
#include "buttons.h"
#include <stdio.h>
#include "safety.h"

app_state_t app_state     = STATE_DEFAULT;
float       target_temp_c = 5.0f;
uint16_t    duration_min  = 15U;

static uint32_t timer_deadline_ms;
static float    edit_temp_c;
static uint16_t edit_duration_min;

static const char *const state_names[] =
    {"DEFAULT", "SET_TEMP", "SET_TIME", "TEMP_MAINTAIN", "TIMER", "FAULT"};

static void goto_state(app_state_t next)
{
    printf("STATE %s -> %s\r\n", state_names[app_state], state_names[next]);
    app_state = next;
}

void App_Init(void)
{
    app_state = STATE_DEFAULT;
}

uint8_t App_Update(void)
{
    uint8_t changed = 0;

    /* RESET: restart the whole system from any state */
    if (Buttons_WasPressed(BUTTON_RESET))
    {
        printf("RESET pressed: restarting system\r\n");
        NVIC_SystemReset();            /* never returns */
    }

    /* Read every event each pass so stale presses never pile up */
    uint8_t temp_b  = Buttons_WasPressed(BUTTON_TEMP);
    uint8_t plus_b  = Buttons_WasPressed(BUTTON_PLUS);
    uint8_t minus_b = Buttons_WasPressed(BUTTON_MINUS);
    uint8_t set_b   = Buttons_WasPressed(BUTTON_SET);
    uint8_t time_b  = Buttons_WasPressed(BUTTON_TIME);

    switch (app_state)
    {
    case STATE_DEFAULT:
        if (temp_b)
        {
            edit_temp_c = target_temp_c;
            goto_state(STATE_SET_TEMP);
            changed = 1;
        }
        else if (time_b)
        {
            edit_duration_min = duration_min;
            goto_state(STATE_SET_TIME);
            changed = 1;
        }
        break;

    case STATE_SET_TEMP:
        if (plus_b && edit_temp_c < TARGET_MAX_C)
        {
            edit_temp_c += TARGET_STEP_C;
            changed = 1;
        }
        if (minus_b && edit_temp_c > TARGET_MIN_C)
        {
            edit_temp_c -= TARGET_STEP_C;
            changed = 1;
        }
        if (set_b)
        {
            target_temp_c = edit_temp_c;
            goto_state(STATE_TEMP_MAINTAIN);
            changed = 1;
        }
        break;

    case STATE_SET_TIME:
        if (plus_b && edit_duration_min < DURATION_MAX_MIN)
        {
            edit_duration_min++;
            changed = 1;
        }
        if (minus_b && edit_duration_min > DURATION_MIN_MIN)
        {
            edit_duration_min--;
            changed = 1;
        }
        if (set_b)
        {
            duration_min      = edit_duration_min;
            timer_deadline_ms = HAL_GetTick() + (uint32_t)duration_min * 60000UL;
            goto_state(STATE_TIMER);
            changed = 1;
        }
        break;

    case STATE_TEMP_MAINTAIN:
        break;                          /* only RESET works here */

    case STATE_TIMER:
        if ((int32_t)(HAL_GetTick() - timer_deadline_ms) >= 0)
        {
            goto_state(STATE_DEFAULT);
            changed = 1;
        }
        break;

    default:
        break;
    }

    return changed;
}

void App_GetStatusLine(char *buf, size_t len)
{
    switch (app_state)
    {
    case STATE_TEMP_MAINTAIN:
        snprintf(buf, len, "TEMP MODE %.1fC", target_temp_c);
        break;

    case STATE_TIMER:
    {
        int32_t left_ms = (int32_t)(timer_deadline_ms - HAL_GetTick());
        if (left_ms < 0) { left_ms = 0; }
        uint32_t left_s = (uint32_t)left_ms / 1000UL;
        snprintf(buf, len, "TIMER %02lu:%02lu",
                 (unsigned long)(left_s / 60UL), (unsigned long)(left_s % 60UL));
        break;
    }

    case STATE_FAULT:
        snprintf(buf, len, "FAULT %s", Safety_FaultText());
        break;

    default:
        snprintf(buf, len, "DEFAULT MODE");
        break;
    }
}

uint8_t App_InEditScreen(void)
{
    return (app_state == STATE_SET_TEMP || app_state == STATE_SET_TIME) ? 1U : 0U;
}

void App_GetEditText(char *title, size_t tlen, char *value, size_t vlen)
{
    if (app_state == STATE_SET_TEMP)
    {
        snprintf(title, tlen, "SET TARGET TEMP");
        snprintf(value, vlen, "%.1f C", edit_temp_c);
    }
    else
    {
        snprintf(title, tlen, "SET TIMER");
        snprintf(value, vlen, "%u min", (unsigned int)edit_duration_min);
    }
}

void App_EnterFault(void)
{
    if (app_state != STATE_FAULT)
    {
        goto_state(STATE_FAULT);
    }
}


