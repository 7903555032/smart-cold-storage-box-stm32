#include "battery.h"
#include <stdio.h>

typedef enum { ZONE_NONE = 0, ZONE_RED, ZONE_BLUE, ZONE_GREEN } bat_zone_t;

/* Typical single-cell LiPo resting-voltage table (not verified for your cell) */
static const float   ocv_v[] = {3.27f, 3.61f, 3.69f, 3.73f, 3.77f, 3.80f,
                                3.84f, 3.87f, 3.95f, 4.02f, 4.11f, 4.20f};
static const uint8_t ocv_p[] = {0, 5, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
#define OCV_N  (sizeof(ocv_v) / sizeof(ocv_v[0]))

static bat_zone_t zone = ZONE_NONE;

static uint8_t percent_from_volts(float v)
{
    if (v <= ocv_v[0])         { return 0U; }
    if (v >= ocv_v[OCV_N - 1]) { return 100U; }

    for (uint8_t i = 1; i < OCV_N; i++)
    {
        if (v < ocv_v[i])
        {
            float f = (v - ocv_v[i - 1]) / (ocv_v[i] - ocv_v[i - 1]);
            return (uint8_t)((float)ocv_p[i - 1] + f * (float)(ocv_p[i] - ocv_p[i - 1]) + 0.5f);
        }
    }
    return 100U;
}

/* Common-anode LED: a LOW pin turns that color ON */
static void bat_led(uint8_t r, uint8_t g, uint8_t b)
{
    HAL_GPIO_WritePin(LED_BAT_R_GPIO_Port, LED_BAT_R_Pin, r ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED_BAT_G_GPIO_Port, LED_BAT_G_Pin, g ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED_BAT_B_GPIO_Port, LED_BAT_B_Pin, b ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

void Battery_Update(uint16_t adc_counts)
{
    static float   v_filt;
    static uint8_t first = 1U;

    float v_bat = ((float)adc_counts * BAT_VREF_V / 4096.0f) * BAT_DIVIDER_RATIO;

    if (first) { v_filt = v_bat; first = 0U; }
    else       { v_filt += 0.2f * (v_bat - v_filt); }      /* smooth out noise */

    if (v_filt < BAT_MISSING_V)
    {
        zone = ZONE_NONE;
    }
    else
    {
        /* Hysteresis: it is easier to stay in a zone than to enter it */
        float green_th = BAT_GREEN_V - ((zone == ZONE_GREEN) ? BAT_HYST_V : 0.0f);
        float blue_th  = BAT_BLUE_V  - ((zone == ZONE_BLUE || zone == ZONE_GREEN) ? BAT_HYST_V : 0.0f);

        if      (v_filt > green_th) { zone = ZONE_GREEN; }
        else if (v_filt > blue_th)  { zone = ZONE_BLUE;  }
        else                        { zone = ZONE_RED;   }
    }

    switch (zone)
    {
    case ZONE_GREEN: bat_led(0, 1, 0); break;
    case ZONE_BLUE:  bat_led(0, 0, 1); break;
    case ZONE_RED:   bat_led(1, 0, 0); break;
    default:         bat_led(0, 0, 0); break;
    }

    printf("BAT | raw %4u | %.3f V | %u %% | %s\r\n",
           (unsigned int)adc_counts, v_filt,
           (unsigned int)percent_from_volts(v_filt),
           (zone == ZONE_GREEN) ? "GREEN" : (zone == ZONE_BLUE) ? "BLUE" :
           (zone == ZONE_RED)   ? "RED"   : "NO BATTERY");
}

