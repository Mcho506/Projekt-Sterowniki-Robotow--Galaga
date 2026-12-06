/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "crc.h"
#include "dma2d.h"
#include "i2c.h"
#include "ltdc.h"
#include "mbedtls.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "fmc.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "obstacle.h"
#include "stm32f429i_discovery_lcd.h"
#include "stm32f429i_discovery_sdram.h"
#include "stm32f429i_discovery_gyroscope.h"
#include <stdio.h>
#include <stdlib.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
#define HAL_DMA2D_MODULE_ENABLED
#define HAL_LTDC_MODULE_ENABLED
#define HAL_SDRAM_MODULE_ENABLED
#define HAL_SPI_MODULE_ENABLED

#define LAYER_SIZE_BYTES  (240 * 320 * 4)
#define LAYER_0_ADDRESS   LCD_FRAME_BUFFER
#define LAYER_1_ADDRESS   (LCD_FRAME_BUFFER + LAYER_SIZE_BYTES)

#define STATEK_WIDTH  25
#define STATEK_HEIGHT 30
#define SCREEN_WIDTH 240
#define SCREEN_HEIGHT 320
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
int DisplayFlag = 0;
int LayerSet = 0;

float pomiary_zyro[3];
float os_x = 0;
float os_y = 0;
char napis[30];

float kat_x = 0;
float kat_y = 0;

float statek_x = 120;
float statek_y = 260;

uint32_t czas_zyro = 0;

int ostatni_tor = -1;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */


/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
	uint16_t old_x = (uint16_t)statek_x;
	uint16_t old_y = (uint16_t)statek_y;
	uint16_t new_x;
	uint16_t new_y;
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
  MX_CRC_Init();
  MX_I2C3_Init();
  MX_USART1_UART_Init();
  MX_DMA2D_Init();
  MX_FMC_Init();
  MX_LTDC_Init();
  MX_SPI5_Init();
  MX_MBEDTLS_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */
  BSP_SDRAM_Init();

  // Inicjalizacja wyświetlacza LCD
  BSP_LCD_Init();

  // Konfiguracja warstwy dolnej
  BSP_LCD_LayerDefaultInit(LCD_BACKGROUND_LAYER, LAYER_0_ADDRESS);
  BSP_LCD_SelectLayer(LCD_BACKGROUND_LAYER);
  BSP_LCD_Clear(LCD_COLOR_BLACK);
  BSP_LCD_SetBackColor(LCD_COLOR_BLACK);
  BSP_LCD_SetTextColor(LCD_COLOR_WHITE);

  // Konfiguracja warstwy górnej
  BSP_LCD_LayerDefaultInit(LCD_FOREGROUND_LAYER, LAYER_1_ADDRESS);
  BSP_LCD_SelectLayer(LCD_FOREGROUND_LAYER);
  BSP_LCD_Clear(0x00000000); // Przezroczyste tło

  // Włączenie obu warstw
  BSP_LCD_SetLayerVisible(LCD_BACKGROUND_LAYER, ENABLE);
  BSP_LCD_SetLayerVisible(LCD_FOREGROUND_LAYER, ENABLE);
  BSP_LCD_DisplayOn();

  // Żyroskop
  BSP_GYRO_Init();
  BSP_GYRO_GetXYZ(pomiary_zyro);
  srand((int)pomiary_zyro[0] + (int)pomiary_zyro[1]);

  //Timer tim2 do klatkażu
  HAL_TIM_Base_Start_IT(&htim2);
  Draw_Statek(old_x, old_y);
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    Draw_Obstacle(&Obstacle_list[i]);
  }
  czas_zyro = HAL_GetTick();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
    while (1)
    {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

	uint32_t teraz = HAL_GetTick();
	if (teraz - czas_zyro >= 10) {
		float dt = (teraz - czas_zyro) / 1000.0f;
		czas_zyro = teraz;

		BSP_GYRO_GetXYZ(pomiary_zyro);
		os_x = pomiary_zyro[0] / 1000.0f;
		os_y = pomiary_zyro[1] / 1000.0f;

		if (os_x > -6.0f && os_x < 6.0f) {
			os_x = 0;
		}
		if (os_y > -6.0f && os_y < 6.0f) {
			os_y = 0;
		}

		kat_x = kat_x + (os_x * dt);
		kat_y = kat_y + (os_y * dt);

		kat_x = kat_x * 0.99f;
		kat_y = kat_y * 0.99f;
		}


    if (DisplayFlag == 1) {
    	  DisplayFlag = 0;

        if (kat_y > 5.0f || kat_y < -5.0f) {
          statek_x = statek_x + (kat_y / 5.0f);
        }
        if (kat_x > 5.0f || kat_x < -5.0f) {
          statek_y = statek_y + (kat_x / 5.0f);
        }

        if (statek_x < 0.0f) statek_x = 0.0f;
        if (statek_x > (240 - STATEK_WIDTH)) statek_x = (float)(240 - STATEK_WIDTH);
        if (statek_y < 0.0f) statek_y = 0.0f;
        if (statek_y > (320 - STATEK_HEIGHT)) statek_y = (float)(320 - STATEK_HEIGHT);


        uint8_t hit_idx = check_collision(statek_x, statek_y, STATEK_WIDTH, STATEK_HEIGHT);
        if (hit_idx == 1) {
            // Wariant A: blokada wejścia w obiekt (cofnięcie do poprzedniej pozycji)
        	new_x = (float)old_x;
            new_y = (float)old_y;

            // Wariant B: sygnalizacja kontaktu na LCD
            BSP_LCD_SelectLayer(LCD_BACKGROUND_LAYER);
            sprintf(napis, "KOLIZJA: %d   ", hit_idx);
            BSP_LCD_DisplayStringAtLine(3, (uint8_t*)napis);
        } else {
            BSP_LCD_SelectLayer(LCD_BACKGROUND_LAYER);
            BSP_LCD_DisplayStringAtLine(3, (uint8_t*)"BRAK KOLIZJI  ");
            new_x = (uint16_t)statek_x;
            new_y = (uint16_t)statek_y;
        }
        BSP_LCD_SelectLayer(LCD_BACKGROUND_LAYER);
        sprintf(napis, "Statek X:%3d ", new_x);
        BSP_LCD_DisplayStringAtLine(1, (uint8_t*)napis);
        sprintf(napis, "Statek Y:%3d ", new_y);
        BSP_LCD_DisplayStringAtLine(2, (uint8_t*)napis);


        // Przesuniecie przeszkod w dol ekranu
		for (int i = 0; i < MAX_OBSTACLES; i++) {
			Erase_Obstacle(&Obstacle_list[i]);
			Obstacle_list[i].y = Obstacle_list[i].y + 2.0f;

			if (Obstacle_list[i].y > SCREEN_HEIGHT) {
				Obstacle_list[i].y = -OBSTACLE_HEIGHT;
				int tor = rand() % 6;
				while (tor == ostatni_tor) {
					tor = rand() % 6;
				}
				ostatni_tor = tor;

				Obstacle_list[i].x = tor * 40;
			}

			Draw_Obstacle(&Obstacle_list[i]);
		}

		// Przesuniecie statku na gornej warstwie
		if (new_x != old_x || new_y != old_y) {
			Erase_Statek(old_x, old_y);
			old_x = new_x;
			old_y = new_y;
		}
		Draw_Statek(old_x, old_y);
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 360;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */


// Funkcja pomocnicza konwertująca RGB888 (3 bajty) na RGB565 (16 bitów)



/* USER CODE END 4 */

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM6 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */
	if (htim->Instance == TIM2) {
		DisplayFlag = 1;
	}
  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM6)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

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
