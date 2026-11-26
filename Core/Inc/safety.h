#ifndef SAFETY_H
#define SAFETY_H

#include "main.h"
#include "app.h"

typedef enum {
    FAULT_NONE = 0,
    FAULT_SHT31
} fault_reason_t;

void           Safety_Init(void);
void           Safety_Update(uint8_t air_fresh);
uint8_t        Safety_AllowsPeltier(void);
fault_reason_t Safety_GetFault(void);
const char    *Safety_FaultText(void);
void           Safety_PrintStatus(void);

#endif
