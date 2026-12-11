# Doxygen API Reference

The canonical detailed reference is generated from the Doxygen comments in `Src/include`. The Doxygen configuration is in [`Doxyfile`](https://github.com/evgelit/play32/blob/master/Doxyfile) on `master`.

From the repository root, run:

```sh
doxygen Doxyfile
```

With the checked-in configuration, HTML output is written beneath `docs/html`; open `docs/html/index.html` in a browser. The configuration names the project Play32, takes input recursively from `Src/include`, enables macro expansion and preprocessing, and extracts all documented items.

## What is documented

The reference covers the peripheral register maps, bit positions and masks, typed enumerations, and generated inline accessors. Its input is the public include directory; board wiring, example build steps, and application-level initialization are described in the example READMEs instead.

## Source header index

| Peripheral | Header files |
| --- | --- |
| RCC | [`rcc.h`](https://github.com/evgelit/play32/blob/master/Src/include/rcc.h), [`rcc_types.h`](https://github.com/evgelit/play32/blob/master/Src/include/rcc_types.h) |
| PWR | [`pwr.h`](https://github.com/evgelit/play32/blob/master/Src/include/pwr.h), [`pwr_types.h`](https://github.com/evgelit/play32/blob/master/Src/include/pwr_types.h) |
| FLASH | [`flash.h`](https://github.com/evgelit/play32/blob/master/Src/include/flash.h), [`flash_types.h`](https://github.com/evgelit/play32/blob/master/Src/include/flash_types.h) |
| GPIO | [`gpiox.h`](https://github.com/evgelit/play32/blob/master/Src/include/gpiox.h), [`gpiox_types.h`](https://github.com/evgelit/play32/blob/master/Src/include/gpiox_types.h) |
| SYSCFG | [`syscfg.h`](https://github.com/evgelit/play32/blob/master/Src/include/syscfg.h), [`syscfg_types.h`](https://github.com/evgelit/play32/blob/master/Src/include/syscfg_types.h) |
| EXTI | [`exti.h`](https://github.com/evgelit/play32/blob/master/Src/include/exti.h), [`exti_types.h`](https://github.com/evgelit/play32/blob/master/Src/include/exti_types.h) |
| NVIC | [`nvic.h`](https://github.com/evgelit/play32/blob/master/Src/include/nvic.h) |
| TIMx | [`timx.h`](https://github.com/evgelit/play32/blob/master/Src/include/timx.h), [`timx_types.h`](https://github.com/evgelit/play32/blob/master/Src/include/timx_types.h) |
| USART | [`usart.h`](https://github.com/evgelit/play32/blob/master/Src/include/usart.h), [`usart_types.h`](https://github.com/evgelit/play32/blob/master/Src/include/usart_types.h) |
| SPI / I2S | [`spi.h`](https://github.com/evgelit/play32/blob/master/Src/include/spi.h), [`spi_types.h`](https://github.com/evgelit/play32/blob/master/Src/include/spi_types.h) |
| I2C | [`i2c.h`](https://github.com/evgelit/play32/blob/master/Src/include/i2c.h), [`i2c_types.h`](https://github.com/evgelit/play32/blob/master/Src/include/i2c_types.h) |
| IWDG | [`iwdg.h`](https://github.com/evgelit/play32/blob/master/Src/include/iwdg.h), [`iwdg_types.h`](https://github.com/evgelit/play32/blob/master/Src/include/iwdg_types.h) |
