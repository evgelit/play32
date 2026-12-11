# Universal Synchronous/Asynchronous Receiver/Transmitter (USART)

**Headers:** `usart.h`, `usart_types.h`

The USART interface supports USART1, USART2, and USART6. Documented register fields cover status/data, baud-rate configuration, control registers, and guard-time/prescaler configuration.

The available control fields include asynchronous and synchronous operation, hardware RTS/CTS flow control, LIN, IrDA, Smartcard, and DMA requests. Status flags use the access behavior specified for the hardware; data and baud-rate registers use direct writes where required.

Configure the USART clock, GPIO alternate functions, frame format, baud-rate divider, and status/data handling together. Baud-rate calculations depend on the peripheral clock and oversampling configuration.

See the [USART2 example](https://github.com/evgelit/play32/blob/master/Src/examples/03_usart_tx/README.md) and [Doxygen API Reference](Doxygen-API-Reference.md).
