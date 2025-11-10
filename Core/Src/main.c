/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
typedef struct {
	uint8_t pinMask;
	uint16_t duration;
} AnimationTick;

uint16_t pins[4] = { GPIO_PIN_12, GPIO_PIN_13, GPIO_PIN_14, GPIO_PIN_15 };

#define BPM (70.0)
#define MIN_TO_SEC (60.0)
#define SEC_TO_MS (1000.0)
#define DurationBeat ((1.0 / BPM) * MIN_TO_SEC * SEC_TO_MS)

#define Duration1   (DurationBeat * 4)
#define Duration2   (DurationBeat * 2)
#define Duration4   (DurationBeat * 1)
#define Duration8   (DurationBeat / 2)
#define Duration16  (DurationBeat / 4)
#define Duration32  (DurationBeat / 8)
#define Duration64  (DurationBeat / 16)
#define Duration128 (DurationBeat / 32)

//
//     (1)
// (0)     (2)
//     (3)
//
//
//        (0010)
// (0001)        (0100)
//        (1000)
//

#define L 0b0001
#define T 0b0010
#define R 0b0100
#define D 0b1000

AnimationTick animation[] = {
	// MEASURE 1
	{ .pinMask = 0b0000, .duration = Duration8, },

	// Q1
	{ .pinMask = T, .duration = Duration16, },
	{ .pinMask = R, .duration = Duration16, },
	{ .pinMask = T, .duration = Duration16, },
	{ .pinMask = 0, .duration = Duration16, },

	// A1
	{ .pinMask = D, .duration = Duration8, },
	{ .pinMask = L, .duration = Duration8, },

	// Q2
	{ .pinMask = R, .duration = Duration16, },
	{ .pinMask = T, .duration = Duration16, },
	{ .pinMask = R, .duration = Duration16, },
	{ .pinMask = 0, .duration = Duration16, },

	// A2
	{ .pinMask = T, .duration = Duration8, },
	{ .pinMask = D, .duration = Duration8, },

	// Q3
	{ .pinMask = R, .duration = Duration16, },
	{ .pinMask = T, .duration = Duration16, },
	{ .pinMask = R, .duration = Duration16, },
	{ .pinMask = 0, .duration = Duration16, },

	// A3
	{ .pinMask = T, .duration = Duration8, },

	// V
	{ .pinMask = L, .duration = Duration16, },
	{ .pinMask = T, .duration = Duration16, },
	{ .pinMask = R, .duration = Duration4, },

	{ .pinMask = T, .duration = Duration16, },
	{ .pinMask = L, .duration = Duration16, },


	// MEASURE 2
	{ .pinMask = D | 0, .duration = Duration16, },
	{ .pinMask = L | 0, .duration = Duration16, },

	// Q1
	{ .pinMask = D | T, .duration = Duration16, },
	{ .pinMask = R | L, .duration = Duration16, },
	{ .pinMask = T | T, .duration = Duration16, },
	{ .pinMask = L | 0, .duration = Duration16, },
	// A1
	{ .pinMask = D | T, .duration = Duration16, },
	{ .pinMask = R | T, .duration = Duration16, },
	{ .pinMask = T | L, .duration = Duration8, },

	// Q2
	{ .pinMask = L | R, .duration = Duration16, },
	{ .pinMask = 0 | T, .duration = Duration16, },
	{ .pinMask = D | R, .duration = Duration16, },
	{ .pinMask = 0 | 0, .duration = Duration16, },

	// A2
	{ .pinMask = R | T, .duration = Duration16, },
	{ .pinMask = 0 | T, .duration = Duration16, },
	{ .pinMask = L | D, .duration = Duration16, },
	{ .pinMask = 0 | D, .duration = Duration16, },

	// Q3
	{ .pinMask = D | R, .duration = Duration16, },
	{ .pinMask = 0 | T, .duration = Duration16, },
	{ .pinMask = L | R, .duration = Duration16, },
	{ .pinMask = 0 | 0, .duration = Duration16, },

	// A3
	{ .pinMask = D | T, .duration = Duration16, },
	{ .pinMask = 0 | T, .duration = Duration16, },

	// V
	{ .pinMask = R | L, .duration = Duration16, },
	{ .pinMask = 0 | T, .duration = Duration16, },
	{ .pinMask = T | R, .duration = Duration8, },
	{ .pinMask = L | R, .duration = Duration8, },

	{ .pinMask = D | T, .duration = Duration16, },
	{ .pinMask = D | L, .duration = Duration16, },

	// MEASURE 3
	{ .pinMask = R | D, .duration = Duration4, },
	{ .pinMask = 0 | 0, .duration = Duration4 * 3, },
};

uint8_t pinMask_last = 0x0;
uint16_t animationTickIndex = 0;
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
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    AnimationTick tick = animation[animationTickIndex];
    animationTickIndex += 1;
    if(animationTickIndex >= sizeof(animation) / sizeof(AnimationTick)) animationTickIndex = 0;

    for(int i = 0; i < 4; i++) {
    	uint8_t pinWillBeActive = (tick.pinMask & (1 << i)) != 0;
    	uint8_t pinWasActive = (pinMask_last & (1 << i)) != 0;

    	if(pinWillBeActive == pinWasActive) continue;
    	HAL_GPIO_WritePin(GPIOD, pins[i], pinWillBeActive ? GPIO_PIN_SET : GPIO_PIN_RESET);
    }
    pinMask_last = tick.pinMask;
    HAL_Delay(tick.duration);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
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
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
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
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15, GPIO_PIN_RESET);

  /*Configure GPIO pins : PD12 PD13 PD14 PD15 */
  GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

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
