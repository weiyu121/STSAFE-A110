/**
  ******************************************************************************
  * @file    hardware_rng.c
  * @author  MCD Application Team
  * @version V1.6.0
  * @date    13-December-2018
  * @brief   mbedtls entropy data generator using the HAL_RNG API.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT(c) 2017 STMicroelectronics</center></h2>
  *
  * Licensed under MCD-ST Liberty SW License Agreement V2, (the "License");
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

#if !defined(MBEDTLS_CONFIG_FILE)
#include "mbedtls/config.h"
#else
#include MBEDTLS_CONFIG_FILE
#endif


#ifdef MBEDTLS_ENTROPY_HARDWARE_ALT

#include "main.h"
#include <string.h>
#include "stsafea_core.h"
#include "mbedtls/entropy_poll.h"
#include "mbedtls/entropy.h"


#ifndef HAL_RNG_MODULE_ENABLED

#endif /* HAL_RNG_MODULE_ENABLED */

#ifdef HAL_RNG_MODULE_ENABLED
extern RNG_HandleTypeDef RngHandle;
#else
extern StSafeA_Handle_t stsafea_handle;

#endif /* HAL_RNG_MODULE_ENABLED */

int mbedtls_hardware_poll( void *Data, unsigned char *Output, size_t Len, size_t *oLen )
{
	UNUSED(Data);

  if (Output == NULL)
  {
    Error_Handler();
  }

#ifdef HAL_RNG_MODULE_ENABLED

  uint32_t index;
  uint32_t randomValue;

  for (index = 0; index < Len/4U; index++)
  {
    if (HAL_RNG_GenerateRandomNumber(&RngHandle, &randomValue) == HAL_OK)
    {
      *oLen += 4U;
      (void)memset(&(Output[index * 4U]), (int)randomValue, 4);
    }
    else
    {
      Error_Handler();
    }
  }

#else

  StSafeA_LVBuffer_t randomValue;  

#if (!STSAFEA_USE_OPTIMIZATION_SHARED_RAM)  
uint8_t randomVal [MBEDTLS_ENTROPY_MAX_GATHER];
randomValue.Data=randomVal;
randomValue.Length=MBEDTLS_ENTROPY_MAX_GATHER;

#endif    

/*  
  StSafeA_LVBuffer_t SignR, SignS;
#if (!STSAFEA_USE_OPTIMIZATION_SHARED_RAM)
  uint8_t data_SignR [STSAFEA_XYRS_ECDSA_SHA256_LENGTH];
  SignR.Length = STSAFEA_XYRS_ECDSA_SHA256_LENGTH;
  SignR.Data = data_SignR;
  uint8_t data_SignS [STSAFEA_XYRS_ECDSA_SHA256_LENGTH];
  SignS.Length = STSAFEA_XYRS_ECDSA_SHA256_LENGTH;
  SignS.Data = data_SignS;
#endif
*/
  
  
  
  /*StSafeA_LVBuffer_t TrueRandom;
  TrueRandom.Data = random;
  return ((uint8_t)StSafeA_GenerateRandom(handle, STSAFEA_EPHEMERAL_RND, size, &TrueRandom, STSAFEA_MAC_NONE));*/

  if (STSAFEA_OK == StSafeA_GenerateRandom(&stsafea_handle, STSAFEA_EPHEMERAL_RND, Len, &randomValue, STSAFEA_MAC_NONE))
  {
    *oLen = randomValue.Length;
    memcpy(Output, randomValue.Data, *oLen);
                
                
  }
  else
  {
    Error_Handler();
  }

#endif  /* HAL_RNG_MODULE_ENABLED */

  return 0;
}
#endif /* MBEDTLS_ENTROPY_HARDWARE_ALT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
