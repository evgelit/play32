# Examples

The `master` branch contains four STM32F401 example projects. Each example directory has its own CMake configuration, linker script, startup file, and README with detailed setup instructions.

| Example | Demonstrates | Guide |
| --- | --- | --- |
| `01_blinky_tim2` | GPIOB output, TIM2 polling delay, and atomic pin toggle | [README](https://github.com/evgelit/play32/blob/master/Src/examples/01_blinky_tim2/README.md) |
| `02_pwm_breathing_led` | TIM2_CH1 PWM on PA0 and TIM3 delay timing | [README](https://github.com/evgelit/play32/blob/master/Src/examples/02_pwm_breathing_led/README.md) |
| `03_usart_tx` | USART2 transmission on PA2/PA3 using a 25 MHz HSE | [README](https://github.com/evgelit/play32/blob/master/Src/examples/03_usart_tx/README.md) |
| `04_i2c_rm3100_magnetometer` | I2C1 RM3100 sensor reads and USART2 telemetry | [README](https://github.com/evgelit/play32/blob/master/Src/examples/04_i2c_rm3100_magnetometer/README.md) |

Read the relevant guide before wiring hardware: the examples use different clock configurations, pins, and external components. See [Getting Started](Getting-Started.md) for the header-based API pattern.
