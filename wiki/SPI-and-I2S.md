# SPI and I2S

**Headers:** `spi.h`, `spi_types.h`

The shared SPI interface covers SPI1–SPI4, plus I2S2/I2S3 and their extended blocks. The documented register map includes control, status, data, CRC, I2S configuration, and I2S prescaler registers.

Configuration fields cover master/slave operation, baud-rate prescaling, 8- and 16-bit frames, Motorola/TI protocols, software or hardware NSS, DMA requests, and I2S audio mode. CRC status flags have hardware-specific clear behavior.

Set the peripheral clock, GPIO alternate functions, and protocol parameters to match the connected device. The header defines register-level accessors; it does not provide a transaction queue or device-specific driver.

See [Doxygen API Reference](Doxygen-API-Reference.md) for instance-specific fields and accessors.
