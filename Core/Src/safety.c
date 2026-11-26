#include "safety.h"
#include <stdio.h>

static fault_reason_t fault = FAULT_NONE;

void Safety_Init(void)
{
    fault = FAULT_NONE;
}

void Safety_Update(uint8_t air_fresh)
{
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
    return (fault == FAULT_NONE) ? 1U : 0U;
}

fault_reason_t Safety_GetFault(void)
{
    return fault;
}

const char *Safety_FaultText(void)
{
    return (fault == FAULT_SHT31) ? "SHT31" : "";
}

void Safety_PrintStatus(void)
{
    printf("SAFETY | fault=%d\r\n", (int)fault);
}
