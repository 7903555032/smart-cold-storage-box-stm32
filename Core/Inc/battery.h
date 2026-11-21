#ifndef BATTERY_H
#define BATTERY_H

#include "main.h"

#define BAT_VREF_V          3.3f     /* ADC reference (the Nucleo 3.3 V rail) */
#define BAT_DIVIDER_RATIO   2.0f     /* calibrate against a multimeter (see test) */
#define BAT_MISSING_V       2.5f     /* below this: no battery connected */
#define BAT_GREEN_V         3.95f    /* about 70 % */
#define BAT_BLUE_V          3.80f    /* about 40 % */
#define BAT_HYST_V          0.03f

void Battery_Update(uint16_t adc_counts);   /* call once per second */

#endif /* INC_BATTERY_H_ */
