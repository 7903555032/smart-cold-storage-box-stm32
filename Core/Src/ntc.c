/*
 * ntc.c
 *
 *  Created on: 29-Oct-2026
 *      Author: BIT
 */

#include "ntc.h"
#include <math.h>

#define ADC_FULL_SCALE  4096.0f
#define T0_KELVIN       298.15f

uint8_t Ntc_CountsToCelsius(uint16_t counts, float r_fixed_ohm, float *temp_c)
{
    if (counts >= NTC_COUNTS_OPEN || counts <= NTC_COUNTS_SHORT)
    {
        return 0U;
    }

    /* NTC is the LOW side of the divider: counts/4096 = Rntc/(Rntc+Rfixed) */
    float r_ntc = r_fixed_ohm * (float)counts / (ADC_FULL_SCALE - (float)counts);

    /* Beta equation: 1/T = 1/T0 + ln(R/R25)/B */
    float inv_t = (1.0f / T0_KELVIN) + (logf(r_ntc / NTC_R25_OHM) / NTC_BETA_K);

    *temp_c = (1.0f / inv_t) - 273.15f;
    return 1U;
}
