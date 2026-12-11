# Inter-Integrated Circuit (I2C)

**Headers:** `i2c.h`, `i2c_types.h`

The I2C interface covers I2C1–I2C3 and their register maps for control, address, data, status, clock control, rise time, and filtering.

The documented controls include Standard/Fast Mode timing, analog and digital filters, SMBus/PEC features, 7- and 10-bit addressing, and DMA requests. Error/status flags use the clear semantics required by the hardware.

The API exposes register-level operations rather than a high-level bus transaction layer. Follow the STM32F401 reference manual's event and status-flag sequences, especially when clearing `ADDR` or error flags. Configure the GPIO pins for the correct I2C alternate function and open-drain operation, with suitable pull-ups.

The [RM3100 example](https://github.com/evgelit/play32/blob/master/Src/examples/04_i2c_rm3100_magnetometer/README.md) demonstrates I2C1 at 100 kHz on PB8/PB9.

See [Doxygen API Reference](Doxygen-API-Reference.md) for fields and accessor details.
