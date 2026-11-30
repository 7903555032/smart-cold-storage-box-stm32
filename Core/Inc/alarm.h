#ifndef ALARM_H
#define ALARM_H

#include "main.h"

/* ---- tuning values: starting points, adjust after testing ---- */
#define SHOCK_THRESHOLD_G      1.5f      /* tap threshold, set in 62.5 mg steps */
#define SHOCK_MAX_DURATION_MS  30        /* a spike shorter than this counts as a shock */
#define TILT_TRIP_DEG          25.0f     /* orientation change that raises the alarm */
#define TILT_CONFIRM_SAMPLES   2U        /* consecutive 1 s samples above the angle */
#define ALARM_DURATION_MS      30000UL   /* buzzer and message time */
#define ALARM_LOCKOUT_MS       10000UL   /* quiet gap after the alarm ends */
#define BEEP_ON_MS             500UL
#define BEEP_OFF_MS            500UL

void        Alarm_Init(void);                                 /* ADXL345 shock setup + buzzer test beep */
void        Alarm_ReArm(void);                                /* take a new orientation reference */
void        Alarm_TiltSample(float x_g, float y_g, float z_g);/* call once per second */
uint8_t     Alarm_Update(void);                               /* call every loop pass; 1 = redraw the screen */
uint8_t     Alarm_IsActive(void);
const char *Alarm_Text(void);

#endif
