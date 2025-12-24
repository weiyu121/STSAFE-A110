/**
 @page X-CUBE-CRYPTOLIB organization

 @verbatim
 ************************** (C) COPYRIGHT 2017 STMicroelectronics ****************************
 * @file    STM32_Cryptographic/readme.txt 
 * @author  SMD Application Team
 * @version V1.1.0
 * @date    18-September-2019
 * @brief   Description of X-CUBE-CRYPTOLIB organization.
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

X-CUBE-CRYPTO-V3 package can be downloaded at following link:
https://www.st.com/en/embedded-software/x-cube-crypto-v3.html

Copy files from Fw_Crypto folder into X-CUBE-CRYPTOLIB package like following:
    - Library files (.a, .lib, ...) shall be placed through Lib folder
    - Include files shall be placed through MCU family folder (Example: STM32L4/Inc)

Example for Nucleo-L476RG (STM32L476RG):
----------------------------------------
1. Copy all library files (.a, .lib, ...) from following path through X-CUBE-CRYPTOLIB package
   STM32CubeExpansion_Crypto_Vx.y.z\Fw_Crypto\STM32L4\Middlewares\ST\STM32_Cryptographic\Lib
   to following path through STSAFE-A1xx package
   STM32CubeExpansion_STSAFE-A_Vx.y.z\Middlewares\ST\STM32_Cryptographic\Lib

2. Copy "Inc" folder located at following path through X-CUBE-CRYPTOLIB package
   STM32CubeExpansion_Crypto_Vx.y.z\Fw_Crypto\STM32L4\Middlewares\ST\STM32_Cryptographic
   to following path through STSAFE-A100 package
   STM32CubeExpansion_STSAFE-A_Vx.y.z\Middlewares\ST\STM32_Cryptographic\STM32L4


 * <h3><center>&copy; COPYRIGHT STMicroelectronics</center></h3>
 */
