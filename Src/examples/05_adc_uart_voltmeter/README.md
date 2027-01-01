# Example 05: High-Voltage DC UART Voltmeter (0–100.00 V, 25 MHz HSE)

Demonstrates analog-to-digital conversion using **`ADC1`** on pin **`PA0` (`ADC1_IN0`)** paired with a **31x external resistive voltage divider** (`0–100.00 V` input range) and **16x oversampling**, streaming formatted voltage measurements over **`USART2`** (`PA2`/`PA3`) at **1-second** intervals timed by **`TIM3`** on an **STM32F401** microcontroller using the **PLAY32 HAL**.

---

## What This Example Does

1. Enables the external **25 MHz HSE** crystal oscillator via `RCC` and switches **`SYSCLK`** (and `HCLK` / `PCLK1` / `PCLK2`) to `HSE` for stable ADC conversion and UART baud-rate timing.
2. Enables peripheral clocks for `GPIOA` (`AHB1`), `USART2` (`APB1`), `TIM3` (`APB1`), and `ADC1` (`APB2`), including read-back synchronization delays.
3. Configures **`PA0`** in **Analog mode** (with pull resistors disabled) for `ADC1_IN0`, and routes **`PA2`** (`TX`) and **`PA3`** (`RX` with internal pull-up) to **`USART2`** (`AF7`).
4. Configures **`ADC1`** with `ADCCLK = PCLK2 / 2` (`12.5 MHz`), **12-bit** resolution, right-aligned data, single-conversion software trigger (`SWSTART`), and **480-cycle** sampling on channel `0` to accommodate the high-impedance resistor divider.
5. Samples `PA0` **16 times** per reading, decimates the sum (`>> 2`) to **14-bit effective resolution** (~`6.24 mV/LSB` at `100 V`), scales the result to input millivolts (`000.00 V`), and transmits it over **`USART2`** every **1.0 second**.

---

## Hardware Setup & Wiring

### 1. 31x High-Voltage Resistor Divider (`PA0`)

Build a **31:1** voltage divider using three **100 kΩ (0.1%)** resistors in series on the high-voltage leg (to safely distribute voltage stress across multiple SMD packages) and one **10 kΩ (0.1%)** resistor to ground, plus a **100 nF** ceramic filter capacitor and **3.3 V Zener** clamp across `PA0`–`GND`:

```text
  V_in (0..100 V DC)──[ 100 kΩ ]──[ 100 kΩ ]──[ 100 kΩ ]────┬──> PA0 (ADC1_IN0)
                                                            │
                                                         [10 kΩ]  ||  [100 nF]  ||  [3.3V Zener]
                                                            │
  ground ───────────────────────────────────────────────────┴──> GND
```

| Divider Parameter | Value / Formula |
| :--- | :--- |
| **Top Resistance (`R_top`)** | `300 kΩ` (`3 × 100 kΩ`, 0.1% tolerance) |
| **Bottom Resistance (`R_bottom`)** | `10 kΩ` (0.1% tolerance) |
| **Division Ratio** | `(300 kΩ + 10 kΩ) / 10 kΩ` = **`31`** |
| **Full-Scale Input (`V_ADC = 3.30 V`)** | `3.30 V × 31` = **`102.30 V`** |
| **14-Bit Decimated Step Size** | `102300 mV / 16380` ≈ **`6.245 mV/LSB`** |

### 2. USB-to-TTL Serial Adapter (`PA2` / `PA3`)

| STM32F401 Pin | Pin Mode / AF | Peripheral Signal | External Connection |
| :---: | :--- | :--- | :--- |
| **`PA0`** | Analog (`MODER = 11`) | `ADC1_IN0` | Divider midpoint (`0–3.30 V`) |
| **`PA2`** | `AF7` | `USART2_TX` | USB-TTL **`RXD`** |
| **`PA3`** | `AF7` (Pull-Up) | `USART2_RX` | USB-TTL **`TXD`** |
| **`GND`** | — | Ground | Divider **`GND`** & USB-TTL **`GND`** |

---

## Clock, ADC & Serial Parameters

* **`SYSCLK` / `HCLK` / `PCLK1` / `PCLK2`:** `25 MHz` (external **HSE** crystal oscillator).
* **`ADC1` Configuration:**
   * **ADC Clock (`ADCCLK`):** `PCLK2 / 2 = 12.5 MHz` (`ADCPRE = 00`).
   * **Sample Time (`SMP0`):** `480` cycles (`38.4 µs` sampling window + `12` conversion cycles = `39.36 µs` per sample).
   * **Oversampling:** `16` conversions averaged with `2`-bit right shift (`14`-bit virtual range `0–16380`).
* **`USART2` Configuration:**
   * **Baud Rate:** `115200` bit/s (`BRR = round(25,000,000 / 115200) = 217 = 0x00D9` at 16x oversampling).
   * **Frame Format:** `8` data bits (`M = 0`), `1` stop bit (`STOP = 00`), no parity (`PCE = 0`).
* **`TIM3` (Interval Timer):**
   * **Prescaler (`PSC`):** `25000 - 1 = 24999` → `1 kHz` counter clock (`1 ms` tick).
   * **Sample Period (`ARR`):** `1000` ticks → `1.0 s` interval between readings.

---

## Expected Behavior

* Open any serial monitor (CLion Serial Monitor, PuTTY, Tera Term) on your adapter's `COM` port at **`115200` baud** (`8N1`).
* On startup, the banner prints once, followed by a calibrated voltage reading every **1.0 second**:
  ```text
  PLAY32 DC Voltmeter Ready (0-100.00 V, 31x Divider on PA0)
  V_in: 000.00 V
  V_in: 012.48 V
  V_in: 024.05 V
  V_in: 048.12 V
  ```