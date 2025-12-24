---
pagetitle: Release Notes for B-U585I-IOT02 BSP Drivers
lang: en
---
::: {.row}
::: {.col-sm-12 .col-lg-4}

::: {.card .fluid}
::: {.sectione .dark}
<center>
# **Release Notes for B-U585I-IOT02 BSP Drivers**
Copyright &copy; 2020 STMicroelectronics\
    
[![ST logo](_htmresc/st_logo.png)](https://www.st.com){.logo}
</center>
:::
:::

# License

This software component is licensed by ST under BSD 3-Clause license, the "License"; You may not use this component except in 
compliance with the License. You may obtain a copy of the License at:
<center>
[https://opensource.org/licenses/BSD-3-Clause](https://opensource.org/licenses/BSD-3-Clause)
</center>

# Purpose

These drivers provide a set of functions to manage:

- LEDs, push-button, joystick and COM ports
- OctoSPI NOR Flash memory
- OctoSPI PSRAM memory
- Camera
- Motion sensors (Acc, Gyro and Magno)
- Environmental sensors (Temperature, Humidity and Pressure)
- Audio IN

*Note that b_u585i_iot02_conf_template.h file must be copied in user application as
b_u585i_iot02_conf.h with optional configuration update.*

:::

::: {.col-sm-12 .col-lg-8}
# Update History

::: {.collapse}
<input type="checkbox" id="collapse-section2" checked aria-hidden="true">
<label for="collapse-section2" aria-hidden="true">__V0.2.0 / 03-November-2020__</label>
<div>			

## Main Changes

__Second Alpha__ release of __B-U585I-IOT02__ BSP drivers in line with STM32Cube BSP drivers development guidelines (UM2298)

- [CAMERA] Add support of camera
- [OSPI] Add support of PSRAM memory
- [AUDIO] Add support of Audio In using MDF peripheral
- Fix Misra-c 2012 warnings
- Minor general updates

## Dependencies

This software release is compatible with:

-   BSP common drivers __V7.0.0__ or above
-   STM32U5xx HAL drivers __V0.5.0__

</div>
:::

::: {.collapse}
<input type="checkbox" id="collapse-section1" aria-hidden="true">
<label for="collapse-section1" aria-hidden="true">__V0.1.0 / 10-July-2020__</label>
<div>			

## Main Changes

__First Alpha__ release of __B-U585I-IOT02__ BSP drivers in line with STM32Cube BSP drivers development guidelines (UM2298)

## Dependencies

This software release is compatible with:

-   BSP common drivers __V7.0.0__ or above
-   STM32U5xx HAL drivers __V0.5.0__

## Limitations

- OctoSPI SRAM memory is not supported
- Camera is not supported
- Audio IN is not supported

</div>
:::

:::
:::

<footer class="sticky">
For complete documentation on <mark>STM32 Microcontrollers</mark> ,
visit: [[www.st.com](http://www.st.com/STM32)]{style="font-color: blue;"}
</footer>
