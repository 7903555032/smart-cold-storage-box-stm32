#include "alarm.h"
#include <math.h>
#include <stdio.h>

extern I2C_HandleTypeDef hi2c1;

#define ADXL_ADDR        (0x53 << 1)
#define REG_THRESH_TAP   0x1D
#define REG_DUR          0x21
#define REG_LATENT       0x22
#define REG_WINDOW       0x23
#define REG_TAP_AXES     0x2A
#define REG_ACT_TAP_STAT 0x2B
#define REG_BW_RATE      0x2C
#define REG_INT_ENABLE   0x2E
#define REG_INT_MAP      0x2F
#define REG_INT_SOURCE   0x30
#define REG_DATA_FORMAT  0x31

typedef enum { ALARM_IDLE = 0, ALARM_ACTIVE, ALARM_LOCKOUT } alarm_state_t;
typedef enum { CAUSE_SHOCK = 0, CAUSE_TILT } alarm_cause_t;

static volatile uint8_t shock_flag;          /* set by the interrupt */
static alarm_state_t    state = ALARM_IDLE;
static alarm_cause_t    cause;
static uint32_t         t_start, t_end;

static float   ref_x, ref_y, ref_z;
static uint8_t ref_valid;
static uint8_t ref_pending = 1U;             /* the first still sample becomes the reference */
static uint8_t tilt_count, tilt_pending;

static void buzzer(uint8_t on)
{
    HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, on ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

static void adxl_write(uint8_t reg, uint8_t val)
{
    HAL_I2C_Mem_Write(&hi2c1, ADXL_ADDR, reg, I2C_MEMADD_SIZE_8BIT, &val, 1, 100);
}

/* Reading ACT_TAP_STATUS and then INT_SOURCE clears the tap interrupt (INT1 goes low) */
static void adxl_clear_interrupt(void)
{
    uint8_t dummy;
    HAL_I2C_Mem_Read(&hi2c1, ADXL_ADDR, REG_ACT_TAP_STAT, I2C_MEMADD_SIZE_8BIT, &dummy, 1, 100);
    HAL_I2C_Mem_Read(&hi2c1, ADXL_ADDR, REG_INT_SOURCE,   I2C_MEMADD_SIZE_8BIT, &dummy, 1, 100);
}

void Alarm_Init(void)
{
    adxl_write(REG_INT_ENABLE, 0x00);                                  /* all interrupts off while configuring */
    adxl_write(REG_BW_RATE, 0x0C);                                     /* 400 Hz output rate */
    adxl_write(REG_DATA_FORMAT, 0x0B);                                 /* full resolution, +/-16 g (still 256 counts per g) */
    adxl_write(REG_THRESH_TAP, (uint8_t)(SHOCK_THRESHOLD_G / 0.0625f));/* 62.5 mg per count */
    adxl_write(REG_DUR, (uint8_t)(SHOCK_MAX_DURATION_MS * 1.6f));      /* 625 us per count */
    adxl_write(REG_LATENT, 0x00);
    adxl_write(REG_WINDOW, 0x00);
    adxl_write(REG_TAP_AXES, 0x07);                                    /* X, Y and Z take part */
    adxl_write(REG_INT_MAP, 0x00);                                     /* everything on INT1 */
    adxl_clear_interrupt();
    shock_flag = 0U;
    adxl_write(REG_INT_ENABLE, 0x40);                                  /* single tap (shock) interrupt on */

    buzzer(1); HAL_Delay(150); buzzer(0);                              /* test beep */
}

void Alarm_ReArm(void)
{
    ref_pending  = 1U;
    tilt_count   = 0U;
    tilt_pending = 0U;
}

void Alarm_TiltSample(float x, float y, float z)
{
    if (state != ALARM_IDLE) { return; }

    float mag = sqrtf(x * x + y * y + z * z);
    if (mag < 0.8f || mag > 1.2f)          /* the box is being moved: ignore this sample */
    {
        tilt_count = 0U;
        return;
    }

    if (!ref_valid || ref_pending)         /* store the resting orientation */
    {
        ref_x = x / mag;  ref_y = y / mag;  ref_z = z / mag;
        ref_valid = 1U;  ref_pending = 0U;  tilt_count = 0U;
        return;
    }

    float dot = (x * ref_x + y * ref_y + z * ref_z) / mag;
    if (dot > 1.0f)  { dot = 1.0f; }
    if (dot < -1.0f) { dot = -1.0f; }
    float angle_deg = acosf(dot) * 57.29578f;

    if (angle_deg > TILT_TRIP_DEG)
    {
        if (++tilt_count >= TILT_CONFIRM_SAMPLES) { tilt_pending = 1U; tilt_count = 0U; }
    }
    else
    {
        tilt_count = 0U;
    }
}

static void start_alarm(alarm_cause_t c, uint32_t now)
{
    cause   = c;
    state   = ALARM_ACTIVE;
    t_start = now;
    printf("ALARM START: %s @%lu ms\r\n", (c == CAUSE_SHOCK) ? "SHOCK" : "TILT", (unsigned long)now);
}

uint8_t Alarm_Update(void)
{
    uint32_t now = HAL_GetTick();
    uint8_t redraw = 0U;
    uint8_t shock = 0U;

    /* shock: flag from the interrupt, or INT1 still high (a missed edge) */
    if (shock_flag || HAL_GPIO_ReadPin(ADXL_INT1_GPIO_Port, ADXL_INT1_Pin) == GPIO_PIN_SET)
    {
        shock_flag = 0U;
        adxl_clear_interrupt();
        shock = 1U;
    }

    switch (state)
    {
    case ALARM_IDLE:
        if (shock)             { start_alarm(CAUSE_SHOCK, now); redraw = 1U; }
        else if (tilt_pending) { tilt_pending = 0U; start_alarm(CAUSE_TILT, now); redraw = 1U; }
        break;

    case ALARM_ACTIVE:
        tilt_pending = 0U;
        if ((uint32_t)(now - t_start) >= ALARM_DURATION_MS)
        {
            buzzer(0);
            state = ALARM_LOCKOUT;
            t_end = now;
            if (cause == CAUSE_TILT) { ref_pending = 1U; }    /* accept the new orientation */
            printf("ALARM END @%lu ms\r\n", (unsigned long)now);
            redraw = 1U;
        }
        else
        {
            buzzer(((uint32_t)(now - t_start) % (BEEP_ON_MS + BEEP_OFF_MS)) < BEEP_ON_MS ? 1U : 0U);
        }
        break;

    case ALARM_LOCKOUT:
        tilt_pending = 0U;
        if ((uint32_t)(now - t_end) >= ALARM_LOCKOUT_MS)
        {
            state = ALARM_IDLE;
            printf("ALARM ARMED @%lu ms\r\n", (unsigned long)now);
        }
        break;
    }
    return redraw;
}

uint8_t Alarm_IsActive(void)
{
    return (state == ALARM_ACTIVE) ? 1U : 0U;
}

const char *Alarm_Text(void)
{
    return (cause == CAUSE_SHOCK) ? "!! SHOCK !!" : "!! TILT !!";
}

/* EXTI callback: runs in the interrupt, so it only sets a flag */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == ADXL_INT1_Pin) { shock_flag = 1U; }
}
