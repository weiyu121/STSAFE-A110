/**
 @page Pairing application to show STSAFE-A pairing usage

 @verbatim
 ************************** (C) COPYRIGHT 2017 STMicroelectronics ****************************
 * @file    Pairing/STM32L476RG-Nucleo/readme.txt 
 * @author  SMD Application Team
 * @brief   Description of the STSAFE-A pairing application.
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

This application illustrates the pairing of an STSAFE-A secure element with STM32 MCU.
    - The main features is the STSAFE-A pairing with local STM32 MCU. 
      Pairing consist to populate host keys (MAC & cipher) into STSAFE-A and store it and the end of
      the STM32 MCU's flash memory.
      By default, these keys are "well known values" (preprocessor _FORCE_DEFAULT_KEYS_ flag used).
      Pairing is one time operation and is successfull only if STSAFE-A's host key slot are virgin.
      In case STSAFE-A is already populated, scenario will not flash the MCU memory in order to
      overwrite the keys.
      If flashing keys through MCU memory is necessary, scenario needs to be executed with
      preprocessor _FORCE_DEFAULT_FLASH_ flag.

	  CAUTION In the field, these keys must be generated randomly by the local STM32 MCU; If these keys
      are cleared, It'll be impossible to recover it.

    - NUCLEO-L4xxxx's LED2 or X-NUCLEO-STSAFE-A expansion's LED3 can be used to monitor the application status:
       * LEDs are ON when pairing runs successfully.
       * LEDs are toggling 10 times when pairing fails.

@note Care must be taken when using HAL_Delay(), this function provides accurate delay (in milliseconds)
      based on variable incremented in SysTick ISR. This implies that if HAL_Delay() is called from
      a peripheral ISR process, then the SysTick interrupt must have higher priority (numerically lower)
      than the peripheral interrupt. Otherwise the caller ISR process will be blocked.
      To change the SysTick interrupt priority you have to use HAL_NVIC_SetPriority() function.
      
@note The application needs to ensure that the SysTick time base is always set to 1 millisecond
      to have correct HAL operation.


@par Directory contents

 - Inc/pairing.h                             Header for pairing.c module
 - Inc/stm32l4xx_hal_conf.h                  HAL Configuration file
 - Inc/stm32l4xx_it.h                        Header for stm32l4xx_it.c

 - Src/main.c                                Main program
 - Src/pairing.c                             Pairing program
 - Src/stm32l4xx_hal_msp.c                   STM32L4xx MSP configuration file 
 - Src/stm32l4xx_it.c                        Interrupt handlers
 - Src/stsafe_a_bus.c                        STSAFE-A I2C bus interface for STM32L4xx
 - Src/system_stm32l4xx.c                    CMSIS Cortex-M4 device peripheral access layer system source file

@par Hardware and Software environment

  - This application runs on STM32L4xxxx devices.
    
  - This application has been tested with STMicroelectronics NUCLEO-L476RG Rev C-03 boards and
    X-NUCLEO-STSAFE-A expansion board; It can be easily tailored to any other supported device 
    and development board.  

Table 1. Pairing application implementation on NUCLEO-L476RG
/*** Platform ***|************* Implementation **************************|***** Configuration *****\
****************************************************************************************************
|    Firmware    | The Pairing program is located at 0x08000000.         |                         |
|                | The routines are executed from the Flash memory.      |                         |
\**************************************************************************************************/

Following picture illustrates the situation in program memory:

 Top Flash Memory address /-------------------------------------------\  FLASH BEGIN
                          |                                           |
                          |                                           |
                          |                                           |
                          |                                           |
                          |                                           |
                          \-------------------------------------------/	 FLASH END

@par How to use it ? 

In order to make the program work, you must do the following :
 - Open your preferred toolchain
 - Rebuild all files and load your image into target memory
 - Run the application through NUCLEO board
 - Press NUCLEO board's user button to start the pairing process

 * <h3><center>&copy; COPYRIGHT STMicroelectronics</center></h3>
 */
