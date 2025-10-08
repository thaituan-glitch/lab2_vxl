/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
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
TIM_HandleTypeDef htim2;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM2_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

int index_led_matrix = 0;

// Dữ liệu hiển thị chữ "A" theo từng cot
uint8_t matrix_buffer[8] = {
		 0b11111100, // cột 0
		  0b00100010, // cột 1
		  0b00100001, // cột 2
		  0b00100001, // cột 3
		  0b00100001, // cột 4
		  0b00100001, // cột 5
		  0b00100010, // cột 6
		  0b11111100
};
uint8_t scroll_buffer[16];
int scroll_index = 0;

void prepareScrollBuffer() {
  for (int i = 0; i < 16; i++) {
    if (i < 8) scroll_buffer[i] = 0x00; // khoảng trắng đầu
    else scroll_buffer[i] = matrix_buffer[i - 8]; // dữ liệu chữ A
  }
}

// Hàm tắt tất cả hàng
void Clear_All(void) {
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, SET);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, SET);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, SET);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, SET);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, SET);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, SET);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12, SET);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_13, SET);
}

// Hàm cập nhật từng hàng LED
void updateLEDMatrix(int index) {
  Clear_All(); // Tắt tất cả hàng trước khi hiển thị

  switch(index) {
    case 0: HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, RESET); break;
    case 1: HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, RESET); break;
    case 2: HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, RESET); break;
    case 3: HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, RESET); break;
    case 4: HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, RESET); break;
    case 5: HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, RESET); break;
    case 6: HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12, RESET); break;
    case 7: HAL_GPIO_WritePin(GPIOA, GPIO_PIN_13, RESET); break;
  }

  // Ghi dữ liệu cột vào GPIOB (chỉ giữ lại 8 bit thấp)
  GPIOB->ODR = (GPIOB->ODR & 0xFF00) | ~matrix_buffer[index];
  //GPIOB->ODR = ~scroll_buffer[scroll_index + index]; bai 10

}
int timer0_counter = 0;
int timer0_flag = 0;
int timer_counter1 = 0;
int timer_counter2 = 0;
int timer_flag1 = 0;
int timer_flag2 = 0;
int TIMER_CYCLE = 10;
void setTimer0( int duration){
timer0_counter = duration / TIMER_CYCLE;
timer0_flag = 0;
}
void SetTimer1(int duration){
	timer_counter1 = duration / TIMER_CYCLE;
	timer_flag1 = 0;
	}
void SetTimer2(int duration){
	timer_counter2 = duration / TIMER_CYCLE;
	timer_flag2 = 0;
	}
void timer_run(){
	if(timer0_counter > 0){
		timer0_counter--;
	if (timer0_counter == 0) timer0_flag = 1;
	}
	if(timer_counter1){
			timer_counter1--;
		}
		if(timer_counter1 <= 0 ){
			timer_flag1 = 1;
		}
		if (timer_counter2 > 0) {
		    timer_counter2--;
		    if (timer_counter2 <= 0) timer_flag2 = 1;
		}
}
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
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */
HAL_TIM_Base_Start_IT(&htim2);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

//prepareScrollBuffer(); // gọi 1 lần trước khi bắt đầu

int index_led_matrix = 0;
  while (1)
  {
    /* USER CODE END WHILE */
//	  if (timer_flag1 == 1) {
//	              updateLEDMatrix(index_led_matrix);
//	              index_led_matrix++;
//	              if (index_led_matrix == 8){
//	            	  index_led_matrix = 0;
//	            	  scroll_index++;
//	            	        if (scroll_index > 8) scroll_index = 0;
//	              }
//	              SetTimer1(5);
//	          }
//    /* USER CODE BEGIN 3 */
//  }
	  if (timer_flag1 == 1) {
	      updateLEDMatrix(index_led_matrix);
	      index_led_matrix++;
	      if (index_led_matrix == 8){
	          index_led_matrix = 0;  // quét liên tục 8 hàng
	      }
	      SetTimer1(5);
	  }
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
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 7999;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 9;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, LED_RED_Pin|ENM_0_Pin|ENM_1_Pin|ENM_2_Pin
                          |ENM_3_Pin|ENM_4_Pin|ENM_5_Pin|ENM_6_Pin
                          |ENM_7_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, ROW_0_Pin|ROW_1_Pin|ROW_2_Pin|ROW_3_Pin
                          |ROW_4_Pin|ROW_5_Pin|ROW_6_Pin|ROW_7_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : LED_RED_Pin ENM_0_Pin ENM_1_Pin ENM_2_Pin
                           ENM_3_Pin ENM_4_Pin ENM_5_Pin ENM_6_Pin
                           ENM_7_Pin */
  GPIO_InitStruct.Pin = LED_RED_Pin|ENM_0_Pin|ENM_1_Pin|ENM_2_Pin
                          |ENM_3_Pin|ENM_4_Pin|ENM_5_Pin|ENM_6_Pin
                          |ENM_7_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : ROW_0_Pin ROW_1_Pin ROW_2_Pin ROW_3_Pin
                           ROW_4_Pin ROW_5_Pin ROW_6_Pin ROW_7_Pin */
  GPIO_InitStruct.Pin = ROW_0_Pin|ROW_1_Pin|ROW_2_Pin|ROW_3_Pin
                          |ROW_4_Pin|ROW_5_Pin|ROW_6_Pin|ROW_7_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

}

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
	timer_run();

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

#ifdef  USE_FULL_ASSERT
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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
