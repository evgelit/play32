# Nested Vectored Interrupt Controller (NVIC)

**Header:** `nvic.h`

The NVIC API describes the Cortex-M4 interrupt controller and STM32F401 external IRQ numbers. The header documents helpers to:

- Enable and disable an external peripheral interrupt vector.
- Set interrupt priorities using the STM32F401's four implemented priority bits (levels 0–15).
- Clear a vector's pending state.
- Globally enable or disable maskable interrupts.

Peripheral interrupt generation and NVIC delivery are separate: configure the peripheral's interrupt source and clear stale flags before enabling the corresponding NVIC vector. Global interrupt controls affect all maskable interrupts, so use them narrowly.

See [EXTI](EXTI.md) for GPIO/external line setup and [Doxygen API Reference](Doxygen-API-Reference.md) for vector definitions.
