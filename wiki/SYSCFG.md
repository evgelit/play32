# System Configuration Controller (SYSCFG)

**Headers:** `syscfg.h`, `syscfg_types.h`

SYSCFG contains system-level configuration fields, including:

- Memory remapping through `MEMRMP`.
- ADC noise-reduction and I/O compensation-cell controls.
- GPIO port selection for EXTI lines 0–15 through `EXTICR1`–`EXTICR4`.

SYSCFG is on APB2. Enable its RCC clock before configuring EXTI port routing. Select the input port for an EXTI line here, then configure the line's mask and edge trigger in EXTI.

See [EXTI](EXTI.md) and [Doxygen API Reference](Doxygen-API-Reference.md) for the related interfaces and exact field values.
