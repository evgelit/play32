# Reset and Clock Control (RCC)

**Headers:** `rcc.h`, `rcc_types.h`

RCC configures the clock tree and controls peripheral resets and clock gating. The Play32 definitions cover the STM32F401 RCC register map, typed field values, and generated accessors.

The documented register groups include:

- Oscillator and PLL control/status, including HSE, HSI, LSE, LSI, main PLL, and I2S PLL.
- System clock source selection, AHB/APB prescalers, and MCO outputs.
- Clock-ready interrupts and backup-domain/RTC clock selection.
- Peripheral reset, clock enable, and low-power clock enable registers across AHB1, AHB2, APB1, and APB2.

Enable the relevant peripheral clock before accessing that peripheral's registers. The project examples read the clock-enable field back after setting it to synchronize the bus write.

See the [RCC headers](https://github.com/evgelit/play32/tree/master/Src/include) and [Doxygen API Reference](Doxygen-API-Reference.md) for exact field names and legal values.
