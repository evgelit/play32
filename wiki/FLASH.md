# Flash Interface

**Headers:** `flash.h`, `flash_types.h`

The FLASH interface describes the STM32F401 embedded Flash memory control and status registers. The documented API includes:

- Read wait-state latency and ART accelerator prefetch/instruction/data cache controls.
- Write-only key registers for unlocking the Flash and option-byte interfaces.
- Sector and mass erase controls, programming parallelism, and option-byte protection.
- Status and error flags with hardware-specific clear operations.

Flash programming and erase operations can affect firmware contents and option-byte configuration. Follow the STM32F401 reference manual's key sequence, voltage, alignment, and protection requirements; do not treat these registers as ordinary RAM.

See [Doxygen API Reference](Doxygen-API-Reference.md) for field definitions and access semantics.
