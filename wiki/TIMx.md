# General-Purpose Timers (TIM2–TIM5)

**Headers:** `timx.h`, `timx_types.h`

The shared TIMx interface covers the STM32F401 general-purpose timers TIM2–TIM5. The register descriptions and accessors cover:

- Control, slave-mode, interrupt/DMA, status, and event-generation registers.
- Counter, prescaler, and auto-reload values.
- Four capture/compare channels, including channel mode and output enables.
- DMA burst configuration and trigger remapping.

Timer frequency depends on the timer input clock and APB prescaler configuration. Set the prescaler and auto-reload values from the actual timer clock, generate an update event when required to load buffered values, and clear status flags using the documented hardware-specific accessor.

Examples:

- [TIM2 polling delay](https://github.com/evgelit/play32/blob/master/Src/examples/01_blinky_tim2/README.md)
- [TIM2_CH1 PWM with TIM3 delays](https://github.com/evgelit/play32/blob/master/Src/examples/02_pwm_breathing_led/README.md)

See [Doxygen API Reference](Doxygen-API-Reference.md) for timer-instance and channel-specific accessor names.
