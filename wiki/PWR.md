# Power Control (PWR)

**Headers:** `pwr.h`, `pwr_types.h`

PWR exposes the STM32F401 power-control register map and typed field accessors. The documented controls include:

- Voltage regulator scaling and the `VOSRDY` ready status.
- Stop and Standby low-power controls, wakeup/standby flags, and the `WKUP` (`PA0`) pin.
- Programmable Voltage Detector (PVD) thresholds and backup-domain write protection (`DBP`).

PWR is on APB1. Enable its peripheral clock through RCC before using the PWR accessors. Consult the device reference manual before changing voltage scaling, entering low-power modes, or modifying backup-domain protection.

See [Doxygen API Reference](Doxygen-API-Reference.md) for the register fields and typed values.
