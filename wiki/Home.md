# Play32 HAL Wiki

Play32 is a lightweight, type-safe, zero-overhead hardware abstraction layer for the STM32F401. This wiki is based on the public headers and Doxygen configuration on the [`master` branch](https://github.com/evgelit/play32/tree/master).

## Start here

- [Getting Started](Getting-Started.md) — include the headers and initialize peripherals.
- [Register Access Model](Register-Access-Model.md) — understand the generated accessors and hardware access modes.
- [Doxygen API Reference](Doxygen-API-Reference.md) — generate and browse the complete register and accessor reference.
- [Examples](Examples.md) — overview of the four example applications.

## Peripheral guides

| Guide | Header(s) | Scope |
| --- | --- | --- |
| [RCC](RCC.md) | `rcc.h`, `rcc_types.h` | Clocks, resets, oscillators, and peripheral enables |
| [PWR](PWR.md) | `pwr.h`, `pwr_types.h` | Voltage scaling, low-power modes, and wakeup |
| [FLASH](FLASH.md) | `flash.h`, `flash_types.h` | Flash wait states, programming controls, and status |
| [GPIO](GPIOx.md) | `gpiox.h`, `gpiox_types.h` | Pin modes, alternate functions, and atomic I/O |
| [SYSCFG](SYSCFG.md) | `syscfg.h`, `syscfg_types.h` | EXTI port routing and system configuration |
| [EXTI](EXTI.md) | `exti.h`, `exti_types.h` | External interrupt and event lines |
| [NVIC](NVIC.md) | `nvic.h` | Cortex-M4 interrupt vectors and priorities |
| [Timers](TIMx.md) | `timx.h`, `timx_types.h` | TIM2–TIM5 counters, PWM, capture/compare, and flags |
| [USART](USART.md) | `usart.h`, `usart_types.h` | USART1, USART2, and USART6 |
| [SPI and I2S](SPI-and-I2S.md) | `spi.h`, `spi_types.h` | SPI1–SPI4 and I2S2–I2S3 |
| [I2C](I2C.md) | `i2c.h`, `i2c_types.h` | I2C1–I2C3 |
| [IWDG](IWDG.md) | `iwdg.h`, `iwdg_types.h` | Independent watchdog |

The Doxygen input is limited to `Src/include`; consult the example READMEs and [Examples](Examples.md) for board setup and wiring.
