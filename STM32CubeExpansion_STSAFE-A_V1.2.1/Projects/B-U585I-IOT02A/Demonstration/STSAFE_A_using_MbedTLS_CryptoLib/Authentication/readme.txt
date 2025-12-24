/**
 @page Authentication application to show STSAFE-A authentication usage

 @verbatim
 ************************** (C) COPYRIGHT 2021 STMicroelectronics ****************************
 * @file    Authentication/B-U585I-IOT02A-Nucleo/readme.txt 
 * @author  SMD Application Team
 * @brief   Description of the STSAFE-A authentication application.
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

This application illustrates authentication use case using STSAFE-A secure element.
    - The main features is signature generation over a message digest using STSAFE-A secure element.
    - LED7 can be used to monitor the application status:
       * LEDs are ON when authentication runs successfully.
       * LEDs are toggling 10 times when authentication fails.

@note Care must be taken when using HAL_Delay(), this function provides accurate delay (in milliseconds)
      based on variable incremented in SysTick ISR. This implies that if HAL_Delay() is called from
      a peripheral ISR process, then the SysTick interrupt must have higher priority (numerically lower)
      than the peripheral interrupt. Otherwise the caller ISR process will be blocked.
      To change the SysTick interrupt priority you have to use HAL_NVIC_SetPriority() function.
      
@note The application needs to ensure that the SysTick time base is always set to 1 millisecond
      to have correct HAL operation.


@par Directory contents

 - Inc/authentication.h                      Header for authentication.c module
 - Inc/config_mbedtls.h                      Configuration header for Mbed TLS cryptographic library
 - Inc/stm32u5xx_hal_conf.h                  HAL Configuration file
 - Inc/stm32u5xx_it.h                        Header for stm32u5xx_it.c

 - Src/authentication.c                      Authentication program
 - Src/main.c                                Main program
 - Src/stm32u5xx_hal_msp.c                   STM32U5xx MSP configuration file 
 - Src/stm32u5xx_it.c                        Interrupt handlers 
 - Src/system_stm32u5xx.c                    CMSIS Cortex-M33 device peripheral access layer system source file

@par Hardware and Software environment

  - This application runs on STM32U5xxxx devices.
    
  - This application has been tested with STMicroelectronics B-U585I-IOT02A boards;
    It can be easily tailored to any other supported device 
    and development board.  

@par How to use it ? 

In order to make the program work, you must do the following :
 - Open the project using EWARM toolchain
 - Rebuild all files and load your image into target memory
 - Press B-U585I-IOT02A board's user button to start the authentication process

 * <h3><center>&copy; COPYRIGHT STMicroelectronics</center></h3>
 */
