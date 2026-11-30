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

#define COLD_FAN_ON_MS            120000UL   /* inner fan on for 5 minutes ...  */
#define COLD_FAN_OFF_MS           300000UL   /* ... then off for 2 minutes, repeating */
#define COLD_FAN_STOP_AT_TARGET   1          /* 1 = in TEMP mode also stop once the target is first reached; 0 = keep cycling */
#define HOT_FAN_RUNON_MS     60000UL   /* placeholder until the hot-side NTC decides */

void Outputs_Update(app_state_t state, uint8_t cooling_request,
                    float temp_c, float target_c);

#endif /* INC_OUTPUTS_H_ */
