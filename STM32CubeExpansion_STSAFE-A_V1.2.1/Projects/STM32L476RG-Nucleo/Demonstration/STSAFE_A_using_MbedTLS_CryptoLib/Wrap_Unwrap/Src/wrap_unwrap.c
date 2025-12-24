/**
  ******************************************************************************
  * @file    wrap_unwrap.c
  * @author  SMD application team
  * @version V3.1.1
  * @brief   Wrap unwrap use case using STSAFE-A and MbedTLS cryptographic library.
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
#include <string.h>

#include "stm32l4xx_nucleo.h"
#ifdef HAL_UART_MODULE_ENABLED
#include <stdio.h>
#endif /* HAL_UART_MODULE_ENABLED */

#include "stsafea_interface_conf.h"
#ifdef MCU_PLATFORM_INCLUDE
#include MCU_PLATFORM_INCLUDE
#endif /* MCU_PLATFORM_INCLUDE */

#include "stsafea_core.h"


#define STS_CHK(ret, f)                     if ((ret) == 0) { (ret) = (f); }
#define ENVELOPE_SIZE                       (8*60)   /* non-zero multiple of 8 bytes; max 480(=8*60) */
#define WRAP_RESPONSE_SIZE                  (ENVELOPE_SIZE + 8) /* Local Envelope response data is 8-bytes longer than the working key (see User Manual). */

#define GET_TICK()                          HAL_GetTick()

#ifdef HAL_UART_MODULE_ENABLED
static uint8_t idx = 0;
#endif /* HAL_UART_MODULE_ENABLED */

int32_t wrap_unwrap(StSafeA_Handle_t* handle, uint8_t slot);
static uint8_t GenerateUnsignedChallenge(StSafeA_Handle_t* handle, uint16_t size, uint8_t* random);


/************************ Generate Unsigned Bytes Array ************************/
static uint8_t GenerateUnsignedChallenge(StSafeA_Handle_t* handle, uint16_t size, uint8_t* random)
{
  STSAFEA_UNUSED_PTR(handle);

  if (random == NULL)
  {
    return (1);
  }

  uint16_t i;

  srand(GET_TICK());

  for (i = 0U; i < size; i++)
  {
    random[i] = (uint8_t)((uint16_t)rand() % 256U);
  }

  random[0] &= 0x7FU;

  return (0);
}


/*************************** Wrap Unwrap Envelope ************************/
int32_t wrap_unwrap(StSafeA_Handle_t* handle, uint8_t slot)
{
  int32_t StatusCode = 0;
  uint8_t Random[ENVELOPE_SIZE];

#ifdef HAL_UART_MODULE_ENABLED
  idx = 0;
  printf("\n\r\n\rWrap/unwrap local envelope demonstration:");
#endif /* HAL_UART_MODULE_ENABLED */

  /* Declare, define and allocate memory for Wrap Local Envelope */
#if (STSAFEA_USE_OPTIMIZATION_SHARED_RAM)
  StSafeA_LVBuffer_t LocalEnvelope;
#else
  StSafeA_LVBuffer_t LocalEnvelope;
  uint8_t data_LocalEnvelope [WRAP_RESPONSE_SIZE] = {0};
  LocalEnvelope.Length = WRAP_RESPONSE_SIZE;
  LocalEnvelope.Data = data_LocalEnvelope;
#endif /* STSAFEA_USE_OPTIMIZATION_SHARED_RAM */

  /* Generate random */
#ifdef HAL_UART_MODULE_ENABLED
  printf("\n\r %d. Generate local envelope (random data) of %d bytes", ++idx, ENVELOPE_SIZE);
  printf("\n\r    => Use StSafeA_WrapLocalEnvelope API");
#endif /* HAL_UART_MODULE_ENABLED */

  STS_CHK(StatusCode, (int32_t)GenerateUnsignedChallenge(handle, ENVELOPE_SIZE, &Random[0]));

#ifdef HAL_UART_MODULE_ENABLED
  printf("\n\r %d. Wrap local envelope", ++idx);
  printf("\n\r    => Use StSafeA_WrapLocalEnvelope API");
#endif /* HAL_UART_MODULE_ENABLED */

  /* Wrap local envelope using key slot as argument */
  STS_CHK(StatusCode, (int32_t)StSafeA_WrapLocalEnvelope(handle, slot, &Random[0], ENVELOPE_SIZE, &LocalEnvelope,
                                                         STSAFEA_MAC_HOST_CMAC, STSAFEA_ENCRYPTION_COMMAND));

  if (StatusCode == 0) 
  {
#if (STSAFEA_USE_OPTIMIZATION_SHARED_RAM)
    /* Store Wrapped Local Envelope */
    uint8_t data_WrappedEnvelope[WRAP_RESPONSE_SIZE];
    (void)memcpy(data_WrappedEnvelope, LocalEnvelope.Data, LocalEnvelope.Length);
    LocalEnvelope.Data = data_WrappedEnvelope;
#endif /* STSAFEA_USE_OPTIMIZATION_SHARED_RAM */

    /* Declare, define and allocate memory for Unwrap Local Envelope */
#if (STSAFEA_USE_OPTIMIZATION_SHARED_RAM)
    StSafeA_LVBuffer_t UnwrappedEnvelope;
#else
    StSafeA_LVBuffer_t UnwrappedEnvelope;
    uint8_t data_UnwrappedEnvelope [ENVELOPE_SIZE] = {0};
    UnwrappedEnvelope.Length = ENVELOPE_SIZE;
    UnwrappedEnvelope.Data = data_UnwrappedEnvelope;
#endif /* STSAFEA_USE_OPTIMIZATION_SHARED_RAM */

#ifdef HAL_UART_MODULE_ENABLED
  printf("\n\r %d. Unrap local envelope", ++idx);
  printf("\n\r    => Use StSafeA_UnwrapLocalEnvelope API");
#endif /* HAL_UART_MODULE_ENABLED */

    /* Unwrap local envelope using key in slot as argument */
    STS_CHK(StatusCode, (int32_t)StSafeA_UnwrapLocalEnvelope(handle, slot, LocalEnvelope.Data,
                                                             LocalEnvelope.Length, &UnwrappedEnvelope,
                                                             STSAFEA_MAC_HOST_CMAC, STSAFEA_ENCRYPTION_RESPONSE));

#ifdef HAL_UART_MODULE_ENABLED
    printf("\n\r %d. Verify unwrap local envelope is identical to initial generated envelope", ++idx);
#endif /* HAL_UART_MODULE_ENABLED */
    if ((StatusCode == 0) && (memcmp(&Random[0], &UnwrappedEnvelope.Data[0], ENVELOPE_SIZE) != 0))
    {
      StatusCode = (int32_t)~0U;
    }
  }

#ifdef HAL_UART_MODULE_ENABLED
  printf("\n\r %d. Local envelope Local envelope demonstration result (0x0 means success): 0x%x", ++idx, (int)StatusCode);
#endif /* HAL_UART_MODULE_ENABLED */

  return (StatusCode);
}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
