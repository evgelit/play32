<p align="center">
  <svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 64 64" width="64" height="64" fill="none">
    <g stroke="#0F172A" stroke-width="3.5" stroke-linecap="round">
      <line x1="22" y1="6" x2="22" y2="13"/>
      <line x1="32" y1="6" x2="32" y2="13"/>
      <line x1="42" y1="6" x2="42" y2="13"/>
      <line x1="22" y1="51" x2="22" y2="58"/>
      <line x1="32" y1="51" x2="32" y2="58"/>
      <line x1="42" y1="51" x2="42" y2="58"/>
      <line x1="6" y1="22" x2="13" y2="22"/>
      <line x1="6" y1="32" x2="13" y2="32"/>
      <line x1="6" y1="42" x2="13" y2="42"/>
      <line x1="51" y1="22" x2="58" y2="22"/>
      <line x1="51" y1="32" x2="58" y2="32"/>
      <line x1="51" y1="42" x2="58" y2="42"/>
    </g>
    <rect x="14" y="14" width="36" height="36" rx="7" fill="#0F172A"/>
    <path d="M27.5 23.5L41.5 32L27.5 40.5V23.5Z" fill="#38BDF8"/>
  </svg>
</p>

# Play32 HAL (STM32F401 CCU)

**Play32** is a lightweight, open-source, and completely free Hardware Abstraction Layer (HAL) for the STM32F401 microcontroller.

The project is built for the community with a core focus on **maximum performance (zero-cost abstractions)**, minimal binary footprint, and **strict Compile-time Type Safety** to eliminate register-level bugs before the code even runs.

## Key Features

- **X-Macro Architecture with Hardware-Aware Dispatch:** The entire register-level API is automatically generated from declarative tables with per-field hardware access modes (`SET_RMW`, `SET_DIRECT`, `SET_WO`, `CLEAR_RC_W0`, `CLEAR_RC_W1`, `RO`)—eliminating unnecessary bus reads and read-modify-write race conditions.
- **Strict Type Safety:** Every bit-field is bound to its own unique `enum` or `typedef`. No more accidental invalid masks or shift offsets.
- **Zero-Cost Abstractions:** Generated functions are defined as `static inline`. The compiler resolves them directly into atomic hardware memory instructions—performance matches pure CMSIS/register-level code.
- **Doxygen-Ready:** Full Doxygen annotations across register maps, bit offsets, masks, enumerations, and X-Macro generated inline accessors.
- **Interactive Structure:** Structured with `#pragma region` directives, ensuring clean, foldable, and human-readable source files inside modern IDEs.
- **Ultimate Freedom:** Distributed under the MIT License—use, modify, and distribute with no restrictions.

## Quick Start

Just include the peripheral header files into your application:

```c
#include "rcc.h"
#include "gpiox.h"
#include "timx.h"

void init_example(void) {
    // 1. Enable GPIOB and TIM2 peripheral clocks (+ dummy read for bus delay)
    play32_rcc_set_gpio_b_enable(PLAY32_RCC_SWITCH_ENABLED);
    (void)play32_rcc_get_gpio_b_enable();

    play32_rcc_set_timer_2_enable(PLAY32_RCC_SWITCH_ENABLED);
    (void)play32_rcc_get_timer_2_enable();

    // 2. Configure PB3 as push-pull output
    play32_gpiox_set_mode3(PLAY32_GPIOB, PLAY32_GPIOx_MODER_MODE_OUTPUT);

    // 3. Configure TIM2 period (ARR) and prescaler (PSC) via direct writes
    play32_timx_set_auto_reload_preload_enable(PLAY32_TIM2, PLAY32_TIMx_SWITCH_ENABLED);
    play32_timx_set_auto_reload_register(PLAY32_TIM2, 999UL); // 1000 clock cycles period
    play32_timx_set_prescaler(PLAY32_TIM2, 83UL);             // Clock frequency division by 84
    play32_timx_trigger_update_generation(PLAY32_TIM2);       // Load shadow registers (single STR)
    play32_timx_clear_update_interrupt_flag(PLAY32_TIM2);     // Atomic rc_w0 flag clear

    // 4. Start the timer counter
    play32_timx_set_counter_enable(PLAY32_TIM2, PLAY32_TIMx_SWITCH_ENABLED);
}
```

## Development Status

This project is actively under development. Core system, clock, power, Flash, I/O, interrupt, timer, serial, SPI/I2S, I2C, ADC, and watchdog modules (**RCC**, **PWR**, **FLASH**, **GPIO**, **SYSCFG**, **EXTI**, **NVIC**, **TIM2–TIM5**, **USART1/2/6**, **SPI1–SPI4 / I2S2–I2S3**, **I2C1–I2C3**, **ADC1**, and **IWDG**) are **100% complete and fully operational**, along with full Doxygen API documentation and hardware-verified examples. Work is currently ongoing to expand this architecture to the remaining periphery of the MCU.

- [x] **RCC (Reset and Clock Control): Fully Completed (100%)**
  - [x] Oscillator & PLL control and status (`CR`, `PLLCFGR`, `PLLI2SCFGR`, `SSCGR`)
  - [x] System clock routing, bus prescalers, and MCO outputs (`CFGR`, `DCKCFGR`)
  - [x] Clock interrupts & Backup domain / RTC clock control (`CIR`, `BDCR`, `CSR`)
  - [x] Peripheral resets, clock enables, and Sleep-mode gating (`AHB1RSTR`–`APB2RSTR`, `AHB1ENR`–`APB2ENR`, `AHB1LPENR`–`APB2LPENR`)
- [x] **PWR (Power Controller): Fully Completed (100%)**
  - [x] Voltage regulator scaling (`VOS` Scale 2/3) & `VOSRDY` status (`CR`, `CSR`)
  - [x] Deep-sleep `Stop` and `Standby` mode control, wakeup flags (`WUF`/`SBF`), and `WKUP` (`PA0`) pin enable
  - [x] Programmable Voltage Detector (`PVD`) thresholds & Backup domain write protection (`DBP`)
- [x] **FLASH (Embedded Flash Memory Interface): Fully Completed (100%)**
  - [x] Read wait-state latency (`0–15 WS`) and ART Accelerator™ Prefetch / Instruction / Data caches (`ACR`)
  - [x] Write-only unlock key registers (`KEYR`, `OPTKEYR`) and atomic `rc_w1` status/error flag clearing (`SR`)
  - [x] Sector/Mass erase, parallelism sizing (`PSIZE`), and Option Byte protection controls (`CR`, `OPTCR`)
- [x] **GPIO (General-Purpose I/O): Fully Completed (100%)**
  - [x] Port addressing & base peripheral mapping (`GPIOA`–`GPIOE`, `GPIOH`)
  - [x] Pin configuration & mode control (`MODER`, `OTYPER`, `OSPEEDR`, `PUPDR`)
  - [x] Atomic I/O data operations (`IDR`, `ODR`, `BSRR` single-bit and bulk set/reset/toggle)
  - [x] Configuration lock sequence & alternate functions (`LCKR`, `AFRL`, `AFRH`)
- [x] **SYSCFG, EXTI & NVIC (System Config & Interrupts): Fully Completed (100%)**
  - [x] Memory remap (`MEMRMP`), ADC noise reduction (`PMC`), and I/O compensation cell (`CMPCR`)
  - [x] `EXTI0`–`EXTI15` GPIO port multiplexers (`EXTICR1`–`EXTICR4`)
  - [x] External & internal interrupt/event masks, rising/falling triggers, software triggers (`SWIER`), and atomic `rc_w1` pending flag clearing (`PR`)
  - [x] Cortex-M4 `NVIC` vector table (`PLAY32_IRQn`), enable/disable, priority levels, and global interrupt controls
- [x] **TIM2–TIM5 (General-Purpose Timers): Fully Completed (100%)**
  - [x] Core structures, control logic, and atomic status flags (`CR1`, `CR2`, `SMCR`, `DIER`, `SR`, `EGR`)
  - [x] Counters, prescalers, auto-reload layout (`CNT`, `PSC`, `ARR`)
  - [x] All Capture/Compare channels (`CCR1`–`CCR4`, `CCMR1`, `CCMR2`, `CCER`)
  - [x] Advanced DMA Burst control and trigger remapping (`DCR`, `DMAR`, `OR`)
- [x] **USART (USART1, USART2, USART6): Fully Completed (100%)**
  - [x] APB1/APB2 peripheral addressing and register layout (`SR`, `DR`, `BRR`, `CR1`–`CR3`, `GTPR`)
  - [x] Atomic `rc_w0` status flag clearing (`RXNE`, `TC`, `LBD`, `CTS`) and direct `DR`/`BRR` writes
  - [x] Asynchronous, synchronous, hardware flow control (`RTS`/`CTS`), LIN, IrDA, Smartcard, and DMA triggers
- [x] **SPI / I2S (SPI1–SPI4, I2S2–I2S3, I2S2ext–I2S3ext): Fully Completed (100%)**
  - [x] APB1/APB2 peripheral addressing and full register map (`CR1`, `CR2`, `SR`, `DR`, `CRCPR`, `RXCRCR`, `TXCRCR`, `I2SCFGR`, `I2SPR`)
  - [x] Master/slave modes, baud rate prescalers (`BR[2:0]`), 8/16-bit frames, Motorola/TI protocols, software/hardware NSS, and DMA triggers
  - [x] Hardware CRC calculation (`CRCPR`, `RXCRCR`, `TXCRCR`) with atomic `rc_w0` `CRCERR` clearing and full I2S audio support
- [x] **I2C (I2C1, I2C2, I2C3): Fully Completed (100%)**
  - [x] APB1 peripheral addressing and register layout (`CR1`, `CR2`, `OAR1`, `OAR2`, `DR`, `SR1`, `SR2`, `CCR`, `TRISE`, `FLTR`)
  - [x] Standard Mode (`100 kHz`) and Fast Mode (`400 kHz`) timing (`CCR`, `TRISE`), analog/digital noise filters (`FLTR`), and SMBus/PEC controls
  - [x] Atomic `rc_w0` error flag clearing (`BERR`, `ARLO`, `AF`, `OVR`, `PECERR`, `TIMEOUT`, `SMBALERT`), 7/10-bit addressing, and DMA requests
- [x] **ADC (ADC1 & ADC Common): Fully Completed (100%)**
  - [x] APB2 peripheral addressing and full register map (`SR`, `CR1`, `CR2`, `SMPR1`, `SMPR2`, `JOFR1`–`JOFR4`, `HTR`, `LTR`, `SQR1`–`SQR3`, `JSQR`, `JDR1`–`JDR4`, `DR`, `CCR`)
  - [x] Configurable 12/10/8/6-bit resolution, per-channel sampling times (`3` to `480` cycles), regular/injected sequences, external timer/EXTI triggers, and DMA requests
  - [x] Atomic `rc_w0` status flag clearing (`AWD`, `EOC`, `JEOC`, `JSTRT`, `STRT`, `OVR`), analog watchdog thresholds, and internal `VREFINT` / `VBAT` / Temperature sensor controls
- [x] **IWDG (Independent Watchdog): Fully Completed (100%)**
  - [x] Dedicated ~32 kHz LSI hardware watchdog register map (`KR`, `PR`, `RLR`, `SR`)
  - [x] Write-only key commands (`0x5555` unlock, `0xAAAA` reload, `0xCCCC` start) via single `STR`
  - [x] Prescaler dividers (`/4` to `/256`), 12-bit reload counter (`0..4095`), and `PVU`/`RVU` synchronization flags
- [x] **Documentation & Examples:**
  - [x] Full Doxygen documentation across `RCC`, `PWR`, `FLASH`, `GPIOx`, `SYSCFG`, `EXTI`, `NVIC`, `TIMx`, `USART`, `SPI`, `I2C`, `ADC`, and `IWDG`
  - [x] `examples/01_blinky_tim2` — Hardware-tested LED chaser using `TIM2` polling
  - [x] `examples/02_pwm_breathing_led` — 1 kHz hardware PWM LED fade using `TIM2_CH1` and `TIM3`
  - [x] `examples/03_usart_tx` — Periodic serial transmission over `USART2` (`PA2`/`PA3`) clocked by 25 MHz `HSE`
  - [x] `examples/04_i2c_rm3100_magnetometer` — PNI RM3100 3-axis magnetometer readout over `I2C1` (`PB8`/`PB9`) with `USART2` output
  - [x] `examples/05_adc_uart_voltmeter` — High-voltage DC voltmeter (`0–100.00 V` via 31x divider on `PA0`) with 16x oversampling and `USART2` telemetry
- [ ] Remaining MCU periphery (`DMA`, `RTC`, `TIM1`, `TIM9–TIM11`, `WWDG`, `CRC`) — *In Progress*

## Extended Compatibility

Although **Play32** was engineered and hardware-verified around the **STM32F401** (`Cortex-M4`), its modular, per-peripheral header architecture makes most drivers directly compatible with other **STM32F4** family microcontrollers that share the same ST IP blocks:

| Compatibility Tier | Target MCUs | Details & Notes |
| :--- | :--- | :--- |
| **Drop-In Compatible (Near 100%)** | **`STM32F411`** *(e.g., Black Pill F411CE)*, **`STM32F401xB/C/D/E`** | Identical register memory maps and bitfields across `GPIOx`, `TIM2–TIM5`, `USART1/2/6`, `SPI1–SPI4 / I2S`, `I2C1–I2C3`, `ADC1`, `EXTI`, `SYSCFG`, `PWR`, and `IWDG`. Only `RCC` PLL limits (up to `100 MHz` on F411) and `FLASH` size/sector count differ slightly. |
| **Peripheral-Level Compatible** | **`STM32F405` / `STM32F407` / `STM32F412` / `STM32F429` / `STM32F446`** | Standard ST IP blocks (`GPIO`, `USART`, `SPI`, `I2C`, `TIM2–TIM5`, `ADC`, `EXTI`, `IWDG`) share the same register layouts and bit positions, allowing individual headers to be reused with minimal or zero modification (excluding extra instances like `ADC2/3` or `UART4/5`). |
| **Portable Architecture** | **Other `STM32` Cortex-M Families (`F0`, `F1`, `F3`, `G0`, `G4`, `L4`)** | Because each peripheral driver is decoupled into `<periph>_types.h` + `<periph>.h` X-Macro tables, porting to another STM32 family only requires updating base addresses and bitfield enums—application code stays unchanged. |

> **Tip:** Since every peripheral header is completely independent (`#include "gpiox.h"`, `#include "adc.h"`, etc.), you can freely mix individual **Play32** peripheral drivers into existing CMSIS or multi-MCU projects without pulling in unused dependencies.


## Generating Documentation

This codebase includes full Doxygen annotations with X-Macro expansion enabled (`MACRO_EXPANSION = YES`):

```bash
doxygen Doxyfile
```

Open `html/index.html` in any browser to browse the generated register reference manual.

## License

This project is licensed under the **MIT License**. It is completely free, open for any modification, and can be used in both commercial and private projects. We warmly welcome community contributions and Pull Requests!
