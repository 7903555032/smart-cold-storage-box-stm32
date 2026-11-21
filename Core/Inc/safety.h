/*
 * safety.h
 *
 *  Created on: 30-Oct-2026
 *      Author: BIT
 */

#ifndef SAFETY_H
#define SAFETY_H

#include "main.h"
#include "app.h"

#define HOT_TRIP_C     65.0f
#define HOT_RESUME_C   50.0f
#define COLD_FLOOR_C    1.0f
#define COLD_RESUME_C   4.0f

typedef enum {
    FAULT_NONE = 0,
    FAULT_HOT_OVERTEMP,
    FAULT_NTC_HOT,
    FAULT_NTC_COLD,
	FAULT_SHT31
} fault_reason_t;

void           Safety_Init(void);
void           Safety_Update(uint8_t hot_ok, float hot_c, uint8_t cold_ok, float cold_c, uint8_t air_fresh);
uint8_t        Safety_AllowsPeltier(void);
fault_reason_t Safety_GetFault(void);
const char    *Safety_FaultText(void);

#endif/* INC_SAFETY_H_ */
