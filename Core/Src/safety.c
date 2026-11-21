/*
 * safety.c
 *
 *  Created on: 30-Oct-2026
 *      Author: BIT
 */

#include "safety.h"

static uint8_t        hot_inhibit;   /* 1 = hot side too warm to run (with hysteresis) */
static uint8_t        cold_pause;    /* 1 = cold plate too cold (with hysteresis) */
static fault_reason_t fault;

void Safety_Init(void)
{
    hot_inhibit = 1U;    /* assume warm until a valid reading proves otherwise */
    cold_pause  = 0U;
    fault       = FAULT_NONE;
}

void Safety_Update(uint8_t hot_ok, float hot_c, uint8_t cold_ok, float cold_c, uint8_t air_fresh)
{
    uint8_t mode_active = (app_state == STATE_TEMP_MAINTAIN || app_state == STATE_TIMER);

    if (hot_ok)
    {
        if (hot_c >= HOT_TRIP_C)
        {
            hot_inhibit = 1U;
            if (fault == FAULT_NONE) { fault = FAULT_HOT_OVERTEMP; }
        }
        else if (hot_c < HOT_RESUME_C)
        {
            hot_inhibit = 0U;
        }
    }
    else
    {
        hot_inhibit = 1U;
        if (mode_active && fault == FAULT_NONE) { fault = FAULT_NTC_HOT; }
    }

    if (cold_ok)
    {
        if (cold_c <= COLD_FLOOR_C)       { cold_pause = 1U; }
        else if (cold_c > COLD_RESUME_C)  { cold_pause = 0U; }
    }
    else
    {
        cold_pause = 1U;
        if (mode_active && fault == FAULT_NONE) { fault = FAULT_NTC_COLD; }
    }

    /* TEMP mode steers by the SHT31, so a stale air reading is a fault there */
    if (app_state == STATE_TEMP_MAINTAIN && !air_fresh && fault == FAULT_NONE)
    {
        fault = FAULT_SHT31;
    }

    if (fault != FAULT_NONE && app_state != STATE_FAULT)
    {
        App_EnterFault();
    }

}

uint8_t Safety_AllowsPeltier(void)
{
    return (!hot_inhibit && !cold_pause && fault == FAULT_NONE) ? 1U : 0U;
}

fault_reason_t Safety_GetFault(void)
{
    return fault;
}

const char *Safety_FaultText(void)
{
    switch (fault)
    {
    case FAULT_HOT_OVERTEMP: return "HOT SIDE";
    case FAULT_NTC_HOT:      return "HOT NTC";
    case FAULT_NTC_COLD:     return "COLD NTC";
    case FAULT_SHT31:        return "SHT31";
    default:                 return "";
    }
}

