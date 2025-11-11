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
#include "dma.h"
#include "memorymap.h"
#include "gpio.h"
#include "fmc.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "ssd1963_fsmc.h"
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
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
uint8_t ubImageIndex = 0;

//extern const unsigned char gImage_0[96800];
//extern const unsigned char gImage_1[96800];
//extern const unsigned char gImage_2[96800];
//extern const unsigned char gImage_3[96800];
//extern const unsigned char gImage_4[96800];
//extern const unsigned char gImage_5[96800];
//extern const unsigned char gImage_6[96800];
//extern const unsigned char gImage_7[96800];

//const unsigned char * NyanCatList[] = {
//		gImage_0,
//		gImage_1,
//		gImage_2,
//		gImage_3,
//		gImage_4,
//		gImage_5,
//		gImage_6,
//		gImage_7,
//};

extern const unsigned char Dandadan_Img_1[153600];
extern const unsigned char Dandadan_Img_2[153600];
extern const unsigned char Dandadan_Img_3[153600];
extern const unsigned char Dandadan_Img_4[153600];
extern const unsigned char Dandadan_Img_5[153600];
extern const unsigned char Dandadan_Img_6[153600];
extern const unsigned char Dandadan_Img_7[153600];
extern const unsigned char Dandadan_Img_8[153600];
extern const unsigned char Dandadan_Img_9[153600];
extern const unsigned char Dandadan_Img_10[153600];
extern const unsigned char Dandadan_Img_11[153600];
extern const unsigned char Dandadan_Img_12[153600];
extern const unsigned char Dandadan_Img_13[153600];
extern const unsigned char Dandadan_Img_14[153600];
extern const unsigned char Dandadan_Img_15[153600];

const unsigned char * DandadanList[] = {
		Dandadan_Img_1,
		Dandadan_Img_2,
		Dandadan_Img_3,
		Dandadan_Img_4,
		Dandadan_Img_5,
		Dandadan_Img_6,
		Dandadan_Img_7,
		Dandadan_Img_8,
		Dandadan_Img_9,
		Dandadan_Img_10,
		Dandadan_Img_11,
		Dandadan_Img_12,
		Dandadan_Img_13,
		Dandadan_Img_14,
		Dandadan_Img_15,
};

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
  MX_DMA_Init();
  MX_FMC_Init();
  /* USER CODE BEGIN 2 */
  HAL_Delay(100);
  Ssd1963_Init();
  Ssd1963_ClearScreen(COLOR_WHITE);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

//	  HAL_GPIO_TogglePin(USER_LED_GPIO_Port, USER_LED_Pin);
//	  Ssd1963_DrawBitmap(290, 130, 220, 220, (uint16_t *)NyanCatList[ubImageIndex]);
//	  ubImageIndex++;
//	  if (ubImageIndex >= (sizeof(NyanCatList) / sizeof(NyanCatList[0]))) {
//		  ubImageIndex = 0;
//	  }
//	  HAL_Delay(100);

	  HAL_GPIO_TogglePin(USER_LED_GPIO_Port, USER_LED_Pin);
	  Ssd1963_DrawBitmap(260, 135, 280, 210, (uint16_t *)DandadanList[ubImageIndex]);
	  ubImageIndex++;
	  if (ubImageIndex >= (sizeof(DandadanList) / sizeof(DandadanList[0]))) {
		  ubImageIndex = 0;
	  }
	  HAL_Delay(100);

//	  Ssd1963_FillRectangular(0, 0, 220, 220, COLOR_RED);
//	  HAL_Delay(1000);
//	  Ssd1963_FillRectangular(0, 0, 220, 220, COLOR_GREEN);
//	  HAL_Delay(1000);
//	  Ssd1963_FillRectangular(0, 0, 220, 220, COLOR_BLUE);
//	  HAL_Delay(1000);
//	  Ssd1963_ClearScreen(COLOR_RED);
//	  HAL_Delay(1000);
//	  Ssd1963_ClearScreen(COLOR_GREEN);
//	  HAL_Delay(1000);
//	  Ssd1963_ClearScreen(COLOR_BLUE);
//	  HAL_Delay(1000);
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

  /** Supply configuration update enable
  */
  HAL_PWREx_ConfigSupply(PWR_LDO_SUPPLY);

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 5;
  RCC_OscInitStruct.PLL.PLLN = 192;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 5;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_2;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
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
