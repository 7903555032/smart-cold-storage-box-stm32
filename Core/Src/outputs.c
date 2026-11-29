/*
 * outputs.c
 *
 *  Created on: 28-Oct-2026
 *      Author: BIT
 */
#include "outputs.h"
#include <stdio.h>
#include "safety.h"

static uint8_t  mode_was_active;
static uint32_t mode_start_ms;
static uint8_t  cold_fan_done;       /* 1 = inner fan finished for this run */
static uint8_t  hot_fan_runon;
static uint32_t hot_fan_off_at_ms;

#define RELAY_MIN_ON_MS   60000UL
#define RELAY_MIN_OFF_MS  60000UL

static uint8_t  relay_state;        /* 1 = relay energized (Peltier powered) */
static uint32_t relay_changed_ms;
static uint8_t  relay_init_done;

/* Safety hook. The hot-side and cold-side NTC limits will go here (S11). */
//static uint8_t safety_allows_peltier(void)
//{
//    return 1U;
//}

static void write_out(GPIO_TypeDef *port, uint16_t pin, uint8_t on)
{
    HAL_GPIO_WritePin(port, pin, on ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void Outputs_Update(app_state_t state, uint8_t cooling_request,
                    float temp_c, float target_c)
{
    static uint8_t last_p = 0xFF, last_h = 0xFF, last_c = 0xFF;

    uint32_t now = HAL_GetTick();
    uint8_t mode_active = (state == STATE_TEMP_MAINTAIN || state == STATE_TIMER) ? 1U : 0U;

    if (mode_active && !mode_was_active)            /* a run starts */
    {
        mode_start_ms = now;
        cold_fan_done = 0U;
        hot_fan_runon = 0U;
    }
    else if (!mode_active && mode_was_active)       /* a run ends */
    {
        hot_fan_off_at_ms = now + HOT_FAN_RUNON_MS;
        hot_fan_runon = 1U;
    }
    mode_was_active = mode_active;

    /* Peltier */
    uint8_t peltier_on = 0U;
    if (state == STATE_TIMER)              { peltier_on = 1U; }
    else if (state == STATE_TEMP_MAINTAIN) { peltier_on = cooling_request; }
    if (!Safety_AllowsPeltier())         { peltier_on = 0U; }

    /* ---- Relay contact protection ---- */
    if (!relay_init_done)
    {
        relay_init_done  = 1U;
        relay_state      = 0U;
        relay_changed_ms = now - RELAY_MIN_OFF_MS;    /* allow the first start */
    }

    uint8_t  force_off = (!mode_active || state == STATE_FAULT || !Safety_AllowsPeltier()) ? 1U : 0U;
    uint32_t held_ms   = now - relay_changed_ms;

    if (peltier_on != relay_state)
    {
        if (peltier_on == 0U && (force_off || held_ms >= RELAY_MIN_ON_MS))
        {
            relay_state = 0U;
            relay_changed_ms = now;
        }
        else if (peltier_on == 1U && held_ms >= RELAY_MIN_OFF_MS)
        {
            relay_state = 1U;
            relay_changed_ms = now;
        }
    }
    peltier_on = relay_state;

    /* Inner fan: 5 min on, 2 min off, repeating, while a mode is running */
    uint8_t cold_on = 0U;
    if (mode_active)
    {
#if COLD_FAN_STOP_AT_TARGET
        if (state == STATE_TEMP_MAINTAIN && temp_c <= target_c)
        {
            cold_fan_done = 1U;      /* target reached once: stop for this run */
        }
#endif
        if (!cold_fan_done)
        {
            uint32_t phase = (uint32_t)(now - mode_start_ms) % (COLD_FAN_ON_MS + COLD_FAN_OFF_MS);
            cold_on = (phase < COLD_FAN_ON_MS) ? 1U : 0U;
        }
    }

    /* Hot-side fan: on for the whole run, then a short run-on */
    uint8_t hot_on = mode_active;
    if (hot_fan_runon)
    {
        if ((int32_t)(now - hot_fan_off_at_ms) >= 0) { hot_fan_runon = 0U; }
        else                                         { hot_on = 1U; }
    }
    if (state == STATE_FAULT) { hot_on = 1U; }

    write_out(PELTIER_GATE_GPIO_Port, PELTIER_GATE_Pin, peltier_on);
    write_out(FAN_HOT_EN_GPIO_Port,   FAN_HOT_EN_Pin,   hot_on);
    write_out(FAN_COLD_EN_GPIO_Port,  FAN_COLD_EN_Pin,  cold_on);

    if (peltier_on != last_p || hot_on != last_h || cold_on != last_c)
    {
        last_p = peltier_on; last_h = hot_on; last_c = cold_on;
        printf("OUT @%lu ms | Peltier %u | HotFan %u | ColdFan %u\r\n",
               (unsigned long)now, peltier_on, hot_on, cold_on);
    }
}


