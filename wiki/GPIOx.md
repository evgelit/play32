# General-Purpose I/O (GPIO)

**Headers:** `gpiox.h`, `gpiox_types.h`

GPIOx provides typed accessors for the STM32F401 GPIO ports (`GPIOA`–`GPIOE` and `GPIOH`). Its documented API covers:

- Pin mode, output type, output speed, and pull-up/pull-down configuration.
- Input and output data registers.
- Atomic single-pin and bulk set/reset/toggle operations through `BSRR`.
- GPIO configuration locking and alternate-function selection through `AFRL` and `AFRH`.

Enable the corresponding GPIO port clock in RCC before configuration. Configure a pin's alternate function and electrical mode to match the peripheral and board wiring. The `BSRR` accessors support atomic output changes without a read-modify-write of `ODR`.

The [TIM2 PWM example](https://github.com/evgelit/play32/blob/master/Src/examples/02_pwm_breathing_led/README.md) shows alternate-function output configuration; [Doxygen API Reference](Doxygen-API-Reference.md) lists the available pin and field accessors.
