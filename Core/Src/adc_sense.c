/*
 * adc_sense.c
 *
 *  Created on: 28-Oct-2026
 *      Author: BIT
 */

#include "adc_sense.h"

extern ADC_HandleTypeDef hadc1;

uint8_t Adc_ReadAveraged(uint16_t avg[ADC_CH_COUNT])
{
    uint32_t sum[ADC_CH_COUNT] = {0};

    for (uint8_t n = 0; n < ADC_AVG_SAMPLES; n++)
    {
        if (HAL_ADC_Start(&hadc1) != HAL_OK) { return 0U; }

        for (uint8_t ch = 0; ch < ADC_CH_COUNT; ch++)
        {
            if (HAL_ADC_PollForConversion(&hadc1, 10) != HAL_OK)
            {
                HAL_ADC_Stop(&hadc1);
                return 0U;
            }
            sum[ch] += HAL_ADC_GetValue(&hadc1);
        }
        HAL_ADC_Stop(&hadc1);
    }

    for (uint8_t ch = 0; ch < ADC_CH_COUNT; ch++)
    {
        avg[ch] = (uint16_t)(sum[ch] / ADC_AVG_SAMPLES);
    }
    return 1U;
}

