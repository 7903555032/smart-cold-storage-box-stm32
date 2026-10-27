/*
 * outputs.h
 *
 *  Created on: 28-Oct-2026
 *      Author: BIT
 */

#ifndef OUTPUTS_H
#define OUTPUTS_H

#include "main.h"
#include "app.h"

#define COLD_FAN_MAX_ON_MS  120000UL   /* inner fan: at most 2 minutes per run */
#define HOT_FAN_RUNON_MS     60000UL   /* placeholder until the hot-side NTC decides */

void Outputs_Update(app_state_t state, uint8_t cooling_request,
                    float temp_c, float target_c);

#endif /* INC_OUTPUTS_H_ */
