/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include<stdio.h>
#include<string.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;

I2C_HandleTypeDef hi2c1;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_ADC1_Init(void);
/* USER CODE BEGIN PFP */

void I2C_Scanner(void);

void SHT31_Read(void);
uint8_t SHT31_CRC8(uint8_t *data, uint8_t len);

void DS3231_ReadTime(void);
uint8_t BCD_To_Decimal(uint8_t bcd);

void DS3231_SetTime(uint8_t seconds,
                    uint8_t minutes,
                    uint8_t hours,
                    uint8_t day,
                    uint8_t date,
                    uint8_t month,
                    uint8_t year);


void ADXL345_CheckID(void);

void ADXL345_Init(void);

void ADXL345_ReadAcceleration(void);

void Print_Sensor_Table(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
float temperature;
float humidity;

uint8_t rtc_hours;
uint8_t rtc_minutes;
uint8_t rtc_seconds;

float accel_x;
float accel_y;
float accel_z;


/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_USART2_UART_Init();
  MX_ADC1_Init();
  /* USER CODE BEGIN 2 */
  ADXL345_Init();

  printf("\r\nSTM32 I2C Test Starting...\r\n");

  I2C_Scanner();

  printf("\r\nSHT31 TEST\r\n");
  DS3231_SetTime(0, 39, 14, 6, 30, 9, 26);


  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

	    SHT31_Read();
	    DS3231_ReadTime();
	    ADXL345_ReadAcceleration();

	    Print_Sensor_Table();

	    HAL_Delay(1000);
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 84;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.ScanConvMode = ENABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 3;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_0;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_1;
  sConfig.Rank = 2;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_4;
  sConfig.Rank = 3;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, FAN_HOT_EN_Pin|FAN_COLD_EN_Pin|BUZZER_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, LED_MODE_R_Pin|LED_MODE_G_Pin|LED_MODE_B_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, LED_BAT_R_Pin|LED_BAT_G_Pin|LED_BAT_B_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(PELTIER_GATE_GPIO_Port, PELTIER_GATE_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : BTN_TEMP_Pin BTN_PLUS_Pin BTN_MINUS_Pin BTN_SET_Pin
                           BTN_TIME_Pin BTN_RESET_Pin */
  GPIO_InitStruct.Pin = BTN_TEMP_Pin|BTN_PLUS_Pin|BTN_MINUS_Pin|BTN_SET_Pin
                          |BTN_TIME_Pin|BTN_RESET_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : FAN_HOT_EN_Pin FAN_COLD_EN_Pin BUZZER_Pin LED_MODE_R_Pin
                           LED_MODE_G_Pin LED_MODE_B_Pin */
  GPIO_InitStruct.Pin = FAN_HOT_EN_Pin|FAN_COLD_EN_Pin|BUZZER_Pin|LED_MODE_R_Pin
                          |LED_MODE_G_Pin|LED_MODE_B_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : LED_BAT_R_Pin LED_BAT_G_Pin LED_BAT_B_Pin */
  GPIO_InitStruct.Pin = LED_BAT_R_Pin|LED_BAT_G_Pin|LED_BAT_B_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : PELTIER_GATE_Pin */
  GPIO_InitStruct.Pin = PELTIER_GATE_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(PELTIER_GATE_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : ADXL_INT1_Pin */
  GPIO_InitStruct.Pin = ADXL_INT1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(ADXL_INT1_GPIO_Port, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
int __io_putchar(int ch)
{
	HAL_UART_Transmit(&huart2, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
	return ch;
}

void I2C_Scanner(void)
{
    printf("\r\n============================\r\n");
    printf("      I2C SCANNER\r\n");
    printf("============================\r\n");

    uint8_t found = 0;

    for (uint8_t address = 1; address < 127; address++)
    {
        HAL_StatusTypeDef status;

        status = HAL_I2C_IsDeviceReady(
                    &hi2c1,
                    address << 1,
                    2,
                    100
                 );

        if (status == HAL_OK)
        {
            printf("Device found at 0x%02X\r\n", address);
            found++;
        }
    }

    if (found == 0)
    {
        printf("No I2C devices found!\r\n");
    }

    printf("============================\r\n");
    printf("Scan complete. Devices: %d\r\n\r\n", found);
}

uint8_t SHT31_CRC8(uint8_t *data, uint8_t len)
{
    uint8_t crc = 0xFF;

    for (uint8_t i = 0; i < len; i++)
    {
        crc ^= data[i];

        for (uint8_t j = 0; j < 8; j++)
        {
            if (crc & 0x80)
                crc = (crc << 1) ^ 0x31;
            else
                crc <<= 1;
        }
    }

    return crc;
}


void SHT31_Read(void)
{
    uint8_t command[2] = {0x24, 0x00};
    uint8_t data[6];

    /* Start single-shot measurement */
    if (HAL_I2C_Master_Transmit(&hi2c1,
                                0x44 << 1,
                                command,
                                2,
                                100) != HAL_OK)
    {
        printf("SHT31: Command failed\r\n");
        return;
    }

    /* Wait for measurement */
    HAL_Delay(20);

    /* Read 6 bytes */
    if (HAL_I2C_Master_Receive(&hi2c1,
                               0x44 << 1,
                               data,
                               6,
                               100) != HAL_OK)
    {
        printf("SHT31: Read failed\r\n");
        return;
    }

    /* Check temperature CRC */
    if (SHT31_CRC8(&data[0], 2) != data[2])
    {
        printf("SHT31: Temperature CRC ERROR\r\n");
        return;
    }

    /* Check humidity CRC */
    if (SHT31_CRC8(&data[3], 2) != data[5])
    {
        printf("SHT31: Humidity CRC ERROR\r\n");
        return;
    }

    uint16_t rawTemp =
        ((uint16_t)data[0] << 8) | data[1];

    uint16_t rawHumidity =
        ((uint16_t)data[3] << 8) | data[4];

    temperature =
        -45.0f + (175.0f * rawTemp / 65535.0f);

    humidity =
        100.0f * rawHumidity / 65535.0f;


}

uint8_t BCD_To_Decimal(uint8_t bcd)
{
    return ((bcd >> 4) * 10) + (bcd & 0x0F);
}


void DS3231_ReadTime(void)
{
    uint8_t reg = 0x00;
    uint8_t data[7];

    /* Set register pointer to seconds register */
    if (HAL_I2C_Master_Transmit(&hi2c1,
                                0x68 << 1,
                                &reg,
                                1,
                                100) != HAL_OK)
    {
        printf("DS3231: Register select failed\r\n");
        return;
    }

    /* Read seconds, minutes, hours, day, date, month, year */
    if (HAL_I2C_Master_Receive(&hi2c1,
                               0x68 << 1,
                               data,
                               7,
                               100) != HAL_OK)
    {
        printf("DS3231: Read failed\r\n");
        return;
    }

    rtc_seconds = BCD_To_Decimal(data[0]);
    rtc_minutes = BCD_To_Decimal(data[1]);
    rtc_hours   = BCD_To_Decimal(data[2]);

//    uint8_t day     = BCD_To_Decimal(data[3]);
//    uint8_t date    = BCD_To_Decimal(data[4]);
//    uint8_t month   = BCD_To_Decimal(data[5] & 0x1F);
//    uint8_t year    = BCD_To_Decimal(data[6]);


}

uint8_t Decimal_To_BCD(uint8_t decimal)
{
    return ((decimal / 10) << 4) | (decimal % 10);
}


void DS3231_SetTime(uint8_t seconds,
                    uint8_t minutes,
                    uint8_t hours,
                    uint8_t day,
                    uint8_t date,
                    uint8_t month,
                    uint8_t year)
{
    uint8_t data[8];

    data[0] = 0x00;                  // Start register
    data[1] = Decimal_To_BCD(seconds);
    data[2] = Decimal_To_BCD(minutes);
    data[3] = Decimal_To_BCD(hours);
    data[4] = Decimal_To_BCD(day);
    data[5] = Decimal_To_BCD(date);
    data[6] = Decimal_To_BCD(month);
    data[7] = Decimal_To_BCD(year);

    if (HAL_I2C_Master_Transmit(&hi2c1,
                                0x68 << 1,
                                data,
                                8,
                                100) != HAL_OK)
    {
        printf("DS3231: Write failed\r\n");
        return;
    }

    printf("DS3231: Time set successfully\r\n");
}

void ADXL345_CheckID(void)
{
    uint8_t reg = 0x00;
    uint8_t deviceID = 0;

    /* Select DEVID register */
    if (HAL_I2C_Master_Transmit(&hi2c1,
                                0x53 << 1,
                                &reg,
                                1,
                                100) != HAL_OK)
    {
        printf("ADXL345: Register select failed\r\n");
        return;
    }

    /* Read DEVID */
    if (HAL_I2C_Master_Receive(&hi2c1,
                               0x53 << 1,
                               &deviceID,
                               1,
                               100) != HAL_OK)
    {
        printf("ADXL345: Read failed\r\n");
        return;
    }

    printf("ADXL345 Device ID: 0x%02X\r\n", deviceID);

    if (deviceID == 0xE5)
    {
        printf("ADXL345: Sensor OK\r\n");
    }
    else
    {
        printf("ADXL345: Unexpected Device ID\r\n");
    }
}

void ADXL345_Init(void)
{
    uint8_t data[2];

    /* POWER_CTL: Measurement mode */
    data[0] = 0x2D;
    data[1] = 0x08;

    if (HAL_I2C_Master_Transmit(&hi2c1,
                                0x53 << 1,
                                data,
                                2,
                                100) != HAL_OK)
    {
        printf("ADXL345: POWER_CTL failed\r\n");
        return;
    }

    /* DATA_FORMAT: Full resolution, ±2g */
    data[0] = 0x31;
    data[1] = 0x08;

    if (HAL_I2C_Master_Transmit(&hi2c1,
                                0x53 << 1,
                                data,
                                2,
                                100) != HAL_OK)
    {
        printf("ADXL345: DATA_FORMAT failed\r\n");
        return;
    }

    printf("ADXL345: Initialized\r\n");
}

void ADXL345_ReadAcceleration(void)
{
    uint8_t reg = 0x32;
    uint8_t data[6];

    /* Start reading from DATAX0 */
    if (HAL_I2C_Master_Transmit(&hi2c1,
                                0x53 << 1,
                                &reg,
                                1,
                                100) != HAL_OK)
    {
        printf("ADXL345: Register select failed\r\n");
        return;
    }

    /* Read X0, X1, Y0, Y1, Z0, Z1 */
    if (HAL_I2C_Master_Receive(&hi2c1,
                               0x53 << 1,
                               data,
                               6,
                               100) != HAL_OK)
    {
        printf("ADXL345: Read failed\r\n");
        return;
    }

    int16_t x_raw = (int16_t)((data[1] << 8) | data[0]);
    int16_t y_raw = (int16_t)((data[3] << 8) | data[2]);
    int16_t z_raw = (int16_t)((data[5] << 8) | data[4]);

    /*
     * In FULL_RES mode, approximately 256 LSB/g.
     */
    accel_x = x_raw / 256.0f;
    accel_y = y_raw / 256.0f;
    accel_z = z_raw / 256.0f;


}

void Print_Sensor_Table(void)
{
    printf("+----------+-----------+----------+----------+----------+----------+\r\n");
    printf("| Temp (C) | Humid (%%) | Time     | X (g)    | Y (g)    | Z (g)    |\r\n");
    printf("+----------+-----------+----------+----------+----------+----------+\r\n");

    printf("| %8.2f | %9.2f | %02d:%02d:%02d | %8.3f | %8.3f | %8.3f |\r\n",
           temperature,
           humidity,
           rtc_hours,
           rtc_minutes,
           rtc_seconds,
           accel_x,
           accel_y,
           accel_z);

    printf("+----------+-----------+----------+----------+----------+----------+\r\n\r\n");
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
