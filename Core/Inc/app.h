/*
 * app.h
 *
 *  Created on: 28-Oct-2026
 *      Author: BIT
 */

#ifndef APP_H
#define APP_H

#include "main.h"
#include <stddef.h>

typedef enum {
    STATE_DEFAULT = 0,
    STATE_SET_TEMP,
    STATE_SET_TIME,
    STATE_TEMP_MAINTAIN,
    STATE_TIMER,
    STATE_FAULT            /* not reachable yet */
} app_state_t;

#define TARGET_MIN_C      2.0f
#define TARGET_MAX_C      15.0f
#define TARGET_STEP_C     0.5f
#define DURATION_MIN_MIN  1U
#define DURATION_MAX_MIN  60U

extern app_state_t app_state;
extern float       target_temp_c;     /* confirmed target */
extern uint16_t    duration_min;      /* confirmed duration */

void    App_Init(void);
uint8_t App_Update(void);                       /* 1 = screen needs a redraw */
void    App_GetStatusLine(char *buf, size_t len);
uint8_t App_InEditScreen(void);
void    App_GetEditText(char *title, size_t tlen, char *value, size_t vlen);

void App_EnterFault(void);

#endif /* INC_APP_H_ */
