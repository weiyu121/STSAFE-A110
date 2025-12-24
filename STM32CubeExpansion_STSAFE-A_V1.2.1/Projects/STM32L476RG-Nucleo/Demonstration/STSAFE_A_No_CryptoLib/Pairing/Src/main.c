/**
  ******************************************************************************
  * @file    main.c
  * @author  SMD Application Team
  * @version V3.3.0
  * @brief   Main program body.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2015 STMicroelectronics</center></h2>
  *
  * Licensed under ST Liberty SW License Agreement V2, (the "License");
  * You may not use this file except in compliance with the License.
  * You may obtain a copy of the License at:
  *
  *        www.st.com/software_license_agreement_liberty_v2
  *
  * Unless required by applicable law or agreed to in writing, software
  * distributed under the License is distributed on an "AS IS" BASIS,
  * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  * See the License for the specific language governing permissions and
  * limitations under the License.
  *
  ******************************************************************************
  */


/* Includes ------------------------------------------------------------------*/

#include <stdlib.h>
#include "stm32l4xx_nucleo.h"
#include "pairing.h"

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void Error_Handler(void);

/* Private function ----------------------------------------------------------*/

int main(void)
{
  uint8_t i;
  uint8_t status_code;
  StSafeA_Handle_t stsafea_handle;
  /* STSAFE MW requires a data buffer to send/receive bytes ove the bus.
     For memory optimization reasons it's up to the application to allocate it,
     so that the application can deallocate it when STSAFE services are not required anymore */
  uint8_t a_rx_tx_stsafea_data [STSAFEA_BUFFER_MAX_SIZE];

  /* MCU Configuration----------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  (void)HAL_Init();

  /* Configure the system clock */
  SystemClock_Config();

  /* Configure LED2 */
  (void)BSP_LED_Init(LED2);

  /* Configure BUTTON_USER */
  (void)BSP_PB_Init(BUTTON_USER, BUTTON_MODE_GPIO);

  /* Create STSAFE-A's handle */
  status_code = (uint8_t)StSafeA_Init(&stsafea_handle, a_rx_tx_stsafea_data);

#ifdef HAL_UART_MODULE_ENABLED
  /* Configure Virtual COM */
  COM_InitTypeDef COM_Init = {9600, UART_WORDLENGTH_8B , COM_STOPBITS_1, COM_PARITY_NONE, COM_HWCONTROL_NONE};
  (void)BSP_COM_Init(COM1, &COM_Init);

  setbuf(stdout, NULL); /* no buffering for file handle */

  if (status_code == 0U)
  {
    printf("\n\r\n\r\n\r\n\rSTSAFE-A1xx initialized successfully\n\r");
  }
  else
  {
    printf("\n\r\n\r\n\r** STSAFE-A1xx NOT initialized. ** \n\r");
  }
#endif /* HAL_UART_MODULE_ENABLED */

  /* Infinite loop */
  while (status_code == 0U)
  {
    /* Wait for push BUTTON_USER */
    
#ifdef HAL_UART_MODULE_ENABLED
  printf("\n\rPlease PUSH User button to start \n\r");  
#endif /* HAL_UART_MODULE_ENABLED */
    
    while ((uint8_t)BSP_PB_GetState(BUTTON_USER) == BUTTON_RELEASED) {};

    (void)BSP_LED_Off(LED2);

    if (pairing(&stsafea_handle) == 0)
    {
      (void)BSP_LED_On(LED2);
      
#ifdef HAL_UART_MODULE_ENABLED
  printf("\n\r\n\rPairing succeeded \n\r");
#endif /* HAL_UART_MODULE_ENABLED */

    }
    else
    {

#ifdef HAL_UART_MODULE_ENABLED
  printf("\n\r\n\rPairing Failed \n\r");
#endif /* HAL_UART_MODULE_ENABLED */

      for (i = 0U; i < 10U; i++)
      {
        (void)BSP_LED_Toggle(LED2);
        HAL_Delay(100);
      }
    }
  }

  for (i = 0U; i < 10U; i++)
  {
    (void)BSP_LED_Toggle(LED2);
    HAL_Delay(100);
  }

  return (0);
}

/** System Clock Configuration
*/
void SystemClock_Config(void)
{

  RCC_OscInitTypeDef RCC_OscInitStruct;
  RCC_ClkInitTypeDef RCC_ClkInitStruct;

  /**Initializes the CPU, AHB and APB busses clocks
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 10;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;

  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /**Initializes the CPU, AHB and APB busses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                                |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }

  /**Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /**Configure the Systick interrupt time
  */
  (void)HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq()/1000U);

  /**Configure the Systick
  */
  HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);

  /* SysTick_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(SysTick_IRQn, 0, 0);
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @param  None
  * @retval None
  */
void Error_Handler(void)
{
  /* User can add his own implementation to report the HAL error return state */
  for ( ; ; ) 
  {
  }
}

#ifdef USE_FULL_ASSERT

/**
  * @brief Reports the name of the source file and the source line number
  * where the assert_param error has occurred.
  * @param file: pointer to the source file name
  * @param line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t* file, uint32_t line)
{
  /* User can add his own implementation to report the file name and line number,
    ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
}
#endif /* USE_FULL_ASSERT */



/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
