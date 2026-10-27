/*
 * adc_sense.h
 *
 *  Created on: 28-Oct-2026
 *      Author: BIT
 */

#ifndef ADC_SENSE_H
#define ADC_SENSE_H

#include "main.h"

#define ADC_CH_NTC_HOT    0
#define ADC_CH_NTC_COLD   1
#define ADC_CH_VBAT       2
#define ADC_CH_COUNT      3
#define ADC_AVG_SAMPLES   16U

/* avg[] gets 12-bit counts (0..4095), each averaged over 16 scans.
   Returns 1 on success, 0 on an ADC error. */
uint8_t Adc_ReadAveraged(uint16_t avg[ADC_CH_COUNT]);

#endif /* INC_ADC_SENSE_H_ */
