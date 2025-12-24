---
pagetitle: Release Notes for STM32U5xx CMSIS
lang: en
header-includes: <link rel="icon" type="image/x-icon" href="_htmresc/favicon.png" />
---

::: {.row}
::: {.col-sm-12 .col-lg-4}

<center>
# Release Notes for <mark>\ STM32U5xx CMSIS </mark>
Copyright &copy; 2020\ STMicroelectronics\
    
[![ST logo](_htmresc/st_logo_2020.png)](https://www.st.com){.logo}
</center>

# __License__

This software component is licensed by ST under BSD 3-Clause license, the "License";
You may not use this component except in compliance with the License. You may obtain a copy of the License at:
<center>
[https://opensource.org/licenses/BSD-3-Clause](https://opensource.org/licenses/BSD-3-Clause)
</center>

:::

::: {.col-sm-12 .col-lg-8}

# __Update History__

::: {.collapse}
<input type="checkbox" id="collapse-section6" checked aria-hidden="true">
<label for="collapse-section5" checked aria-hidden="true">__V0.6.0 /  03-November-2020__</label>
<div>

## Main Changes 

-   Beta 2 version of bits and registers definition aligned with RM0456 (STM32U5 reference manual)
-   Add DELAYBLOCK Base adresses and instances 
-   Add LPTIM_ICR_DIEROKCF define
-   Add TAMP_IER_ITAMP12IE, TAMP_IER_ITAMP13IE, TAMP_SR_ITAMP12F, TAMP_SR_ITAMP13F, TAMP_MISR_ITAMP12MF, TAMP_MISR_ITAMP13MF, TAMP_SMISR_ITAMP12MF, TAMP_SMISR_ITAMP13MF, TAMP_SCR_CITAMP12F and TAMP_SCR_CITAMP13F defines
-   Rename LPGPIOA instance to LPGPIO1
-   Rename LPTIM_ISR_CC1 define to LPTIM_ISR_CC1IF
-   Rename LPTIM_ISR_CC2 define to LPTIM_ISR_CC2IF 
-   Rename LPTIM_ISR_CC1O define to LPTIM_ISR_CC1OF
-   Rename LPTIM_ISR_CC2O define to LPTIM_ISR_CC2OF
-   Rename LPTIM_ICR_CC2OFCF define to LPTIM_ICR_CC2OCF
-   Remove FLASH_SECCR_RDERRIE, FLASH_SECWM1R2_PCROP1_PSTRT and FLASH_SECWM1R2_PCROP1EN defines
-   Remove Bit definition for OCTOSPI_VER, OCTOSPI_ID, OCTOSPI_ID_ID and OCTOSPI_MID registers
-   Remove OTFDEC_ISR_ENCEIF and OTFDEC_ICR_ENCEIF defines


</div>
:::

::: {.collapse}
<input type="checkbox" id="collapse-section5" aria-hidden="true">
<label for="collapse-section5" checked aria-hidden="true">__V0.5.0 /  10-July-2020__</label>
<div>

## Main Changes

-   Beta 1 version of bits and registers definition aligned with RM0456 (STM32U5 reference manual)
-   Add PWR_CR1_SRAM1PD, PWR_CR1_SRAM2PD, PWR_CR1_SRAM3PD and PWR_CR1_SRAM4PD bit definitions in PWR_CR1 register
-   Add ADC_AWD2CR_AWD2CH_x (x: 20..23) bit definitions in ADC_AWD2CR register
-   Add ADC_AWD3CR_AWD2CH_x (x: 20..23) bit definitions in ADC_AWD3CR register 
-   Add TIM_ECR_IBLK bit definition in TIM_ECR register
-   Add AES_CR_KEYPROT, AES_CR_KSHAREID, AES_CR_KMOD_0 and AES_CR_KEYSEL bit definitions in AES_CR register
-   Add I2C_CR1_FMP bit definition in I2C_CR1 register
-   Add RCFGLOCKR register to DMA_TypeDef
-   Add DMA_CFCR_TOF bit definition to DMA_CFCR register
-   Add DMA_CSR_TOF bit definition to DMA_CSR register
-   Add DMA_CCR_TOIE bit definition to DMA_CCR register
-   Add RCC_CFGR2_AHB1DIS, RCC_CFGR2_AHB2DIS1, RCC_CFGR2_AHB2DIS2, RCC_CFGR2_APB1DIS and RCC_CFGR2_APB2DIS bit definition in RCC_CFGR2 register
-   Add RCC_CFGR3_AHB3DIS and RCC_CFGR3_APB3DIS bit definition in RCC_CFGR3 register
-   Add RCC_AHB1ENR_SRAM1EN, RCC_AHB2ENR1_SRAM2EN, RCC_AHB2ENR1_SRAM3EN and RCC_AHB3ENR_SRAM4EN bit definitions
-   Add TAMP_CR1_ITAMP12E and TAMP_CR1_ITAMP13E bit definitions in TAMP_CR1 register
-   Add TAMP_CR2_BKBLOCK bit definition in TAMP_CR2 register
-   Add TAMP_CR3_ITAMP12NOER and TAMP_CR3_ITAMP13NOER bit definitions in TAMP_CR3 register
-   Remove OPAMP1_CSR_OPA_RANGE define and OPAMP1_CSR register bit definitions
-   Remove ADC_CFGR1_JQM and ADC_CFGR1_JQDIS defines in ADC_CFGR register
-   Remove USART_AUTOCR_TECLREN bit definition in USART_AUTOCR register
-   Remove DTS_IRQn in IRQn_Type enum
-   Remove RTC_ICSR_ALRAWF and RTC_ICSR_ALRBWF defines in RTC_ICSR register
-   Remove SAES TypeDef, instances and register bit definitions
-   Remove LPGPIO_TypeDef structure
-   Rename LPGPIO1 instance to LPGPIOA
-   Rename MDF_Block_TypeDef structure to MDF_Filter_TypeDef
-   Rename MDF1_Block_x instance to MDF1_Filterx (x: 0..5)
-   Rename ADF1_Block_0 instance to ADF1_Filter0
-   Rename ADC2 instance to ADC4
-   Rename ADC1_COMMON instance to ADC12_COMMON
-   Rename DCACHE instance to DCACHE1
-   Rename GPDMA channels to GPDMA1
-   Rename LPDMA channels to LPDMA1
-   Rename RCC_AHB2RSTR_OSPIMRST define to RCC_AHB2RSTR_OCTOSPIMRST
-   Rename MDF_CKGCR_TRG_x define to MDF_CKGCR_TRGSRC_x (x: 0..3) in MDF/ADF_CKGCR register
-   Rename ADC_IER_EOCAL / ADC_IER_LDORDY defines to ADC_IER_EOCALIE / ADC_IER_LDORDYIE in ADC_IER register
-   Rename ADC1 to ADC12 in GTZC bit definitions
-   Rename CFGLOCK register to CFGLOCK1 in GTZC_MPCBB_TypeDef
-   Rename AHB2 registers to AHB2 registers 1, and AHB4 registers to AHB2 registers 2 in RCC_TypeDef
-   Rename DCACHE_FCR_BSYENDF / DCACHE_FCR_ERRF / DCACHE_FCR_CMDENDF defines to DCACHE_FCR_CBSYENDF / DCACHE_FCR_CERRF / DCACHE_FCR_CCMDENDF
-   Rename OR register to ERCFGR in TAMP_TypeDef
-   Rename TAMP_OR_VCOREMEN in old TAMP_OR register to TAMP_ERCFGR0 in new TAMP_ERCFGR register
-   Rename TAMP_SECCFGR_SMKLOCK define to TAMP_SECCFGR_BHKLOCK in TAMP_SECCFGR register
-   Update I2C4 secure base address value 
</div>
:::

::: {.collapse}
<input type="checkbox" id="collapse-section4" aria-hidden="true">
<label for="collapse-section4" aria-hidden="true">__V0.4.0 /  17-April-2020__</label>
<div>

## Main Changes

-   Alpha 4 version of bits and registers definition aligned with RM0456 (STM32U5 reference manual)
-   Merge CMSIS devices files related to STM32U575xxQ / STM32U585xxQ devices into STM32U575xx / STM32U585xx ones 
      - Remove header, linker and startup files related to STM32U575xxQ / STM32U585xxQ devices
-   Add PSSI and SDMMC2 secure instances
-   Add Delay Block (DLYB) registers and bit definitions
-   Add OCTOSPI_DCR1_DLYBYP bit definition
-   Remove OCTOSPI_DCR1_CKCSHT, OCTOSPI_WPCCR_SIOO and OCTOSPI_WCCR_SIOO bit definitions
-   Update OCTOSPIM_R_BASE_S base address
-   Update bit definitions for FLASH and FLASH_REG peripherals in GTZC_TZIC
-   Update PWR_WUSCR_CWUF bit definition
-   Update SYSCFG_RSSCMDR_RSSCMD bit definition
-   Rename SYSCFG_CFGR2_SEL bit definition to SYSCFG_CFGR2_SPL
-   Update RCC bit definitions for OTGFS, OCTOSPI1, OCTOSPI2, OCTOSPIM, FSMC and LPGPIO1 peripherals
-   Remove RCC_CICR_LSECSSC and RCC_APB1RSTR2_DTSRST bit definitions
</div>
:::

::: {.collapse}
<input type="checkbox" id="collapse-section3" aria-hidden="true">
<label for="collapse-section3" aria-hidden="true">__V0.3.0 /  21-February-2020__</label>
<div>

## Main Changes

-   Alpha 3 version of Bit and registers definition aligned with the STM32U5 reference manual
-   Add GCC startup and linker files
-   Update EWARM linker files of TrustZone Enabled configuration as follows:
      - Flash bank1 is secure
	  - Flash bank2 is non-secure
	  - SRAM1 and SRAM2 are secure
	  - SRAM3 is non-secure
-   Add OPAMP_Common_TypeDef and COMP_Common_TypeDef register structures
-   Add TSC registers and bit definitions
-   Fix USB OTG_FS base address
-   Update ADC, GTZC, PWR, DMA, MDF and OPAMP bit definitions
</div>
:::

::: {.collapse}
<input type="checkbox" id="collapse-section2"  aria-hidden="true">
<label for="collapse-section2"  aria-hidden="true">__V0.2.0 /  20-December-2019__</label>
<div>

## Main Changes

-   Alpha 2 version of Bit and registers definition aligned with the STM32U5 reference manual
-   Update ADC bits definition
-   Add USB OTG registers and bits definition
</div>
:::

::: {.collapse}
<input type="checkbox" id="collapse-section1" aria-hidden="true">
<label for="collapse-section1" aria-hidden="true">__V0.1.0 /  06-December-2019__</label>
<div>

## Main Changes

-   **End of validation release for __STM32U585/575__ devices**

-   Initial version of Bit and registers definition aligned with the STM32U5 reference manual
-   Support of stm32u585xx, stm32u585xxq, stm32u575xx and stm32u575xxq:
      - Add "stm32u585xx.h" , "stm32u585xxq.h", "stm32u575xx.h" and "stm32u575xxq.h" files
      - Add startup files "startup_stm32u585xx.s", "startup_stm32u585xxq.s", "startup_stm32u575xx.s" and "startup_stm32u575xxq.s" for EWARM and MDK-ARM toolchains
      - Add part numbers list to stm32u5xx.h header file:
        - STM32U575xx: STM32U575ZIT6,  STM32U575QII6,  STM32U575VIT6,  STM32U575RIT6,  STM32U575CIT6,  STM32U575AII6,  STM32U575CIU6
        - STM32U585xx: STM32U585ZIT6,  STM32U585QII6,  STM32U585VIT6,  STM32U585RIT6,  STM32U585CIT6,  STM32U585AII6,  STM32U585CIU6
        - STM32U575xxQ: STM32U575ZIT6Q, STM32U575QII6Q, STM32U575VIT6Q, STM32U575RIT6Q, STM32U575CIT6Q, STM32U575AII6Q, STM32U575CIU6Q, STM32U575OIU6Q
        - STM32U585xxQ: STM32U585ZIT6Q, STM32U585QII6Q, STM32U585VIT6Q, STM32U585RIT6Q, STM32U585CIT6Q, STM32U585AII6Q, STM32U585CIU6Q, STM32U585OIU6Q
      - Add EWARM linker files for all devices for legacy and for TrustZone based application
      - Add MDK-ARM linker files for all devices only for TrustZone based application

- **Registers and bit field definitions updates**:
  - Initial version of bit definition aligned with STM32U5 RM
</div>
:::

:::
:::

<footer class="sticky">
For complete documentation on STM32 Microcontrollers </mark> ,
visit: [[www.st.com/stm32](http://www.st.com/stm32)]{style="font-color: blue;"}
</footer>
