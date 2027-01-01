/**
 * @file    main.c
 * @example 05_adc_uart_voltmeter/main.c
 * @author  Eugene Litvin
 * @brief   High-voltage DC UART voltmeter example (0-100.00 V via 31x divider) over USART2.
 *
 * @details Demonstrates:
 *          - Switching the system clock (`SYSCLK`) from internal HSI to the external 25 MHz HSE crystal.
 *          - Configuring `ADC1` on `PA0` (`ADC1_IN0`) in 12-bit single-conversion mode with 480-cycle sampling.
 *          - Using 16x oversampling with 2-bit decimation (14-bit effective resolution, ~6.2 mV/LSB at 100 V).
 *          - Streaming formatted DC voltage readings (`000.00 V`) over `USART2` (`PA2`/`PA3`) every 1 second.
 */

#include <stdint.h>
#include <stddef.h>
#include "include/rcc.h"
#include "include/gpiox.h"
#include "include/timx.h"
#include "include/usart.h"
#include "include/adc.h"

/* External 25 MHz HSE crystal frequency */
#define SYSCLK_HZ              (25000000UL)

/* USART2 baud rate & compile-time BRR calculation (16x oversampling: BRR = round(f_PCLK / Baud)) */
#define USART2_BAUD_RATE       (115200UL)
#define USART2_BRR_VAL         ((uint16_t)((SYSCLK_HZ + (USART2_BAUD_RATE / 2UL)) / USART2_BAUD_RATE))

/* TIM3: 1 kHz counter clock -> 1 ms tick resolution */
#define TIM3_TICK_HZ           (1000UL)
#define TIM3_PRESCALER_VAL     ((SYSCLK_HZ / TIM3_TICK_HZ) - 1UL)
#define SAMPLE_INTERVAL_MS     (1000UL)

/* ADC1 & 31x divider (R_top = 300 kOhm [3x 100k], R_bottom = 10 kOhm -> Max 102.30 V) */
#define ADC_VREF_MV            (3300UL)
#define DIVIDER_RATIO          (31UL)
#define ADC_OVERSAMPLE_COUNT   (16UL)
#define ADC_DECIMATION_SHIFT   (2U)
#define ADC_MAX_14BIT          (4095UL << ADC_DECIMATION_SHIFT)

/**
 * @brief  Blocking millisecond delay using TIM3 update event polling.
 * @param  ms  Delay duration in milliseconds (0 returns immediately).
 */
static void delay_ms(uint32_t ms) {
    if (ms == 0UL) {
        return;
    }

    play32_timx_set_counter(PLAY32_TIM3, 0UL);
    play32_timx_set_auto_reload_register(PLAY32_TIM3, ms);
    play32_timx_clear_update_interrupt_flag(PLAY32_TIM3);
    play32_timx_set_counter_enable(PLAY32_TIM3, PLAY32_TIMx_SWITCH_ENABLED);

    while (play32_timx_get_update_interrupt_flag(PLAY32_TIM3) != PLAY32_TIMx_FLAG_SET) {
        /* Wait for TIM3 update event */
    }

    play32_timx_set_counter_enable(PLAY32_TIM3, PLAY32_TIMx_SWITCH_DISABLED);
}

/**
 * @brief  Transmits a buffer of bytes over USART2 and waits for frame completion.
 * @param  data  Pointer to the byte buffer to transmit.
 * @param  len   Number of bytes to send.
 */
static void usart2_write(const char *data, size_t len) {
    for (size_t i = 0U; i < len; ++i) {
        while (play32_usart_get_transmit_data_register_empty(PLAY32_USART2) != PLAY32_USART_FLAG_SET) {
            /* Wait until TXE indicates TDR is empty */
        }
        play32_usart_set_data(PLAY32_USART2, (uint8_t)data[i]);
    }

    while (play32_usart_get_transmission_complete(PLAY32_USART2) != PLAY32_USART_FLAG_SET) {
        /* Wait until TC indicates the last frame has shifted out */
    }
}

/**
 * @brief  Performs a single software-triggered 12-bit conversion on ADC1 regular channel 0.
 * @return Raw 12-bit ADC conversion result (0 to 4095).
 */
static uint16_t adc1_read_raw(void) {
    play32_adc_clear_end_of_conversion_flag(PLAY32_ADC1);
    play32_adc_set_regular_software_start(PLAY32_ADC1, PLAY32_ADC_STATE_ENABLE);

    while (play32_adc_get_end_of_conversion_flag(PLAY32_ADC1) != PLAY32_ADC_STATE_ENABLE) {
        /* Wait until EOC indicates conversion is complete */
    }

    /* Reading DR automatically clears the hardware EOC flag */
    return play32_adc_get_regular_data(PLAY32_ADC1);
}

/**
 * @brief  Samples PA0 with 16x oversampling (14-bit decimated) and scales to input millivolts.
 * @return Scaled DC input voltage in millivolts (0 to 102300 mV).
 */
static uint32_t voltmeter_read_mv(void) {
    uint32_t accumulator = 0UL;

    for (uint32_t i = 0UL; i < ADC_OVERSAMPLE_COUNT; ++i) {
        accumulator += adc1_read_raw();
    }

    uint32_t decimated_14b = accumulator >> ADC_DECIMATION_SHIFT;
    return (decimated_14b * ADC_VREF_MV * DIVIDER_RATIO) / ADC_MAX_14BIT;
}
/**
 * @brief  Formats a millivolt measurement as `"V_in: 000.00 V\r\n"` and transmits it over USART2.
 * @param  voltage_mv  Input voltage in millivolts.
 */
static void usart2_print_voltage(uint32_t voltage_mv) {
    char buf[] = "V_in: 000.00 V\r\n";

    uint32_t volts      = voltage_mv / 1000UL;
    uint32_t centivolts = (voltage_mv % 1000UL) / 10UL;

    buf[6]  = (char)('0' + ((volts / 100UL) % 10UL));
    buf[7]  = (char)('0' + ((volts / 10UL) % 10UL));
    buf[8]  = (char)('0' + (volts % 10UL));
    buf[10] = (char)('0' + (centivolts / 10UL));
    buf[11] = (char)('0' + (centivolts % 10UL));

    usart2_write(buf, sizeof(buf) - 1U);
}

/**
 * @brief  Switches SYSCLK to 25 MHz HSE and initializes GPIOA, USART2, TIM3, and ADC1.
 */
static void hardware_init(void) {
    /* 1. Enable external 25 MHz HSE crystal and switch SYSCLK to HSE */
    play32_rcc_set_high_speed_external_clock_enable(PLAY32_RCC_SWITCH_ENABLED);
    while (play32_rcc_get_high_speed_external_clock_ready() != PLAY32_RCC_FLAG_SET) {
        /* Wait for HSE oscillator to stabilize */
    }

    play32_rcc_set_system_clock_switch(PLAY32_RCC_CFGR_SYSTEM_CLOCK_SWITCH_HSE);
    while (play32_rcc_get_system_clock_switch_status() != PLAY32_RCC_CFGR_SYSTEM_CLOCK_SWITCH_STATUS_HSE) {
        /* Wait for SYSCLK switch to complete */
    }

    /* 2. Enable peripheral clocks for GPIOA (AHB1), USART2 (APB1), TIM3 (APB1), and ADC1 (APB2) */
    play32_rcc_set_gpio_a_enable(PLAY32_RCC_SWITCH_ENABLED);
    (void)play32_rcc_get_gpio_a_enable();

    play32_rcc_set_usart_2_enable(PLAY32_RCC_SWITCH_ENABLED);
    (void)play32_rcc_get_usart_2_enable();

    play32_rcc_set_timer_3_enable(PLAY32_RCC_SWITCH_ENABLED);
    (void)play32_rcc_get_timer_3_enable();

    play32_rcc_set_adc_1_enable(PLAY32_RCC_SWITCH_ENABLED);
    (void)play32_rcc_get_adc_1_enable();

    /* 3. Configure PA0 as Analog input (ADC1_IN0) and PA2/PA3 as USART2 TX/RX (AF7) */
    play32_gpiox_set_mode0(PLAY32_GPIOA, PLAY32_GPIOx_MODER_MODE_ANALOG);
    play32_gpiox_set_pull_up_pull_down0(PLAY32_GPIOA, PLAY32_GPIOx_PUPDR_NO_PULL_UP_PULL_DOWN);

    play32_gpiox_set_mode2(PLAY32_GPIOA, PLAY32_GPIOx_MODER_MODE_ALTERNATIVE);
    play32_gpiox_set_mode3(PLAY32_GPIOA, PLAY32_GPIOx_MODER_MODE_ALTERNATIVE);
    play32_gpiox_set_pull_up_pull_down3(PLAY32_GPIOA, PLAY32_GPIOx_PUPDR_PULL_UP);
    play32_gpiox_set_alternate_function2(PLAY32_GPIOA, PLAY32_GPIOx_ALTERNATE_FUNCTION_AF_7);
    play32_gpiox_set_alternate_function3(PLAY32_GPIOA, PLAY32_GPIOx_ALTERNATE_FUNCTION_AF_7);

    /* 4. Configure USART2 frame format (8N1), compile-time baud rate, and enable TX/RX */
    play32_usart_set_word_length(PLAY32_USART2, PLAY32_USART_CR1_WORD_LENGTH_8_BITS);
    play32_usart_set_stop_bits(PLAY32_USART2, PLAY32_USART_CR2_STOP_BITS_1);
    play32_usart_set_baud_rate_register(PLAY32_USART2, USART2_BRR_VAL);
    play32_usart_set_receiver_enable(PLAY32_USART2, PLAY32_USART_SWITCH_ENABLED);
    play32_usart_set_transmitter_enable(PLAY32_USART2, PLAY32_USART_SWITCH_ENABLED);
    play32_usart_set_usart_enable(PLAY32_USART2, PLAY32_USART_SWITCH_ENABLED);

    /* 5. Configure TIM3 prescaler for 1 kHz (1 ms) delay ticks */
    play32_timx_set_prescaler(PLAY32_TIM3, TIM3_PRESCALER_VAL);
    play32_timx_trigger_update_generation(PLAY32_TIM3);
    play32_timx_clear_update_interrupt_flag(PLAY32_TIM3);

    /* 6. Configure ADC1: ADCCLK = PCLK2 / 2 (12.5 MHz), 12-bit right-aligned, 480-cycle sample on CH0 */
    play32_adc_common_set_prescaler(PLAY32_ADC_COMMON, PLAY32_ADC_CCR_PRESCALER_DIV2);
    play32_adc_set_resolution(PLAY32_ADC1, PLAY32_ADC_CR1_RESOLUTION_12BIT);
    play32_adc_set_data_alignment(PLAY32_ADC1, PLAY32_ADC_CR2_ALIGNMENT_RIGHT);
    play32_adc_set_continuous_conversion(PLAY32_ADC1, PLAY32_ADC_STATE_DISABLE);
    play32_adc_set_sample_time0(PLAY32_ADC1, PLAY32_ADC_SAMPLE_TIME_480_CYCLES);
    play32_adc_set_regular_sequence_length(PLAY32_ADC1, PLAY32_ADC_SQR1_LENGTH_1_CONVERSION);
    play32_adc_set_regular_sequence1(PLAY32_ADC1, PLAY32_ADC_CHANNEL_0);
    play32_adc_set_converter_enable(PLAY32_ADC1, PLAY32_ADC_STATE_ENABLE);
}

[[noreturn]] int main(void) {
    hardware_init();

    static constexpr char banner[] = "PLAY32 DC Voltmeter Ready (0-100.00 V, 31x Divider on PA0)\r\n";
    constexpr size_t banner_len = sizeof(banner) - 1U;
    usart2_write(banner, banner_len);

    for (;;) {
        uint32_t voltage_mv = voltmeter_read_mv();
        usart2_print_voltage(voltage_mv);
        delay_ms(SAMPLE_INTERVAL_MS);
    }
}
