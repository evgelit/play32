# Example 04: PNI RM3100 3-Axis Magnetometer over I2C1

This example demonstrates bare-metal **I2C master communication** on the **STM32F401CC** using the **Play32 HAL** (`i2c.h`, `gpiox.h`, `rcc.h`, `timx.h`, and `usart.h`). It initializes **`I2C1`** at **100 kHz (Standard Mode)**, verifies the **PNI RM3100** geomagnetic sensor ID (`REVID = 0x22`), configures continuous 3-axis measurements, and streams signed 24-bit magnetic field readings (`X`, `Y`, `Z`) over **`USART2`** at **115200 baud**.

## Hardware Requirements & Wiring

- **Board:** STM32F401CC (Black Pill) running at default **16 MHz HSI**
- **Sensor:** PNI RM3100 3-Axis Magnetometer breakout (`3.3 V` logic)
- **Serial Monitor:** USB-to-TTL adapter connected to `USART2` (`115200 8-N-1`)

| STM32F401 Pin | Peripheral / Mode | External Connection | Notes |
| :---: | :--- | :--- | :--- |
| **`PB8`** | `I2C1_SCL` (`AF4`, Open-Drain) | RM3100 **`SCL`** | Add `4.7 kΩ` pull-up to `3.3 V` (internal pull-up also enabled) |
| **`PB9`** | `I2C1_SDA` (`AF4`, Open-Drain) | RM3100 **`SDA`** | Add `4.7 kΩ` pull-up to `3.3 V` (internal pull-up also enabled) |
| **`PA2`** | `USART2_TX` (`AF7`) | USB-TTL **`RX`** | Serial telemetry output (`115200` baud) |
| **`3.3 V`** | Power | RM3100 **`VCC` / `AVDD` / `DVDD`** | Strictly `3.3 V` (do not connect to `5 V`) |
| **`GND`** | Ground | RM3100 **`GND`**, **`SA0`**, **`SA1`** | `SA1=0, SA0=0` selects 7-bit I2C address **`0x20`** |

> **Note:** Ensure the RM3100 breakout is configured for **I2C mode** (on standard PNI/breakout boards, `SSN` tied low or the `I2C` solder jumper closed selects I2C over SPI).

## How It Works

1. **I2C1 Master Configuration (`100 kHz` @ `16 MHz` `PCLK1`):**
    - Configures `PB8` and `PB9` as Open-Drain `AF4` with pull-ups enabled.
    - Asserts and releases `SWRST` in `I2C1_CR1` to clear any stale `BUSY` bus state.
    - Sets `FREQ = 16 MHz`, `CCR = 80` (`16 MHz / (2 × 100 kHz)`), and `TRISE = 17` (`16 + 1`) before enabling `PE = 1`.
2. **STM32F4 I2C Event Sequence (`ADDR` & Single-Byte Read):**
    - Follows the exact RM0368 hardware flag-clearing sequences: reading `SR1` followed by `SR2` to clear `ADDR`, and disabling `ACK` *before* clearing `ADDR` on single-byte reads (`REVID` and `STATUS`) to emit a clean `NACK` + `STOP`.
3. **RM3100 Initialization & 24-Bit Data Parsing:**
    - Reads `REVID` (`0x36`) and verifies the expected `0x22` signature.
    - Writes `200` cycles (`0x00C8`, big-endian) to `CCX`, `CCY`, and `CCZ` (`0x04`–`0x09`), sets `TMRC = 0x96` (`~37 Hz`), and enables Continuous Measurement Mode (`CMM = 0x79`).
    - Polls `STATUS` (`0x34`) bit 7 (`DRDY`), bursts 9 bytes (`0x24`–`0x2C`), and sign-extends each 24-bit two's complement sample into `int32_t`.

## Expected Serial Output (`115200` Baud)

```text
[RM3100] Online! REVID=0x22
X=3412  Y=-1289  Z=8450
X=3405  Y=-1294  Z=8462
X=3418  Y=-1281  Z=8448
```
