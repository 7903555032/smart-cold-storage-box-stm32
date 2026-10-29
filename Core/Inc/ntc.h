/*
 * ntc.h
 *
 *  Created on: 29-Oct-2026
 *      Author: BIT
 */

#ifndef NTC_H
#define NTC_H

#include "main.h"

#define NTC_R25_OHM           100.0f
#define NTC_BETA_K            3948.0f   /* fitted to your table: 0C=336, 5C=259, 25C=100 */
#define NTC_R_FIXED_HOT_OHM   1000.0f   /* replace with the measured value */
#define NTC_R_FIXED_COLD_OHM  1000.0f   /* replace with the measured value */
#define NTC_COUNTS_OPEN       4070U     /* at or above: sensor open */
#define NTC_COUNTS_SHORT      25U       /* at or below: sensor shorted */

/* Returns 1 and writes *temp_c when valid; 0 for open/short. */
uint8_t Ntc_CountsToCelsius(uint16_t counts, float r_fixed_ohm, float *temp_c);

#endif /* INC_NTC_H_ */
