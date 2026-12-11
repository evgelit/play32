/**
 * @file    main.c
 * @example 06_i2c_rm3100_magnetometer/main.c
 * @author  Eugene Litvin
 * @brief   PNI RM3100 3-axis magnetometer driver example over I2C1 (PB8/PB9) with USART2 output.
 *
 * @details Demonstrates:
 *          - Configuring I2C1 on PB8 (SCL) and PB9 (SDA) in Open-Drain AF4 at 100 kHz (16 MHz APB1).
 *          - Reading RM3100 REVID (0x36 -> expected 0x22) via repeated-start register read.
 *          - Configuring cycle count registers (CCX/CCY/CCZ = 200) and Continuous Measurement Mode (CMM).
 *          - Polling STATUS (0x34) DRDY bit and unpacking 24-bit signed X, Y, Z magnetic field values.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "include/rcc.h"
#include "include/gpiox.h"
#include "include/i2c.h"
#include "include/timx.h"
#include "include/usart.h"

/* Default 16 MHz HSI clock tree */
#define SYSCLK_HZ              (16000000UL)
#define PCLK1_HZ               (16000000UL)
#define PCLK1_MHZ              (16U)

/* I2C1 Standard Mode (100 kHz) timing for 16 MHz APB1:
 * CCR = PCLK1 / (2 * 100 kHz) = 16,000,000 / 200,000 = 80
 * TRISE = FREQ_MHz + 1 = 16 + 1 = 17 */
#define I2C1_CCR_100KHZ        (80U)
#define I2C1_TRISE_100KHZ      (17U)

/* USART2: 115200 baud @ 16 MHz PCLK1 */
#define USART2_BAUD_RATE       (115200UL)
#define USART2_BRR_VAL         ((uint16_t)((PCLK1_HZ + (USART2_BAUD_RATE / 2UL)) / USART2_BAUD_RATE))

/* TIM3: 1 kHz counter clock -> 1 ms tick */
#define TIM3_TICK_HZ           (1000UL)
#define TIM3_PRESCALER_VAL     ((SYSCLK_HZ / TIM3_TICK_HZ) - 1UL)

/* PNI RM3100 7-bit I2C Address (SA1=0, SA0=0 -> 0x20) & Register Map */
#define RM3100_I2C_ADDR        (0x20U)
#define RM3100_REG_POLL        (0x00U)
#define RM3100_REG_CMM         (0x01U)
#define RM3100_REG_CCX_MSB     (0x04U)
#define RM3100_REG_TMRC        (0x0BU)
#define RM3100_REG_MX2         (0x24U)
#define RM3100_REG_STATUS      (0x34U)
#define RM3100_REG_REVID       (0x36U)

#define RM3100_EXPECTED_REVID  (0x22U)
#define RM3100_STATUS_DRDY_MSK (0x80U)
#define RM3100_CMM_START_XYZ   (0x79U) /* START=1 (bit 0) + CMX/CMY/CMZ=1 (bits 4..6) */
#define RM3100_TMRC_37HZ       (0x96U) /* ~37 Hz update rate */
#define RM3100_CYCLE_COUNT     (200U)  /* Default 200 cycles (~75 LSB/uT gain) */

typedef struct {
    int32_t x;
    int32_t y;
    int32_t z;
} rm3100_data_t;

static void delay_ms(uint32_t ms) {
    if (ms == 0UL) {
        return;
    }
    play32_timx_set_counter(PLAY32_TIM3, 0UL);
    play32_timx_set_auto_reload_register(PLAY32_TIM3, ms);
    play32_timx_clear_update_interrupt_flag(PLAY32_TIM3);
    play32_timx_set_counter_enable(PLAY32_TIM3, PLAY32_TIMx_SWITCH_ENABLED);
    while (play32_timx_get_update_interrupt_flag(PLAY32_TIM3) != PLAY32_TIMx_FLAG_SET) {}
    play32_timx_set_counter_enable(PLAY32_TIM3, PLAY32_TIMx_SWITCH_DISABLED);
}

static void usart2_write(const char *data, size_t len) {
    for (size_t i = 0U; i < len; ++i) {
        while (play32_usart_get_transmit_data_register_empty(PLAY32_USART2) != PLAY32_USART_FLAG_SET) {}
        play32_usart_set_data(PLAY32_USART2, (uint8_t)data[i]);
    }
    while (play32_usart_get_transmission_complete(PLAY32_USART2) != PLAY32_USART_FLAG_SET) {}
}

static void usart2_write_i32(int32_t value) {
    char buf[12];
    size_t idx = 0U;
    uint32_t mag;

    if (value < 0L) {
        usart2_write("-", 1U);
        mag = (uint32_t)(-(value + 1L)) + 1UL;
    } else {
        mag = (uint32_t)value;
    }

    if (mag == 0UL) {
        usart2_write("0", 1U);
        return;
    }

    while (mag > 0UL) {
        buf[idx++] = (char)('0' + (mag % 10UL));
        mag /= 10UL;
    }
    while (idx > 0U) {
        usart2_write(&buf[--idx], 1U);
    }
}

static void usart2_write_hex8(uint8_t val) {
    static constexpr char hex[] = "0123456789ABCDEF";
    char out[2] = { hex[(val >> 4U) & 0x0FU], hex[val & 0x0FU] };
    usart2_write(out, 2U);
}

/**
 * @brief  Initializes I2C1 on PB8 (SCL) and PB9 (SDA) in 100 kHz Standard Mode.
 */
static void i2c1_init(void) {
    play32_rcc_set_gpio_b_enable(PLAY32_RCC_SWITCH_ENABLED);
    (void)play32_rcc_get_gpio_b_enable();

    play32_rcc_set_i2c_1_enable(PLAY32_RCC_SWITCH_ENABLED);
    (void)play32_rcc_get_i2c_1_enable();

    /* PB8 (SCL) & PB9 (SDA): Alternate Function AF4, Open-Drain, Pull-Up */
    play32_gpiox_set_mode8(PLAY32_GPIOB, PLAY32_GPIOx_MODER_MODE_ALTERNATIVE);
    play32_gpiox_set_mode9(PLAY32_GPIOB, PLAY32_GPIOx_MODER_MODE_ALTERNATIVE);
    play32_gpiox_set_output_type8(PLAY32_GPIOB, PLAY32_GPIOx_OTYPER_OUTPUT_OPEN_DRAIN);
    play32_gpiox_set_output_type9(PLAY32_GPIOB, PLAY32_GPIOx_OTYPER_OUTPUT_OPEN_DRAIN);
    play32_gpiox_set_pull_up_pull_down8(PLAY32_GPIOB, PLAY32_GPIOx_PUPDR_PULL_UP);
    play32_gpiox_set_pull_up_pull_down9(PLAY32_GPIOB, PLAY32_GPIOx_PUPDR_PULL_UP);
    play32_gpiox_set_alternate_function8(PLAY32_GPIOB, PLAY32_GPIOx_ALTERNATE_FUNCTION_AF_4);
    play32_gpiox_set_alternate_function9(PLAY32_GPIOB, PLAY32_GPIOx_ALTERNATE_FUNCTION_AF_4);

    /* Reset I2C1 peripheral to clear any locked BUSY state */
    play32_i2c_set_software_reset(PLAY32_I2C1, PLAY32_I2C_CR1_SOFTWARE_RESET_ASSERT);
    play32_i2c_set_software_reset(PLAY32_I2C1, PLAY32_I2C_CR1_SOFTWARE_RESET_RELEASE);

    /* Configure APB1 frequency (16 MHz), 100 kHz SCL clock, and TRISE (must be done while PE = 0) */
    play32_i2c_set_peripheral_clock_freq_mhz(PLAY32_I2C1, PCLK1_MHZ);
    play32_i2c_set_speed_mode(PLAY32_I2C1, PLAY32_I2C_CCR_SPEED_MODE_STANDARD);
    play32_i2c_set_clock_control(PLAY32_I2C1, I2C1_CCR_100KHZ);
    play32_i2c_set_rise_time(PLAY32_I2C1, I2C1_TRISE_100KHZ);

    /* Enable I2C1 peripheral */
    play32_i2c_set_peripheral_enable(PLAY32_I2C1, PLAY32_I2C_SWITCH_ENABLED);
}

/**
 * @brief  Writes a buffer of bytes to an I2C slave register.
 */
static bool i2c1_write_reg(uint8_t dev_addr, uint8_t reg_addr, const uint8_t *data, size_t len) {
    while (play32_i2c_get_busy(PLAY32_I2C1) == PLAY32_I2C_FLAG_SET) {}

    /* 1. Generate START and wait for SB = 1 */
    play32_i2c_set_start_generation(PLAY32_I2C1, PLAY32_I2C_SWITCH_ENABLED);
    while (play32_i2c_get_start_bit(PLAY32_I2C1) != PLAY32_I2C_FLAG_SET) {}

    /* 2. Send 7-bit slave address + Write bit (0) */
    play32_i2c_set_data(PLAY32_I2C1, (uint8_t)(dev_addr << 1U));
    while (play32_i2c_get_address_sent_matched(PLAY32_I2C1) != PLAY32_I2C_FLAG_SET) {
        if (play32_i2c_get_acknowledge_failure(PLAY32_I2C1) == PLAY32_I2C_FLAG_SET) {
            play32_i2c_clear_acknowledge_failure(PLAY32_I2C1);
            play32_i2c_set_stop_generation(PLAY32_I2C1, PLAY32_I2C_SWITCH_ENABLED);
            return false;
        }
    }
    /* Clear ADDR flag by reading SR1 followed by SR2 */
    (void)PLAY32_I2C1->SR1;
    (void)PLAY32_I2C1->SR2;

    /* 3. Send target register address */
    while (play32_i2c_get_tx_empty(PLAY32_I2C1) != PLAY32_I2C_FLAG_SET) {}
    play32_i2c_set_data(PLAY32_I2C1, reg_addr);

    /* 4. Send payload bytes */
    for (size_t i = 0U; i < len; ++i) {
        while (play32_i2c_get_tx_empty(PLAY32_I2C1) != PLAY32_I2C_FLAG_SET) {}
        play32_i2c_set_data(PLAY32_I2C1, data[i]);
    }

    /* 5. Wait for BTF = 1 and generate STOP */
    while (play32_i2c_get_byte_transfer_finished(PLAY32_I2C1) != PLAY32_I2C_FLAG_SET) {}
    play32_i2c_set_stop_generation(PLAY32_I2C1, PLAY32_I2C_SWITCH_ENABLED);
    return true;
}

/**
 * @brief  Reads `len` bytes starting from `reg_addr` using I2C Repeated-START.
 */
static bool i2c1_read_reg(uint8_t dev_addr, uint8_t reg_addr, uint8_t *buf, size_t len) {
    if (len == 0U) {
        return false;
    }

    while (play32_i2c_get_busy(PLAY32_I2C1) == PLAY32_I2C_FLAG_SET) {}

    /* Phase 1: Write register pointer */
    play32_i2c_set_start_generation(PLAY32_I2C1, PLAY32_I2C_SWITCH_ENABLED);
    while (play32_i2c_get_start_bit(PLAY32_I2C1) != PLAY32_I2C_FLAG_SET) {}

    play32_i2c_set_data(PLAY32_I2C1, (uint8_t)(dev_addr << 1U));
    while (play32_i2c_get_address_sent_matched(PLAY32_I2C1) != PLAY32_I2C_FLAG_SET) {
        if (play32_i2c_get_acknowledge_failure(PLAY32_I2C1) == PLAY32_I2C_FLAG_SET) {
            play32_i2c_clear_acknowledge_failure(PLAY32_I2C1);
            play32_i2c_set_stop_generation(PLAY32_I2C1, PLAY32_I2C_SWITCH_ENABLED);
            return false;
        }
    }
    (void)PLAY32_I2C1->SR1;
    (void)PLAY32_I2C1->SR2;

    while (play32_i2c_get_tx_empty(PLAY32_I2C1) != PLAY32_I2C_FLAG_SET) {}
    play32_i2c_set_data(PLAY32_I2C1, reg_addr);
    while (play32_i2c_get_byte_transfer_finished(PLAY32_I2C1) != PLAY32_I2C_FLAG_SET) {}

    /* Phase 2: Repeated START + Read address */
    play32_i2c_set_acknowledge_enable(PLAY32_I2C1, PLAY32_I2C_SWITCH_ENABLED);
    play32_i2c_set_start_generation(PLAY32_I2C1, PLAY32_I2C_SWITCH_ENABLED);
    while (play32_i2c_get_start_bit(PLAY32_I2C1) != PLAY32_I2C_FLAG_SET) {}

    play32_i2c_set_data(PLAY32_I2C1, (uint8_t)((dev_addr << 1U) | 0x01U));
    while (play32_i2c_get_address_sent_matched(PLAY32_I2C1) != PLAY32_I2C_FLAG_SET) {}

    if (len == 1U) {
        /* Single-byte read per RM0368: clear ACK before clearing ADDR, then generate STOP */
        play32_i2c_set_acknowledge_enable(PLAY32_I2C1, PLAY32_I2C_SWITCH_DISABLED);
        (void)PLAY32_I2C1->SR1;
        (void)PLAY32_I2C1->SR2;
        play32_i2c_set_stop_generation(PLAY32_I2C1, PLAY32_I2C_SWITCH_ENABLED);

        while (play32_i2c_get_rx_not_empty(PLAY32_I2C1) != PLAY32_I2C_FLAG_SET) {}
        buf[0] = play32_i2c_get_data(PLAY32_I2C1);
        return true;
    }

    (void)PLAY32_I2C1->SR1;
    (void)PLAY32_I2C1->SR2;

    for (size_t i = 0U; i < len; ++i) {
        if (i == (len - 1U)) {
            /* Before reading final byte: NACK + STOP */
            play32_i2c_set_acknowledge_enable(PLAY32_I2C1, PLAY32_I2C_SWITCH_DISABLED);
            play32_i2c_set_stop_generation(PLAY32_I2C1, PLAY32_I2C_SWITCH_ENABLED);
        }
        while (play32_i2c_get_rx_not_empty(PLAY32_I2C1) != PLAY32_I2C_FLAG_SET) {}
        buf[i] = play32_i2c_get_data(PLAY32_I2C1);
    }

    return true;
}

/**
 * @brief  Sign-extends a 24-bit big-endian RM3100 measurement into a 32-bit signed integer.
 */
static int32_t rm3100_parse_24bit(const uint8_t b[3]) {
    uint32_t raw = ((uint32_t)b[0] << 16U) | ((uint32_t)b[1] << 8U) | (uint32_t)b[2];
    if ((raw & 0x00800000UL) != 0UL) {
        raw |= 0xFF000000UL; /* Sign-extend bit 23 */
    }
    return (int32_t)raw;
}

/**
 * @brief  Configures RM3100 cycle counts (200) and starts Continuous Measurement Mode (CMM).
 */
static bool rm3100_init(uint8_t *out_revid) {
    if (!i2c1_read_reg(RM3100_I2C_ADDR, RM3100_REG_REVID, out_revid, 1U)) {
        return false;
    }

    /* Set 16-bit cycle counts for X, Y, Z (big-endian: MSB first) */
    const uint8_t cc_msb = (uint8_t)(RM3100_CYCLE_COUNT >> 8U);
    const uint8_t cc_lsb = (uint8_t)(RM3100_CYCLE_COUNT & 0xFFU);
    const uint8_t cc_buf[6] = { cc_msb, cc_lsb, cc_msb, cc_lsb, cc_msb, cc_lsb };

    if (!i2c1_write_reg(RM3100_I2C_ADDR, RM3100_REG_CCX_MSB, cc_buf, sizeof(cc_buf))) {
        return false;
    }

    /* Set continuous update rate (~37 Hz) and start continuous 3-axis measurements */
    const uint8_t tmrc = RM3100_TMRC_37HZ;
    const uint8_t cmm  = RM3100_CMM_START_XYZ;
    if (!i2c1_write_reg(RM3100_I2C_ADDR, RM3100_REG_TMRC, &tmrc, 1U)) {
        return false;
    }
    return i2c1_write_reg(RM3100_I2C_ADDR, RM3100_REG_CMM, &cmm, 1U);
}

/**
 * @brief  Reads 9 measurement bytes (MX2..MZ0) when RM3100 DRDY is set.
 */
static bool rm3100_read_xyz(rm3100_data_t *out) {
    uint8_t status = 0U;
    if (!i2c1_read_reg(RM3100_I2C_ADDR, RM3100_REG_STATUS, &status, 1U)) {
        return false;
    }
    if ((status & RM3100_STATUS_DRDY_MSK) == 0U) {
        return false; /* New sample not ready yet */
    }

    uint8_t raw[9] = {0};
    if (!i2c1_read_reg(RM3100_I2C_ADDR, RM3100_REG_MX2, raw, sizeof(raw))) {
        return false;
    }

    out->x = rm3100_parse_24bit(&raw[0]);
    out->y = rm3100_parse_24bit(&raw[3]);
    out->z = rm3100_parse_24bit(&raw[6]);
    return true;
}

static void uart2_tim3_init(void) {
    play32_rcc_set_gpio_a_enable(PLAY32_RCC_SWITCH_ENABLED);
    (void)play32_rcc_get_gpio_a_enable();
    play32_rcc_set_usart_2_enable(PLAY32_RCC_SWITCH_ENABLED);
    (void)play32_rcc_get_usart_2_enable();
    play32_rcc_set_timer_3_enable(PLAY32_RCC_SWITCH_ENABLED);
    (void)play32_rcc_get_timer_3_enable();

    play32_gpiox_set_mode2(PLAY32_GPIOA, PLAY32_GPIOx_MODER_MODE_ALTERNATIVE);
    play32_gpiox_set_alternate_function2(PLAY32_GPIOA, PLAY32_GPIOx_ALTERNATE_FUNCTION_AF_7);

    play32_usart_set_word_length(PLAY32_USART2, PLAY32_USART_CR1_WORD_LENGTH_8_BITS);
    play32_usart_set_stop_bits(PLAY32_USART2, PLAY32_USART_CR2_STOP_BITS_1);
    play32_usart_set_baud_rate_register(PLAY32_USART2, USART2_BRR_VAL);
    play32_usart_set_transmitter_enable(PLAY32_USART2, PLAY32_USART_SWITCH_ENABLED);
    play32_usart_set_usart_enable(PLAY32_USART2, PLAY32_USART_SWITCH_ENABLED);

    play32_timx_set_prescaler(PLAY32_TIM3, TIM3_PRESCALER_VAL);
    play32_timx_trigger_update_generation(PLAY32_TIM3);
    play32_timx_clear_update_interrupt_flag(PLAY32_TIM3);
}

[[noreturn]] int main(void) {
    uart2_tim3_init();
    i2c1_init();
    delay_ms(50);

    uint8_t revid = 0U;
    if (!rm3100_init(&revid) || (revid != RM3100_EXPECTED_REVID)) {
        static constexpr char msg_err[] = "\r\n[RM3100] Init failed! Check I2C wiring/address (0x20). REVID=0x";
        usart2_write(msg_err, sizeof(msg_err) - 1U);
        usart2_write_hex8(revid);
        usart2_write("\r\n", 2U);
        for (;;) {}
    }

    static constexpr char msg_ok[] = "\r\n[RM3100] Online! REVID=0x22\r\n";
    usart2_write(msg_ok, sizeof(msg_ok) - 1U);

    rm3100_data_t mag = {0};

    for (;;) {
        if (rm3100_read_xyz(&mag)) {
            usart2_write("X=", 2U);
            usart2_write_i32(mag.x);
            usart2_write("  Y=", 4U);
            usart2_write_i32(mag.y);
            usart2_write("  Z=", 4U);
            usart2_write_i32(mag.z);
            usart2_write("\r\n", 2U);
        }
        delay_ms(200);
    }
}
