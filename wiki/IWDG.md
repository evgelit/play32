# Independent Watchdog (IWDG)

**Headers:** `iwdg.h`, `iwdg_types.h`

IWDG provides access to the STM32F401 independent watchdog's key, prescaler, reload, and status registers. The typed API documents:

- Key commands to unlock configuration, reload the counter, and start the watchdog.
- Prescaler choices from divide-by-4 through divide-by-256.
- The 12-bit reload value (0–4095).
- Hardware synchronization status flags (`PVU` and `RVU`).

The watchdog uses the low-speed internal oscillator, so timeout calculations depend on its actual frequency and the selected prescaler/reload value. Starting the IWDG is a hardware state change; confirm the intended timeout and refresh strategy before enabling it.

See [Doxygen API Reference](Doxygen-API-Reference.md) for command constants and field definitions.
