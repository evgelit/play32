# Getting Started

Play32 targets the STM32F401. The API is provided in headers under `Src/include`; add that directory to the compiler's include search path and include only the peripheral headers your application uses.

```c
#include "rcc.h"
#include "gpiox.h"
#include "timx.h"
```

The public API is implemented with `static inline` accessors generated from X-Macro peripheral descriptions. There is no separate HAL library to link for these accessors. Examples in `Src/examples` include their own startup code, linker script, and CMake configuration.

## Minimal timer and GPIO setup

This example follows the project's documented TIM2 setup pattern. It enables the relevant clocks, reads back clock-enable state to synchronize the bus, configures PB3 as an output, and starts TIM2.

```c
play32_rcc_set_gpio_b_enable(PLAY32_RCC_SWITCH_ENABLED);
(void)play32_rcc_get_gpio_b_enable();

play32_rcc_set_timer_2_enable(PLAY32_RCC_SWITCH_ENABLED);
(void)play32_rcc_get_timer_2_enable();

play32_gpiox_set_mode3(PLAY32_GPIOB, PLAY32_GPIOx_MODER_MODE_OUTPUT);

play32_timx_set_auto_reload_preload_enable(PLAY32_TIM2, PLAY32_TIMx_SWITCH_ENABLED);
play32_timx_set_auto_reload_register(PLAY32_TIM2, 999UL);
play32_timx_set_prescaler(PLAY32_TIM2, 83UL);
play32_timx_trigger_update_generation(PLAY32_TIM2);
play32_timx_clear_update_interrupt_flag(PLAY32_TIM2);
play32_timx_set_counter_enable(PLAY32_TIM2, PLAY32_TIMx_SWITCH_ENABLED);
```

The timer values above are the values in the repository README example; actual timer frequency depends on the configured timer clock. Configure GPIO alternate functions and peripheral clocks as required by the selected peripheral and board.

## Build and hardware setup

There is no top-level build project in the `master` branch. Each example directory has its own `CMakeLists.txt`, linker script, and startup file. Read that example's README for clock assumptions, pin assignments, and wiring before building or connecting hardware.

See [Examples](Examples.md) for links to each guide, or [Doxygen API Reference](Doxygen-API-Reference.md) for all documented fields and accessors.
