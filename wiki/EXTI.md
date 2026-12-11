# External Interrupt/Event Controller (EXTI)

**Headers:** `exti.h`, `exti_types.h`

EXTI provides interrupt and event control for external and internal lines. Its register descriptions include:

- Interrupt and event masks.
- Rising-edge and falling-edge trigger selection.
- Software interrupt/event generation through `SWIER`.
- Pending status flags with write-one-to-clear (`rc_w1`) semantics.

For GPIO-backed lines, first route each EXTI line to a GPIO port using [SYSCFG](SYSCFG.md). Configure the desired edge and unmask the interrupt or event, then configure and enable the matching vector in [NVIC](NVIC.md). Clear pending flags with the provided accessor, which follows the flag's hardware clear behavior.

See [Doxygen API Reference](Doxygen-API-Reference.md) for line-specific fields and accessors.
