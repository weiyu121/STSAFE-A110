/**
 @page All use cases application to show STSAFE-A use cases usage

 @verbatim
 ************************** (C) COPYRIGHT 2021 STMicroelectronics ****************************
 * @file    All_Use_Cases/B-U585I-IOT02A/readme.txt 
 * @author  SMD Application Team
 * @brief   Description of the STSAFE-A all use cases application.
 *********************************************************************************************
 * @attention
 *
 * <h2><center>&copy; COPYRIGHT 2017 STMicroelectronics</center></h2>
 *
 * Licensed under ST MYLIBERTY SOFTWARE LICENSE AGREEMENT (the "License");
 * You may not use this file except in compliance with the License.
 * You may obtain a copy of the License at:
 *
 *        http://www.st.com/myliberty
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied,
 * AND SPECIFICALLY DISCLAIMING THE IMPLIED WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE, AND NON-INFRINGEMENT.
 *
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 *********************************************************************************************
 @endverbatim

@par Application Description 

This application illustrates all use cases through STSAFE-A secure element.
    - The main features is all use cases.
    - B-U585I-IOT02A's LED7 can be used to monitor the application status:
       * LEDs are ON when all use cases runs successfully.
       * LEDs are toggling 10 times when all use cases fails.

@note Care must be taken when using HAL_Delay(), this function provides accurate delay (in milliseconds)
      based on variable incremented in SysTick ISR. This implies that if HAL_Delay() is called from
      a peripheral ISR process, then the SysTick interrupt must have higher priority (numerically lower)
      than the peripheral interrupt. Otherwise the caller ISR process will be blocked.
      To change the SysTick interrupt priority you have to use HAL_NVIC_SetPriority() function.
      
@note The application needs to ensure that the SysTick time base is always set to 1 millisecond
      to have correct HAL operation.


@par Directory contents

 - Inc/config_mbedtls.h                      Configuration header for Mbed TLS cryptographic library
 - Inc/all_use_cases.h                       Header for all_use_cases.c module
 - Inc/stm32u5xx_hal_conf.h                  HAL Configuration file
 - Inc/stm32u5xx_it.h                        Header for stm32u5xx_it.c
 - Inc/stsafe_a_crypto_conf.h                Header for STSAFE-A cryptographic library interface

 - Src/all_use_cases.c                       All use cases program
 - Src/main.c                                Main program
 - Src/stm32u5xx_hal_msp.c                   stm32u5xx MSP configuration file 
 - Src/stm32u5xx_it.c                        Interrupt handlers
 - Src/stsafe_a_bus.c                        STSAFE-A I2C bus interface for stm32u5xx
 - Src/stsafe_a_crypto_conf.c                STSAFE-A cryptographic library interface
 - Src/system_stm32u5xx.c                    CMSIS Cortex-M4 device peripheral access layer system source file

@par Hardware and Software environment

  - This application runs on stm32u5xx devices.
    
  - This application has been tested with STMicroelectronics B-U585I-IOT02A boards;
    It can be easily tailored to any other supported device 
    and development board.  

@note
Before using the application, execute pairing application to ensure that host mac key & host cipher
key has been generated

@par How to use it ? 

In order to make the program work, you must do the following :
 - Open the project using EWARM toolchain
 - If you are using STSAFE-A110 with SPL03 profile, comment "#define STSAFE_SPL02_PROFILE" line inside "secret establishment.c" file
 - Rebuild all files and load your image into target memory
 - Press B-U585I-IOT02A board's user button to start the all use cases process

 * <h3><center>&copy; COPYRIGHT STMicroelectronics</center></h3>
 */
