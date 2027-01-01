/**
 * @file    adc_types.h
 * @author  Eugene Litvin
 * @brief   Universal type definitions, bit positions, masks, and enums
 *          for Analog-to-Digital Converter (ADC1 & ADC Common) of STM32F401 MCU.
 * @version 1.0.0
 * @date    2027-01-01
 *
 * @note    This file provides a strict compile-time type-safe interface
 *          for hardware registers manipulation without runtime overhead.
 *
 * @license This project is open-source, free, and community-driven.
 *          Distributed under the MIT License. See LICENSE for details.
 *          Feel free to use, modify, and distribute for any purpose.
 */

#ifndef PLAY32_ADC_TYPES_H
#define PLAY32_ADC_TYPES_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @defgroup PLAY32_ADC Analog-to-Digital Converter (ADC1 & Common)
 * @brief Hardware register map, base addresses, bit masks, and type-safe enumerations for ADC1.
 * @{
 */

/**
 * @defgroup PLAY32_ADC_Memory_Map Peripheral Base Addresses and Instances
 * @brief APB2 base addresses, address offsets, and peripheral pointer declarations for ADC1 and ADC Common.
 * @{
 */

/**
 * @brief  Base address of the APB2 peripheral bus (0x40010000).
 */
#define PLAY32_ADC_APB2_PERIPHERAL      ((1UL << 30) + (1UL << 16))

/**
 * @brief  Base address of the APB2 ADC peripheral block (0x40012000).
 * @note   STM32F401 integrates a single 12-bit ADC instance (`ADC1`) plus common registers at `+0x300`.
 */
#define PLAY32_ADC_PERIPHERAL           (PLAY32_ADC_APB2_PERIPHERAL + 0x2000UL)

/**
 * @brief  ADC1 peripheral base address (0x40012000).
 * @see    PLAY32_ADC1
 */
#define PLAY32_ADC1_BASE                (PLAY32_ADC_PERIPHERAL + 0x0000UL)

/**
 * @brief  ADC Common registers base address (0x40012300).
 * @see    PLAY32_ADC_COMMON
 */
#define PLAY32_ADC_COMMON_BASE          (PLAY32_ADC_PERIPHERAL + 0x0300UL)

/**
 * @brief  Analog-to-Digital Converter (`ADC1`) hardware register map structure.
 * @note   Matches the memory-mapped register layout in STM32F401 RM0368 (Section 11.13).
 * @warning Enable the `ADC1` peripheral clock in `RCC_APB2ENR` (bit 8) before accessing
 *          any ADC register, and ensure `ADCCLK` does not exceed 36 MHz (`VDD = 2.4-3.6 V`)
 *          or 18 MHz (`VDD = 1.7-2.4 V`).
 */
typedef struct {
    volatile uint32_t SR;           /**< Offset: 0x00 - ADC status register. */
    volatile uint32_t CR1;          /**< Offset: 0x04 - ADC control register 1. */
    volatile uint32_t CR2;          /**< Offset: 0x08 - ADC control register 2. */
    volatile uint32_t SMPR1;        /**< Offset: 0x0C - ADC sample time register 1 (channels 10-18). */
    volatile uint32_t SMPR2;        /**< Offset: 0x10 - ADC sample time register 2 (channels 0-9). */
    volatile uint32_t JOFR1;        /**< Offset: 0x14 - ADC injected channel data offset register 1. */
    volatile uint32_t JOFR2;        /**< Offset: 0x18 - ADC injected channel data offset register 2. */
    volatile uint32_t JOFR3;        /**< Offset: 0x1C - ADC injected channel data offset register 3. */
    volatile uint32_t JOFR4;        /**< Offset: 0x20 - ADC injected channel data offset register 4. */
    volatile uint32_t HTR;          /**< Offset: 0x24 - ADC watchdog higher threshold register. */
    volatile uint32_t LTR;          /**< Offset: 0x28 - ADC watchdog lower threshold register. */
    volatile uint32_t SQR1;         /**< Offset: 0x2C - ADC regular sequence register 1 (ranks 13-16 & L). */
    volatile uint32_t SQR2;         /**< Offset: 0x30 - ADC regular sequence register 2 (ranks 7-12). */
    volatile uint32_t SQR3;         /**< Offset: 0x34 - ADC regular sequence register 3 (ranks 1-6). */
    volatile uint32_t JSQR;         /**< Offset: 0x38 - ADC injected sequence register (ranks 1-4 & JL). */
    volatile uint32_t JDR1;         /**< Offset: 0x3C - ADC injected data register 1 (read-only). */
    volatile uint32_t JDR2;         /**< Offset: 0x40 - ADC injected data register 2 (read-only). */
    volatile uint32_t JDR3;         /**< Offset: 0x44 - ADC injected data register 3 (read-only). */
    volatile uint32_t JDR4;         /**< Offset: 0x48 - ADC injected data register 4 (read-only). */
    volatile uint32_t DR;           /**< Offset: 0x4C - ADC regular data register (read-only). */
} PLAY32_ADC_TypeDef;

/**
 * @brief  ADC Common (`ADC_CCR`) hardware register map structure.
 * @note   Located at offset `0x300` from `ADC1_BASE` (`0x40012300`).
 *         `CSR` (`0x00`) and `CDR` (`0x08`) are reserved on single-ADC STM32F401 devices.
 */
typedef struct {
    volatile uint32_t RESERVED0;    /**< Offset: 0x00 - Reserved (CSR on multi-ADC devices). */
    volatile uint32_t CCR;          /**< Offset: 0x04 - ADC common control register. */
    volatile uint32_t RESERVED1;    /**< Offset: 0x08 - Reserved (CDR on multi-ADC devices). */
} PLAY32_ADC_Common_TypeDef;

/** @brief ADC1 peripheral register map pointer (16 external + 3 internal channels). */
#define PLAY32_ADC1         ((PLAY32_ADC_TypeDef *)PLAY32_ADC1_BASE)

/** @brief ADC Common register map pointer (prescaler, VBAT, and Temperature/VREFINT enable). */
#define PLAY32_ADC_COMMON   ((PLAY32_ADC_Common_TypeDef *)PLAY32_ADC_COMMON_BASE)

/** @} */ /* End of PLAY32_ADC_Memory_Map */

/**
 * @defgroup PLAY32_ADC_Common_Types Common ADC Enumerations
 * @brief Reusable channel, sampling time, trigger, and sequence enumerations across ADC registers.
 * @{
 */
#pragma region ADC_COMMON_ENUM

/**
 * @brief  Generic 1-bit enable/disable or flag state enumeration for ADC registers.
 */
typedef enum {
    PLAY32_ADC_STATE_DISABLE = 0U, /**< Feature disabled / flag cleared (0). */
    PLAY32_ADC_STATE_ENABLE  = 1U  /**< Feature enabled / flag active (1). */
} PLAY32_ADC_State;

/**
 * @brief  ADC input channel selection (`CH0`–`CH18`) enumeration.
 * @note   5-bit channel index used in `SQR1–SQR3`, `JSQR`, and `CR1::AWDCH[4:0]`.
 * @warning Values `19U`–`31U` are reserved. Internal channels `CH16`–`CH18` require
 *          `TSVREFE` or `VBATE` to be enabled in `ADC_CCR`.
 */
typedef enum {
    PLAY32_ADC_CHANNEL_0       = 0U,  /**< ADC1_IN0  (PA0). */
    PLAY32_ADC_CHANNEL_1       = 1U,  /**< ADC1_IN1  (PA1). */
    PLAY32_ADC_CHANNEL_2       = 2U,  /**< ADC1_IN2  (PA2). */
    PLAY32_ADC_CHANNEL_3       = 3U,  /**< ADC1_IN3  (PA3). */
    PLAY32_ADC_CHANNEL_4       = 4U,  /**< ADC1_IN4  (PA4). */
    PLAY32_ADC_CHANNEL_5       = 5U,  /**< ADC1_IN5  (PA5). */
    PLAY32_ADC_CHANNEL_6       = 6U,  /**< ADC1_IN6  (PA6). */
    PLAY32_ADC_CHANNEL_7       = 7U,  /**< ADC1_IN7  (PA7). */
    PLAY32_ADC_CHANNEL_8       = 8U,  /**< ADC1_IN8  (PB0). */
    PLAY32_ADC_CHANNEL_9       = 9U,  /**< ADC1_IN9  (PB1). */
    PLAY32_ADC_CHANNEL_10      = 10U, /**< ADC1_IN10 (PC0). */
    PLAY32_ADC_CHANNEL_11      = 11U, /**< ADC1_IN11 (PC1). */
    PLAY32_ADC_CHANNEL_12      = 12U, /**< ADC1_IN12 (PC2). */
    PLAY32_ADC_CHANNEL_13      = 13U, /**< ADC1_IN13 (PC3). */
    PLAY32_ADC_CHANNEL_14      = 14U, /**< ADC1_IN14 (PC4). */
    PLAY32_ADC_CHANNEL_15      = 15U, /**< ADC1_IN15 (PC5). */
    PLAY32_ADC_CHANNEL_16      = 16U, /**< ADC1_IN16 (Internal Temperature Sensor on STM32F401). */
    PLAY32_ADC_CHANNEL_17      = 17U, /**< ADC1_IN17 (Internal Voltage Reference VREFINT). */
    PLAY32_ADC_CHANNEL_18      = 18U, /**< ADC1_IN18 (VBAT/4 monitoring channel; shared with Temp on F411). */
    PLAY32_ADC_CHANNEL_TEMP    = 16U, /**< Alias for internal temperature sensor channel (CH16). */
    PLAY32_ADC_CHANNEL_VREFINT = 17U, /**< Alias for internal reference voltage channel (CH17). */
    PLAY32_ADC_CHANNEL_VBAT    = 18U  /**< Alias for VBAT battery voltage channel (CH18). */
} PLAY32_ADC_Channel;

/**
 * @brief  ADC channel sampling duration (`SMPx[2:0]`) enumeration in `ADCCLK` cycles.
 * @note   3-bit value written to `ADC_SMPR1` (CH10–CH18) or `ADC_SMPR2` (CH0–CH9).
 *         Total conversion time = `Sampling Time + 12 cycles` (at 12-bit resolution).
 * @warning Temperature sensor (`CH16`) and `VREFINT` (`CH17`) require a minimum sampling time
 *          of 10 us (e.g., 480 cycles at 36 MHz ADCCLK = 13.3 us).
 */
typedef enum {
    PLAY32_ADC_SAMPLE_TIME_3_CYCLES   = 0U, /**< 3 ADCCLK cycles. */
    PLAY32_ADC_SAMPLE_TIME_15_CYCLES  = 1U, /**< 15 ADCCLK cycles. */
    PLAY32_ADC_SAMPLE_TIME_28_CYCLES  = 2U, /**< 28 ADCCLK cycles. */
    PLAY32_ADC_SAMPLE_TIME_56_CYCLES  = 3U, /**< 56 ADCCLK cycles. */
    PLAY32_ADC_SAMPLE_TIME_84_CYCLES  = 4U, /**< 84 ADCCLK cycles. */
    PLAY32_ADC_SAMPLE_TIME_112_CYCLES = 5U, /**< 112 ADCCLK cycles. */
    PLAY32_ADC_SAMPLE_TIME_144_CYCLES = 6U, /**< 144 ADCCLK cycles. */
    PLAY32_ADC_SAMPLE_TIME_480_CYCLES = 7U  /**< 480 ADCCLK cycles. */
} PLAY32_ADC_SampleTime;

/**
 * @brief  External hardware trigger edge polarity (`EXTEN[1:0]` / `JEXTEN[1:0]`) enumeration.
 */
typedef enum {
    PLAY32_ADC_TRIGGER_EDGE_DISABLED       = 0U, /**< Trigger detection disabled (software trigger only). */
    PLAY32_ADC_TRIGGER_EDGE_RISING         = 1U, /**< Trigger detection on the rising edge. */
    PLAY32_ADC_TRIGGER_EDGE_FALLING        = 2U, /**< Trigger detection on the falling edge. */
    PLAY32_ADC_TRIGGER_EDGE_RISING_FALLING = 3U  /**< Trigger detection on both rising and falling edges. */
} PLAY32_ADC_TriggerEdge;

#pragma endregion
/** @} */ /* End of PLAY32_ADC_Common_Types */

/**
 * @defgroup PLAY32_ADC_SR_Types ADC Status Register (ADC_SR)
 * @brief Bit positions, masks, and status flag types for ADC_SR (offset 0x00).
 * @{
 */
#pragma region ADC_SR_REGISTER

#pragma region ADC_SR_REGISTER_POSITION
#define PLAY32_ADC_SR_AWD_POS       (0U) /**< Bit 0: Analog watchdog flag position. */
#define PLAY32_ADC_SR_EOC_POS       (1U) /**< Bit 1: Regular channel end of conversion flag position. */
#define PLAY32_ADC_SR_JEOC_POS      (2U) /**< Bit 2: Injected channel end of conversion flag position. */
#define PLAY32_ADC_SR_JSTRT_POS     (3U) /**< Bit 3: Injected channel start flag position. */
#define PLAY32_ADC_SR_STRT_POS      (4U) /**< Bit 4: Regular channel start flag position. */
#define PLAY32_ADC_SR_OVR_POS       (5U) /**< Bit 5: Overrun flag position. */
#pragma endregion

#pragma region ADC_SR_REGISTER_MASK
#define PLAY32_ADC_SR_AWD_MSK       (1UL << PLAY32_ADC_SR_AWD_POS)   /**< Bit 0 mask (0x00000001). */
#define PLAY32_ADC_SR_EOC_MSK       (1UL << PLAY32_ADC_SR_EOC_POS)   /**< Bit 1 mask (0x00000002). */
#define PLAY32_ADC_SR_JEOC_MSK      (1UL << PLAY32_ADC_SR_JEOC_POS)  /**< Bit 2 mask (0x00000004). */
#define PLAY32_ADC_SR_JSTRT_MSK     (1UL << PLAY32_ADC_SR_JSTRT_POS) /**< Bit 3 mask (0x00000008). */
#define PLAY32_ADC_SR_STRT_MSK      (1UL << PLAY32_ADC_SR_STRT_POS)  /**< Bit 4 mask (0x00000010). */
#define PLAY32_ADC_SR_OVR_MSK       (1UL << PLAY32_ADC_SR_OVR_POS)   /**< Bit 5 mask (0x00000020). */
#pragma endregion

#pragma region ADC_SR_REGISTER_ENUM
typedef PLAY32_ADC_State PLAY32_ADC_SR_AnalogWatchdogFlag;    /**< AWD flag state (rc_w0). */
typedef PLAY32_ADC_State PLAY32_ADC_SR_EndOfConversionFlag;   /**< EOC flag state (rc_w0; cleared by reading DR). */
typedef PLAY32_ADC_State PLAY32_ADC_SR_InjectedEndOfConvFlag; /**< JEOC flag state (rc_w0). */
typedef PLAY32_ADC_State PLAY32_ADC_SR_InjectedStartFlag;     /**< JSTRT flag state (rc_w0). */
typedef PLAY32_ADC_State PLAY32_ADC_SR_RegularStartFlag;      /**< STRT flag state (rc_w0). */
typedef PLAY32_ADC_State PLAY32_ADC_SR_OverrunFlag;           /**< OVR flag state (rc_w0). */
#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_ADC_SR_Types */

/**
 * @defgroup PLAY32_ADC_CR1_Types ADC Control Register 1 (ADC_CR1)
 * @brief Bit positions, masks, and control enumerations for ADC_CR1 (offset 0x04).
 * @{
 */
#pragma region ADC_CR1_REGISTER

#pragma region ADC_CR1_REGISTER_POSITION
#define PLAY32_ADC_CR1_AWDCH_POS    (0U)  /**< Bits [4:0]: Analog watchdog channel select position. */
#define PLAY32_ADC_CR1_EOCIE_POS    (5U)  /**< Bit 5: Interrupt enable for EOC position. */
#define PLAY32_ADC_CR1_AWDIE_POS    (6U)  /**< Bit 6: Analog watchdog interrupt enable position. */
#define PLAY32_ADC_CR1_JEOCIE_POS   (7U)  /**< Bit 7: Interrupt enable for injected channels position. */
#define PLAY32_ADC_CR1_SCAN_POS     (8U)  /**< Bit 8: Scan mode enable position. */
#define PLAY32_ADC_CR1_AWDSGL_POS   (9U)  /**< Bit 9: Single-channel watchdog in scan mode position. */
#define PLAY32_ADC_CR1_JAUTO_POS    (10U) /**< Bit 10: Automatic injected group conversion position. */
#define PLAY32_ADC_CR1_DISCEN_POS   (11U) /**< Bit 11: Discontinuous mode on regular channels position. */
#define PLAY32_ADC_CR1_JDISCEN_POS  (12U) /**< Bit 12: Discontinuous mode on injected channels position. */
#define PLAY32_ADC_CR1_DISCNUM_POS  (13U) /**< Bits [15:13]: Discontinuous mode channel count position. */
#define PLAY32_ADC_CR1_JAWDEN_POS   (22U) /**< Bit 22: Analog watchdog enable on injected channels position. */
#define PLAY32_ADC_CR1_AWDEN_POS    (23U) /**< Bit 23: Analog watchdog enable on regular channels position. */
#define PLAY32_ADC_CR1_RES_POS      (24U) /**< Bits [25:24]: Resolution selection position. */
#define PLAY32_ADC_CR1_OVRIE_POS    (26U) /**< Bit 26: Overrun interrupt enable position. */
#pragma endregion

#pragma region ADC_CR1_REGISTER_MASK
#define PLAY32_ADC_CR1_AWDCH_MSK    (0x1FUL << PLAY32_ADC_CR1_AWDCH_POS) /**< Bits [4:0] mask (0x0000001F). */
#define PLAY32_ADC_CR1_EOCIE_MSK    (1UL << PLAY32_ADC_CR1_EOCIE_POS)    /**< Bit 5 mask (0x00000020). */
#define PLAY32_ADC_CR1_AWDIE_MSK    (1UL << PLAY32_ADC_CR1_AWDIE_POS)    /**< Bit 6 mask (0x00000040). */
#define PLAY32_ADC_CR1_JEOCIE_MSK   (1UL << PLAY32_ADC_CR1_JEOCIE_POS)   /**< Bit 7 mask (0x00000080). */
#define PLAY32_ADC_CR1_SCAN_MSK     (1UL << PLAY32_ADC_CR1_SCAN_POS)     /**< Bit 8 mask (0x00000100). */
#define PLAY32_ADC_CR1_AWDSGL_MSK   (1UL << PLAY32_ADC_CR1_AWDSGL_POS)   /**< Bit 9 mask (0x00000200). */
#define PLAY32_ADC_CR1_JAUTO_MSK    (1UL << PLAY32_ADC_CR1_JAUTO_POS)    /**< Bit 10 mask (0x00000400). */
#define PLAY32_ADC_CR1_DISCEN_MSK   (1UL << PLAY32_ADC_CR1_DISCEN_POS)   /**< Bit 11 mask (0x00000800). */
#define PLAY32_ADC_CR1_JDISCEN_MSK  (1UL << PLAY32_ADC_CR1_JDISCEN_POS)  /**< Bit 12 mask (0x00001000). */
#define PLAY32_ADC_CR1_DISCNUM_MSK  (7UL << PLAY32_ADC_CR1_DISCNUM_POS)  /**< Bits [15:13] mask (0x0000E000). */
#define PLAY32_ADC_CR1_JAWDEN_MSK   (1UL << PLAY32_ADC_CR1_JAWDEN_POS)   /**< Bit 22 mask (0x00400000). */
#define PLAY32_ADC_CR1_AWDEN_MSK    (1UL << PLAY32_ADC_CR1_AWDEN_POS)    /**< Bit 23 mask (0x00800000). */
#define PLAY32_ADC_CR1_RES_MSK      (3UL << PLAY32_ADC_CR1_RES_POS)      /**< Bits [25:24] mask (0x03000000). */
#define PLAY32_ADC_CR1_OVRIE_MSK    (1UL << PLAY32_ADC_CR1_OVRIE_POS)    /**< Bit 26 mask (0x04000000). */
#pragma endregion

#pragma region ADC_CR1_REGISTER_ENUM

/**
 * @brief  ADC conversion resolution (`RES[1:0]`) enumeration.
 */
typedef enum {
    PLAY32_ADC_CR1_RESOLUTION_12BIT = 0U, /**< 12-bit resolution (15 ADCCLK cycles). */
    PLAY32_ADC_CR1_RESOLUTION_10BIT = 1U, /**< 10-bit resolution (13 ADCCLK cycles). */
    PLAY32_ADC_CR1_RESOLUTION_8BIT  = 2U, /**< 8-bit resolution (11 ADCCLK cycles). */
    PLAY32_ADC_CR1_RESOLUTION_6BIT  = 3U  /**< 6-bit resolution (9 ADCCLK cycles). */
} PLAY32_ADC_CR1_Resolution;

/**
 * @brief  ADC analog watchdog single-channel vs. all-channels scope (`AWDSGL`) enumeration.
 */
typedef enum {
    PLAY32_ADC_CR1_WATCHDOG_ALL_CHANNELS   = 0U, /**< Analog watchdog enabled on all channels. */
    PLAY32_ADC_CR1_WATCHDOG_SINGLE_CHANNEL = 1U  /**< Analog watchdog enabled on a single channel (`AWDCH`). */
} PLAY32_ADC_CR1_WatchdogScope;

/**
 * @brief  ADC discontinuous mode subgroup channel count (`DISCNUM[2:0]`) enumeration (1 to 8 channels).
 */
typedef enum {
    PLAY32_ADC_CR1_DISCONTINUOUS_1_CHANNEL  = 0U, /**< 1 channel per discontinuous trigger. */
    PLAY32_ADC_CR1_DISCONTINUOUS_2_CHANNELS = 1U, /**< 2 channels per discontinuous trigger. */
    PLAY32_ADC_CR1_DISCONTINUOUS_3_CHANNELS = 2U, /**< 3 channels per discontinuous trigger. */
    PLAY32_ADC_CR1_DISCONTINUOUS_4_CHANNELS = 3U, /**< 4 channels per discontinuous trigger. */
    PLAY32_ADC_CR1_DISCONTINUOUS_5_CHANNELS = 4U, /**< 5 channels per discontinuous trigger. */
    PLAY32_ADC_CR1_DISCONTINUOUS_6_CHANNELS = 5U, /**< 6 channels per discontinuous trigger. */
    PLAY32_ADC_CR1_DISCONTINUOUS_7_CHANNELS = 6U, /**< 7 channels per discontinuous trigger. */
    PLAY32_ADC_CR1_DISCONTINUOUS_8_CHANNELS = 7U  /**< 8 channels per discontinuous trigger. */
} PLAY32_ADC_CR1_DiscontinuousCount;

typedef PLAY32_ADC_Channel PLAY32_ADC_CR1_WatchdogChannel;            /**< AWDCH[4:0] channel type. */
typedef PLAY32_ADC_State   PLAY32_ADC_CR1_EndOfConversionInterrupt;   /**< EOCIE enable type. */
typedef PLAY32_ADC_State   PLAY32_ADC_CR1_AnalogWatchdogInterrupt;    /**< AWDIE enable type. */
typedef PLAY32_ADC_State   PLAY32_ADC_CR1_InjectedEndOfConvInterrupt; /**< JEOCIE enable type. */
typedef PLAY32_ADC_State   PLAY32_ADC_CR1_ScanMode;                   /**< SCAN mode enable type. */
typedef PLAY32_ADC_State   PLAY32_ADC_CR1_AutoInjectedConversion;     /**< JAUTO enable type. */
typedef PLAY32_ADC_State   PLAY32_ADC_CR1_DiscontinuousMode;          /**< DISCEN enable type. */
typedef PLAY32_ADC_State   PLAY32_ADC_CR1_InjectedDiscontinuousMode;  /**< JDISCEN enable type. */
typedef PLAY32_ADC_State   PLAY32_ADC_CR1_InjectedWatchdog;           /**< JAWDEN enable type. */
typedef PLAY32_ADC_State   PLAY32_ADC_CR1_RegularWatchdog;            /**< AWDEN enable type. */
typedef PLAY32_ADC_State   PLAY32_ADC_CR1_OverrunInterrupt;           /**< OVRIE enable type. */

#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_ADC_CR1_Types */
/**
 * @defgroup PLAY32_ADC_CR2_Types ADC Control Register 2 (ADC_CR2)
 * @brief Bit positions, masks, and control enumerations for ADC_CR2 (offset 0x08).
 * @{
 */
#pragma region ADC_CR2_REGISTER

#pragma region ADC_CR2_REGISTER_POSITION
#define PLAY32_ADC_CR2_ADON_POS         (0U)  /**< Bit 0: A/D Converter ON / OFF position. */
#define PLAY32_ADC_CR2_CONT_POS         (1U)  /**< Bit 1: Continuous conversion mode position. */
#define PLAY32_ADC_CR2_DMA_POS          (8U)  /**< Bit 8: Direct memory access mode position. */
#define PLAY32_ADC_CR2_DDS_POS          (9U)  /**< Bit 9: DMA disable selection (single ADC mode) position. */
#define PLAY32_ADC_CR2_EOCS_POS         (10U) /**< Bit 10: End of conversion selection position. */
#define PLAY32_ADC_CR2_ALIGN_POS        (11U) /**< Bit 11: Data alignment position. */
#define PLAY32_ADC_CR2_JEXTSEL_POS      (16U) /**< Bits [19:16]: External event select for injected group position. */
#define PLAY32_ADC_CR2_JEXTEN_POS       (20U) /**< Bits [21:20]: External trigger enable for injected channels position. */
#define PLAY32_ADC_CR2_JSWSTART_POS     (22U) /**< Bit 22: Start conversion of injected channels position. */
#define PLAY32_ADC_CR2_EXTSEL_POS       (24U) /**< Bits [27:24]: External event select for regular group position. */
#define PLAY32_ADC_CR2_EXTEN_POS        (28U) /**< Bits [29:28]: External trigger enable for regular channels position. */
#define PLAY32_ADC_CR2_SWSTART_POS      (30U) /**< Bit 30: Start conversion of regular channels position. */
#pragma endregion

#pragma region ADC_CR2_REGISTER_MASK
#define PLAY32_ADC_CR2_ADON_MSK         (1UL << PLAY32_ADC_CR2_ADON_POS)      /**< Bit 0 mask (0x00000001). */
#define PLAY32_ADC_CR2_CONT_MSK         (1UL << PLAY32_ADC_CR2_CONT_POS)      /**< Bit 1 mask (0x00000002). */
#define PLAY32_ADC_CR2_DMA_MSK          (1UL << PLAY32_ADC_CR2_DMA_POS)       /**< Bit 8 mask (0x00000100). */
#define PLAY32_ADC_CR2_DDS_MSK          (1UL << PLAY32_ADC_CR2_DDS_POS)       /**< Bit 9 mask (0x00000200). */
#define PLAY32_ADC_CR2_EOCS_MSK         (1UL << PLAY32_ADC_CR2_EOCS_POS)      /**< Bit 10 mask (0x00000400). */
#define PLAY32_ADC_CR2_ALIGN_MSK        (1UL << PLAY32_ADC_CR2_ALIGN_POS)     /**< Bit 11 mask (0x00000800). */
#define PLAY32_ADC_CR2_JEXTSEL_MSK      (0xFUL << PLAY32_ADC_CR2_JEXTSEL_POS) /**< Bits [19:16] mask (0x000F0000). */
#define PLAY32_ADC_CR2_JEXTEN_MSK       (3UL << PLAY32_ADC_CR2_JEXTEN_POS)    /**< Bits [21:20] mask (0x00300000). */
#define PLAY32_ADC_CR2_JSWSTART_MSK     (1UL << PLAY32_ADC_CR2_JSWSTART_POS)  /**< Bit 22 mask (0x00400000). */
#define PLAY32_ADC_CR2_EXTSEL_MSK       (0xFUL << PLAY32_ADC_CR2_EXTSEL_POS)  /**< Bits [27:24] mask (0x0F000000). */
#define PLAY32_ADC_CR2_EXTEN_MSK        (3UL << PLAY32_ADC_CR2_EXTEN_POS)     /**< Bits [29:28] mask (0x30000000). */
#define PLAY32_ADC_CR2_SWSTART_MSK      (1UL << PLAY32_ADC_CR2_SWSTART_POS)   /**< Bit 30 mask (0x40000000). */
#pragma endregion

#pragma region ADC_CR2_REGISTER_ENUM

/**
 * @brief  ADC converted data alignment (`ALIGN`) enumeration.
 */
typedef enum {
    PLAY32_ADC_CR2_ALIGNMENT_RIGHT = 0U, /**< Right alignment (LSB at bit 0). */
    PLAY32_ADC_CR2_ALIGNMENT_LEFT  = 1U  /**< Left alignment (MSB at bit 15). */
} PLAY32_ADC_CR2_DataAlignment;

/**
 * @brief  ADC End-Of-Conversion flag behavior (`EOCS`) enumeration.
 */
typedef enum {
    PLAY32_ADC_CR2_EOC_END_OF_SEQUENCE   = 0U, /**< EOC bit set at the end of each sequence of conversions. */
    PLAY32_ADC_CR2_EOC_END_OF_CONVERSION = 1U  /**< EOC bit set at the end of each individual conversion. */
} PLAY32_ADC_CR2_EndOfConversionMode;

/**
 * @brief  ADC DMA request behavior after last transfer (`DDS`) enumeration.
 */
typedef enum {
    PLAY32_ADC_CR2_DMA_SINGLE_TRANSFER   = 0U, /**< No new DMA request issued after last transfer. */
    PLAY32_ADC_CR2_DMA_CONTINUOUS_REQUESTS = 1U  /**< DMA requests issued as long as data are converted and DMA=1. */
} PLAY32_ADC_CR2_DmaRequestMode;

/**
 * @brief  External trigger source selection for regular group (`EXTSEL[3:0]`) enumeration (STM32F401).
 */
typedef enum {
    PLAY32_ADC_CR2_EXTSEL_TIM1_CC1   = 0U,  /**< Timer 1 CC1 event. */
    PLAY32_ADC_CR2_EXTSEL_TIM1_CC2   = 1U,  /**< Timer 1 CC2 event. */
    PLAY32_ADC_CR2_EXTSEL_TIM1_CC3   = 2U,  /**< Timer 1 CC3 event. */
    PLAY32_ADC_CR2_EXTSEL_TIM2_CC2   = 3U,  /**< Timer 2 CC2 event. */
    PLAY32_ADC_CR2_EXTSEL_TIM2_CC3   = 4U,  /**< Timer 2 CC3 event. */
    PLAY32_ADC_CR2_EXTSEL_TIM2_CC4   = 5U,  /**< Timer 2 CC4 event. */
    PLAY32_ADC_CR2_EXTSEL_TIM2_TRGO  = 6U,  /**< Timer 2 TRGO event. */
    PLAY32_ADC_CR2_EXTSEL_TIM3_CC1   = 7U,  /**< Timer 3 CC1 event. */
    PLAY32_ADC_CR2_EXTSEL_TIM3_TRGO  = 8U,  /**< Timer 3 TRGO event. */
    PLAY32_ADC_CR2_EXTSEL_TIM4_CC4   = 9U,  /**< Timer 4 CC4 event. */
    PLAY32_ADC_CR2_EXTSEL_TIM5_CC1   = 10U, /**< Timer 5 CC1 event. */
    PLAY32_ADC_CR2_EXTSEL_TIM5_CC2   = 11U, /**< Timer 5 CC2 event. */
    PLAY32_ADC_CR2_EXTSEL_TIM5_CC3   = 12U, /**< Timer 5 CC3 event. */
    PLAY32_ADC_CR2_EXTSEL_EXTI_11    = 15U  /**< EXTI line 11 external interrupt. */
} PLAY32_ADC_CR2_RegularTriggerSource;

/**
 * @brief  External trigger source selection for injected group (`JEXTSEL[3:0]`) enumeration (STM32F401).
 */
typedef enum {
    PLAY32_ADC_CR2_JEXTSEL_TIM1_CC4  = 0U,  /**< Timer 1 CC4 event. */
    PLAY32_ADC_CR2_JEXTSEL_TIM1_TRGO = 1U,  /**< Timer 1 TRGO event. */
    PLAY32_ADC_CR2_JEXTSEL_TIM2_CC1  = 2U,  /**< Timer 2 CC1 event. */
    PLAY32_ADC_CR2_JEXTSEL_TIM2_TRGO = 3U,  /**< Timer 2 TRGO event. */
    PLAY32_ADC_CR2_JEXTSEL_TIM3_CC2  = 4U,  /**< Timer 3 CC2 event. */
    PLAY32_ADC_CR2_JEXTSEL_TIM3_CC4  = 5U,  /**< Timer 3 CC4 event. */
    PLAY32_ADC_CR2_JEXTSEL_TIM4_CC1  = 6U,  /**< Timer 4 CC1 event. */
    PLAY32_ADC_CR2_JEXTSEL_TIM4_CC2  = 7U,  /**< Timer 4 CC2 event. */
    PLAY32_ADC_CR2_JEXTSEL_TIM4_CC3  = 8U,  /**< Timer 4 CC3 event. */
    PLAY32_ADC_CR2_JEXTSEL_TIM4_TRGO = 9U,  /**< Timer 4 TRGO event. */
    PLAY32_ADC_CR2_JEXTSEL_TIM5_CC4  = 10U, /**< Timer 5 CC4 event. */
    PLAY32_ADC_CR2_JEXTSEL_TIM5_TRGO = 11U, /**< Timer 5 TRGO event. */
    PLAY32_ADC_CR2_JEXTSEL_EXTI_15   = 15U  /**< EXTI line 15 external interrupt. */
} PLAY32_ADC_CR2_InjectedTriggerSource;

typedef PLAY32_ADC_State       PLAY32_ADC_CR2_ConverterEnable;       /**< ADON power-on enable type. */
typedef PLAY32_ADC_State       PLAY32_ADC_CR2_ContinuousConversion;  /**< CONT mode enable type. */
typedef PLAY32_ADC_State       PLAY32_ADC_CR2_DmaEnable;             /**< DMA mode enable type. */
typedef PLAY32_ADC_TriggerEdge PLAY32_ADC_CR2_InjectedTriggerEdge;   /**< JEXTEN[1:0] polarity type. */
typedef PLAY32_ADC_State       PLAY32_ADC_CR2_InjectedSoftwareStart; /**< JSWSTART trigger type. */
typedef PLAY32_ADC_TriggerEdge PLAY32_ADC_CR2_RegularTriggerEdge;    /**< EXTEN[1:0] polarity type. */
typedef PLAY32_ADC_State       PLAY32_ADC_CR2_RegularSoftwareStart;  /**< SWSTART trigger type. */

#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_ADC_CR2_Types */
/**
 * @defgroup PLAY32_ADC_SMPR1_Types ADC Sample Time Register 1 (ADC_SMPR1)
 * @brief Bit positions, masks, and sample time types for ADC_SMPR1 (offset 0x0C, channels 10-18).
 * @{
 */
#pragma region ADC_SMPR1_REGISTER

#pragma region ADC_SMPR1_REGISTER_POSITION
#define PLAY32_ADC_SMPR1_SMP10_POS      (0U)  /**< Bits [2:0]: Channel 10 sample time selection position. */
#define PLAY32_ADC_SMPR1_SMP11_POS      (3U)  /**< Bits [5:3]: Channel 11 sample time selection position. */
#define PLAY32_ADC_SMPR1_SMP12_POS      (6U)  /**< Bits [8:6]: Channel 12 sample time selection position. */
#define PLAY32_ADC_SMPR1_SMP13_POS      (9U)  /**< Bits [11:9]: Channel 13 sample time selection position. */
#define PLAY32_ADC_SMPR1_SMP14_POS      (12U) /**< Bits [14:12]: Channel 14 sample time selection position. */
#define PLAY32_ADC_SMPR1_SMP15_POS      (15U) /**< Bits [17:15]: Channel 15 sample time selection position. */
#define PLAY32_ADC_SMPR1_SMP16_POS      (18U) /**< Bits [20:18]: Channel 16 sample time selection position. */
#define PLAY32_ADC_SMPR1_SMP17_POS      (21U) /**< Bits [23:21]: Channel 17 sample time selection position. */
#define PLAY32_ADC_SMPR1_SMP18_POS      (24U) /**< Bits [26:24]: Channel 18 sample time selection position. */
#pragma endregion

#pragma region ADC_SMPR1_REGISTER_MASK
#define PLAY32_ADC_SMPR1_SMP10_MSK      (7UL << PLAY32_ADC_SMPR1_SMP10_POS) /**< Bits [2:0] mask (0x00000007). */
#define PLAY32_ADC_SMPR1_SMP11_MSK      (7UL << PLAY32_ADC_SMPR1_SMP11_POS) /**< Bits [5:3] mask (0x00000038). */
#define PLAY32_ADC_SMPR1_SMP12_MSK      (7UL << PLAY32_ADC_SMPR1_SMP12_POS) /**< Bits [8:6] mask (0x000001C0). */
#define PLAY32_ADC_SMPR1_SMP13_MSK      (7UL << PLAY32_ADC_SMPR1_SMP13_POS) /**< Bits [11:9] mask (0x00000E00). */
#define PLAY32_ADC_SMPR1_SMP14_MSK      (7UL << PLAY32_ADC_SMPR1_SMP14_POS) /**< Bits [14:12] mask (0x00007000). */
#define PLAY32_ADC_SMPR1_SMP15_MSK      (7UL << PLAY32_ADC_SMPR1_SMP15_POS) /**< Bits [17:15] mask (0x00038000). */
#define PLAY32_ADC_SMPR1_SMP16_MSK      (7UL << PLAY32_ADC_SMPR1_SMP16_POS) /**< Bits [20:18] mask (0x001C0000). */
#define PLAY32_ADC_SMPR1_SMP17_MSK      (7UL << PLAY32_ADC_SMPR1_SMP17_POS) /**< Bits [23:21] mask (0x00E00000). */
#define PLAY32_ADC_SMPR1_SMP18_MSK      (7UL << PLAY32_ADC_SMPR1_SMP18_POS) /**< Bits [26:24] mask (0x07000000). */
#pragma endregion

#pragma region ADC_SMPR1_REGISTER_ENUM
typedef PLAY32_ADC_SampleTime PLAY32_ADC_SMPR1_SampleTime; /**< Sample time selection type for channels 10-18. */
#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_ADC_SMPR1_Types */

/**
 * @defgroup PLAY32_ADC_SMPR2_Types ADC Sample Time Register 2 (ADC_SMPR2)
 * @brief Bit positions, masks, and sample time types for ADC_SMPR2 (offset 0x10, channels 0-9).
 * @{
 */
#pragma region ADC_SMPR2_REGISTER

#pragma region ADC_SMPR2_REGISTER_POSITION
#define PLAY32_ADC_SMPR2_SMP0_POS       (0U)  /**< Bits [2:0]: Channel 0 sample time selection position. */
#define PLAY32_ADC_SMPR2_SMP1_POS       (3U)  /**< Bits [5:3]: Channel 1 sample time selection position. */
#define PLAY32_ADC_SMPR2_SMP2_POS       (6U)  /**< Bits [8:6]: Channel 2 sample time selection position. */
#define PLAY32_ADC_SMPR2_SMP3_POS       (9U)  /**< Bits [11:9]: Channel 3 sample time selection position. */
#define PLAY32_ADC_SMPR2_SMP4_POS       (12U) /**< Bits [14:12]: Channel 4 sample time selection position. */
#define PLAY32_ADC_SMPR2_SMP5_POS       (15U) /**< Bits [17:15]: Channel 5 sample time selection position. */
#define PLAY32_ADC_SMPR2_SMP6_POS       (18U) /**< Bits [20:18]: Channel 6 sample time selection position. */
#define PLAY32_ADC_SMPR2_SMP7_POS       (21U) /**< Bits [23:21]: Channel 7 sample time selection position. */
#define PLAY32_ADC_SMPR2_SMP8_POS       (24U) /**< Bits [26:24]: Channel 8 sample time selection position. */
#define PLAY32_ADC_SMPR2_SMP9_POS       (27U) /**< Bits [29:27]: Channel 9 sample time selection position. */
#pragma endregion

#pragma region ADC_SMPR2_REGISTER_MASK
#define PLAY32_ADC_SMPR2_SMP0_MSK       (7UL << PLAY32_ADC_SMPR2_SMP0_POS) /**< Bits [2:0] mask (0x00000007). */
#define PLAY32_ADC_SMPR2_SMP1_MSK       (7UL << PLAY32_ADC_SMPR2_SMP1_POS) /**< Bits [5:3] mask (0x00000038). */
#define PLAY32_ADC_SMPR2_SMP2_MSK       (7UL << PLAY32_ADC_SMPR2_SMP2_POS) /**< Bits [8:6] mask (0x000001C0). */
#define PLAY32_ADC_SMPR2_SMP3_MSK       (7UL << PLAY32_ADC_SMPR2_SMP3_POS) /**< Bits [11:9] mask (0x00000E00). */
#define PLAY32_ADC_SMPR2_SMP4_MSK       (7UL << PLAY32_ADC_SMPR2_SMP4_POS) /**< Bits [14:12] mask (0x00007000). */
#define PLAY32_ADC_SMPR2_SMP5_MSK       (7UL << PLAY32_ADC_SMPR2_SMP5_POS) /**< Bits [17:15] mask (0x00038000). */
#define PLAY32_ADC_SMPR2_SMP6_MSK       (7UL << PLAY32_ADC_SMPR2_SMP6_POS) /**< Bits [20:18] mask (0x001C0000). */
#define PLAY32_ADC_SMPR2_SMP7_MSK       (7UL << PLAY32_ADC_SMPR2_SMP7_POS) /**< Bits [23:21] mask (0x00E00000). */
#define PLAY32_ADC_SMPR2_SMP8_MSK       (7UL << PLAY32_ADC_SMPR2_SMP8_POS) /**< Bits [26:24] mask (0x07000000). */
#define PLAY32_ADC_SMPR2_SMP9_MSK       (7UL << PLAY32_ADC_SMPR2_SMP9_POS) /**< Bits [29:27] mask (0x38000000). */
#pragma endregion

#pragma region ADC_SMPR2_REGISTER_ENUM
typedef PLAY32_ADC_SampleTime PLAY32_ADC_SMPR2_SampleTime; /**< Sample time selection type for channels 0-9. */
#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_ADC_SMPR2_Types */
/**
 * @defgroup PLAY32_ADC_JOFRx_Types ADC Injected Channel Data Offset Registers (ADC_JOFR1-JOFR4)
 * @brief Bit positions, masks, and offset value types for ADC_JOFR1-JOFR4 (offsets 0x14-0x20).
 * @{
 */
#pragma region ADC_JOFRx_REGISTER

#pragma region ADC_JOFRx_REGISTER_POSITION
#define PLAY32_ADC_JOFR1_JOFFSET1_POS   (0U) /**< Bits [11:0]: Data offset for injected channel 1 position. */
#define PLAY32_ADC_JOFR2_JOFFSET2_POS   (0U) /**< Bits [11:0]: Data offset for injected channel 2 position. */
#define PLAY32_ADC_JOFR3_JOFFSET3_POS   (0U) /**< Bits [11:0]: Data offset for injected channel 3 position. */
#define PLAY32_ADC_JOFR4_JOFFSET4_POS   (0U) /**< Bits [11:0]: Data offset for injected channel 4 position. */
#pragma endregion

#pragma region ADC_JOFRx_REGISTER_MASK
#define PLAY32_ADC_JOFR1_JOFFSET1_MSK   (0x0FFFUL << PLAY32_ADC_JOFR1_JOFFSET1_POS) /**< Bits [11:0] mask (0x00000FFF). */
#define PLAY32_ADC_JOFR2_JOFFSET2_MSK   (0x0FFFUL << PLAY32_ADC_JOFR2_JOFFSET2_POS) /**< Bits [11:0] mask (0x00000FFF). */
#define PLAY32_ADC_JOFR3_JOFFSET3_MSK   (0x0FFFUL << PLAY32_ADC_JOFR3_JOFFSET3_POS) /**< Bits [11:0] mask (0x00000FFF). */
#define PLAY32_ADC_JOFR4_JOFFSET4_MSK   (0x0FFFUL << PLAY32_ADC_JOFR4_JOFFSET4_POS) /**< Bits [11:0] mask (0x00000FFF). */
#pragma endregion

#pragma region ADC_JOFRx_REGISTER_ENUM
typedef uint16_t PLAY32_ADC_JOFR1_Offset; /**< 12-bit injected channel 1 subtraction offset (0-4095). */
typedef uint16_t PLAY32_ADC_JOFR2_Offset; /**< 12-bit injected channel 2 subtraction offset (0-4095). */
typedef uint16_t PLAY32_ADC_JOFR3_Offset; /**< 12-bit injected channel 3 subtraction offset (0-4095). */
typedef uint16_t PLAY32_ADC_JOFR4_Offset; /**< 12-bit injected channel 4 subtraction offset (0-4095). */
#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_ADC_JOFRx_Types */

/**
 * @defgroup PLAY32_ADC_WDG_Threshold_Types ADC Analog Watchdog Threshold Registers (ADC_HTR & ADC_LTR)
 * @brief Bit positions, masks, and threshold value types for ADC_HTR (0x24) and ADC_LTR (0x28).
 * @{
 */
#pragma region ADC_WDG_THRESHOLD_REGISTERS

#pragma region ADC_WDG_THRESHOLD_POSITION
#define PLAY32_ADC_HTR_HT_POS           (0U) /**< Bits [11:0]: Analog watchdog higher threshold position. */
#define PLAY32_ADC_LTR_LT_POS           (0U) /**< Bits [11:0]: Analog watchdog lower threshold position. */
#pragma endregion

#pragma region ADC_WDG_THRESHOLD_MASK
#define PLAY32_ADC_HTR_HT_MSK           (0x0FFFUL << PLAY32_ADC_HTR_HT_POS) /**< Bits [11:0] mask (0x00000FFF). */
#define PLAY32_ADC_LTR_LT_MSK           (0x0FFFUL << PLAY32_ADC_LTR_LT_POS) /**< Bits [11:0] mask (0x00000FFF). */
#pragma endregion

#pragma region ADC_WDG_THRESHOLD_ENUM
typedef uint16_t PLAY32_ADC_HTR_HighThreshold; /**< 12-bit analog watchdog upper threshold (default 0x0FFF). */
typedef uint16_t PLAY32_ADC_LTR_LowThreshold;  /**< 12-bit analog watchdog lower threshold (default 0x0000). */
#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_ADC_WDG_Threshold_Types */
/**
 * @defgroup PLAY32_ADC_SQRx_Types ADC Regular Sequence Registers (ADC_SQR1-SQR3)
 * @brief Bit positions, masks, and sequence length/channel types for ADC_SQR1-SQR3 (offsets 0x2C-0x34).
 * @{
 */
#pragma region ADC_SQRx_REGISTER

#pragma region ADC_SQRx_REGISTER_POSITION
/* ADC_SQR1 (offset 0x2C): Ranks 13-16 and Regular Channel Sequence Length L[3:0] */
#define PLAY32_ADC_SQR1_SQ13_POS        (0U)  /**< Bits [4:0]: 13th conversion in regular sequence position. */
#define PLAY32_ADC_SQR1_SQ14_POS        (5U)  /**< Bits [9:5]: 14th conversion in regular sequence position. */
#define PLAY32_ADC_SQR1_SQ15_POS        (10U) /**< Bits [14:10]: 15th conversion in regular sequence position. */
#define PLAY32_ADC_SQR1_SQ16_POS        (15U) /**< Bits [19:15]: 16th conversion in regular sequence position. */
#define PLAY32_ADC_SQR1_L_POS           (20U) /**< Bits [23:20]: Regular channel sequence length position. */

/* ADC_SQR2 (offset 0x30): Ranks 7-12 */
#define PLAY32_ADC_SQR2_SQ7_POS         (0U)  /**< Bits [4:0]: 7th conversion in regular sequence position. */
#define PLAY32_ADC_SQR2_SQ8_POS         (5U)  /**< Bits [9:5]: 8th conversion in regular sequence position. */
#define PLAY32_ADC_SQR2_SQ9_POS         (10U) /**< Bits [14:10]: 9th conversion in regular sequence position. */
#define PLAY32_ADC_SQR2_SQ10_POS        (15U) /**< Bits [19:15]: 10th conversion in regular sequence position. */
#define PLAY32_ADC_SQR2_SQ11_POS        (20U) /**< Bits [24:20]: 11th conversion in regular sequence position. */
#define PLAY32_ADC_SQR2_SQ12_POS        (25U) /**< Bits [29:25]: 12th conversion in regular sequence position. */

/* ADC_SQR3 (offset 0x34): Ranks 1-6 */
#define PLAY32_ADC_SQR3_SQ1_POS         (0U)  /**< Bits [4:0]: 1st conversion in regular sequence position. */
#define PLAY32_ADC_SQR3_SQ2_POS         (5U)  /**< Bits [9:5]: 2nd conversion in regular sequence position. */
#define PLAY32_ADC_SQR3_SQ3_POS         (10U) /**< Bits [14:10]: 3rd conversion in regular sequence position. */
#define PLAY32_ADC_SQR3_SQ4_POS         (15U) /**< Bits [19:15]: 4th conversion in regular sequence position. */
#define PLAY32_ADC_SQR3_SQ5_POS         (20U) /**< Bits [24:20]: 5th conversion in regular sequence position. */
#define PLAY32_ADC_SQR3_SQ6_POS         (25U) /**< Bits [29:25]: 6th conversion in regular sequence position. */
#pragma endregion

#pragma region ADC_SQRx_REGISTER_MASK
#define PLAY32_ADC_SQR1_SQ13_MSK        (0x1FUL << PLAY32_ADC_SQR1_SQ13_POS) /**< Bits [4:0] mask (0x0000001F). */
#define PLAY32_ADC_SQR1_SQ14_MSK        (0x1FUL << PLAY32_ADC_SQR1_SQ14_POS) /**< Bits [9:5] mask (0x000003E0). */
#define PLAY32_ADC_SQR1_SQ15_MSK        (0x1FUL << PLAY32_ADC_SQR1_SQ15_POS) /**< Bits [14:10] mask (0x00007C00). */
#define PLAY32_ADC_SQR1_SQ16_MSK        (0x1FUL << PLAY32_ADC_SQR1_SQ16_POS) /**< Bits [19:15] mask (0x000F8000). */
#define PLAY32_ADC_SQR1_L_MSK           (0x0FUL << PLAY32_ADC_SQR1_L_POS)    /**< Bits [23:20] mask (0x00F00000). */

#define PLAY32_ADC_SQR2_SQ7_MSK         (0x1FUL << PLAY32_ADC_SQR2_SQ7_POS)  /**< Bits [4:0] mask (0x0000001F). */
#define PLAY32_ADC_SQR2_SQ8_MSK         (0x1FUL << PLAY32_ADC_SQR2_SQ8_POS)  /**< Bits [9:5] mask (0x000003E0). */
#define PLAY32_ADC_SQR2_SQ9_MSK         (0x1FUL << PLAY32_ADC_SQR2_SQ9_POS)  /**< Bits [14:10] mask (0x00007C00). */
#define PLAY32_ADC_SQR2_SQ10_MSK        (0x1FUL << PLAY32_ADC_SQR2_SQ10_POS) /**< Bits [19:15] mask (0x000F8000). */
#define PLAY32_ADC_SQR2_SQ11_MSK        (0x1FUL << PLAY32_ADC_SQR2_SQ11_POS) /**< Bits [24:20] mask (0x01F00000). */
#define PLAY32_ADC_SQR2_SQ12_MSK        (0x1FUL << PLAY32_ADC_SQR2_SQ12_POS) /**< Bits [29:25] mask (0x3E000000). */

#define PLAY32_ADC_SQR3_SQ1_MSK         (0x1FUL << PLAY32_ADC_SQR3_SQ1_POS)  /**< Bits [4:0] mask (0x0000001F). */
#define PLAY32_ADC_SQR3_SQ2_MSK         (0x1FUL << PLAY32_ADC_SQR3_SQ2_POS)  /**< Bits [9:5] mask (0x000003E0). */
#define PLAY32_ADC_SQR3_SQ3_MSK         (0x1FUL << PLAY32_ADC_SQR3_SQ3_POS)  /**< Bits [14:10] mask (0x00007C00). */
#define PLAY32_ADC_SQR3_SQ4_MSK         (0x1FUL << PLAY32_ADC_SQR3_SQ4_POS)  /**< Bits [19:15] mask (0x000F8000). */
#define PLAY32_ADC_SQR3_SQ5_MSK         (0x1FUL << PLAY32_ADC_SQR3_SQ5_POS)  /**< Bits [24:20] mask (0x01F00000). */
#define PLAY32_ADC_SQR3_SQ6_MSK         (0x1FUL << PLAY32_ADC_SQR3_SQ6_POS)  /**< Bits [29:25] mask (0x3E000000). */
#pragma endregion

#pragma region ADC_SQRx_REGISTER_ENUM

/**
 * @brief  ADC regular group sequence length (`L[3:0]` in `ADC_SQR1`) enumeration (1 to 16 conversions).
 */
typedef enum {
    PLAY32_ADC_SQR1_LENGTH_1_CONVERSION   = 0U,  /**< 1 conversion in regular sequence. */
    PLAY32_ADC_SQR1_LENGTH_2_CONVERSIONS  = 1U,  /**< 2 conversions in regular sequence. */
    PLAY32_ADC_SQR1_LENGTH_3_CONVERSIONS  = 2U,  /**< 3 conversions in regular sequence. */
    PLAY32_ADC_SQR1_LENGTH_4_CONVERSIONS  = 3U,  /**< 4 conversions in regular sequence. */
    PLAY32_ADC_SQR1_LENGTH_5_CONVERSIONS  = 4U,  /**< 5 conversions in regular sequence. */
    PLAY32_ADC_SQR1_LENGTH_6_CONVERSIONS  = 5U,  /**< 6 conversions in regular sequence. */
    PLAY32_ADC_SQR1_LENGTH_7_CONVERSIONS  = 6U,  /**< 7 conversions in regular sequence. */
    PLAY32_ADC_SQR1_LENGTH_8_CONVERSIONS  = 7U,  /**< 8 conversions in regular sequence. */
    PLAY32_ADC_SQR1_LENGTH_9_CONVERSIONS  = 8U,  /**< 9 conversions in regular sequence. */
    PLAY32_ADC_SQR1_LENGTH_10_CONVERSIONS = 9U,  /**< 10 conversions in regular sequence. */
    PLAY32_ADC_SQR1_LENGTH_11_CONVERSIONS = 10U, /**< 11 conversions in regular sequence. */
    PLAY32_ADC_SQR1_LENGTH_12_CONVERSIONS = 11U, /**< 12 conversions in regular sequence. */
    PLAY32_ADC_SQR1_LENGTH_13_CONVERSIONS = 12U, /**< 13 conversions in regular sequence. */
    PLAY32_ADC_SQR1_LENGTH_14_CONVERSIONS = 13U, /**< 14 conversions in regular sequence. */
    PLAY32_ADC_SQR1_LENGTH_15_CONVERSIONS = 14U, /**< 15 conversions in regular sequence. */
    PLAY32_ADC_SQR1_LENGTH_16_CONVERSIONS = 15U  /**< 16 conversions in regular sequence. */
} PLAY32_ADC_SQR1_SequenceLength;

typedef PLAY32_ADC_Channel PLAY32_ADC_SQR1_SequenceChannel; /**< Regular sequence rank 13-16 channel type. */
typedef PLAY32_ADC_Channel PLAY32_ADC_SQR2_SequenceChannel; /**< Regular sequence rank 7-12 channel type. */
typedef PLAY32_ADC_Channel PLAY32_ADC_SQR3_SequenceChannel; /**< Regular sequence rank 1-6 channel type. */

#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_ADC_SQRx_Types */

/**
 * @defgroup PLAY32_ADC_JSQR_Types ADC Injected Sequence Register (ADC_JSQR)
 * @brief Bit positions, masks, and injected sequence types for ADC_JSQR (offset 0x38).
 * @{
 */
#pragma region ADC_JSQR_REGISTER

#pragma region ADC_JSQR_REGISTER_POSITION
#define PLAY32_ADC_JSQR_JSQ1_POS        (0U)  /**< Bits [4:0]: 1st conversion in injected sequence position. */
#define PLAY32_ADC_JSQR_JSQ2_POS        (5U)  /**< Bits [9:5]: 2nd conversion in injected sequence position. */
#define PLAY32_ADC_JSQR_JSQ3_POS        (10U) /**< Bits [14:10]: 3rd conversion in injected sequence position. */
#define PLAY32_ADC_JSQR_JSQ4_POS        (15U) /**< Bits [19:15]: 4th conversion in injected sequence position. */
#define PLAY32_ADC_JSQR_JL_POS          (20U) /**< Bits [21:20]: Injected sequence length position. */
#pragma endregion

#pragma region ADC_JSQR_REGISTER_MASK
#define PLAY32_ADC_JSQR_JSQ1_MSK        (0x1FUL << PLAY32_ADC_JSQR_JSQ1_POS) /**< Bits [4:0] mask (0x0000001F). */
#define PLAY32_ADC_JSQR_JSQ2_MSK        (0x1FUL << PLAY32_ADC_JSQR_JSQ2_POS) /**< Bits [9:5] mask (0x000003E0). */
#define PLAY32_ADC_JSQR_JSQ3_MSK        (0x1FUL << PLAY32_ADC_JSQR_JSQ3_POS) /**< Bits [14:10] mask (0x00007C00). */
#define PLAY32_ADC_JSQR_JSQ4_MSK        (0x1FUL << PLAY32_ADC_JSQR_JSQ4_POS) /**< Bits [19:15] mask (0x000F8000). */
#define PLAY32_ADC_JSQR_JL_MSK          (3UL << PLAY32_ADC_JSQR_JL_POS)      /**< Bits [21:20] mask (0x00300000). */
#pragma endregion

#pragma region ADC_JSQR_REGISTER_ENUM

/**
 * @brief  ADC injected group sequence length (`JL[1:0]`) enumeration (1 to 4 conversions).
 * @note   When `JL < 3`, hardware executes conversions starting from `JSQ[4 - JL]` up to `JSQ4`.
 */
typedef enum {
    PLAY32_ADC_JSQR_LENGTH_1_CONVERSION  = 0U, /**< 1 conversion (executes JSQ4). */
    PLAY32_ADC_JSQR_LENGTH_2_CONVERSIONS = 1U, /**< 2 conversions (executes JSQ3 -> JSQ4). */
    PLAY32_ADC_JSQR_LENGTH_3_CONVERSIONS = 2U, /**< 3 conversions (executes JSQ2 -> JSQ3 -> JSQ4). */
    PLAY32_ADC_JSQR_LENGTH_4_CONVERSIONS = 3U  /**< 4 conversions (executes JSQ1 -> JSQ2 -> JSQ3 -> JSQ4). */
} PLAY32_ADC_JSQR_SequenceLength;

typedef PLAY32_ADC_Channel PLAY32_ADC_JSQR_SequenceChannel; /**< Injected sequence rank 1-4 channel type. */

#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_ADC_JSQR_Types */
/**
 * @defgroup PLAY32_ADC_Data_Types ADC Data Registers (ADC_JDR1-JDR4 & ADC_DR)
 * @brief Bit positions, masks, and conversion result types for JDR1-JDR4 (0x3C-0x48) and DR (0x4C).
 * @{
 */
#pragma region ADC_DATA_REGISTERS

#pragma region ADC_DATA_REGISTER_POSITION
#define PLAY32_ADC_JDR1_JDATA_POS       (0U) /**< Bits [15:0]: Injected channel 1 conversion data position. */
#define PLAY32_ADC_JDR2_JDATA_POS       (0U) /**< Bits [15:0]: Injected channel 2 conversion data position. */
#define PLAY32_ADC_JDR3_JDATA_POS       (0U) /**< Bits [15:0]: Injected channel 3 conversion data position. */
#define PLAY32_ADC_JDR4_JDATA_POS       (0U) /**< Bits [15:0]: Injected channel 4 conversion data position. */
#define PLAY32_ADC_DR_DATA_POS          (0U) /**< Bits [15:0]: Regular channel conversion data position. */
#pragma endregion

#pragma region ADC_DATA_REGISTER_MASK
#define PLAY32_ADC_JDR1_JDATA_MSK       (0xFFFFUL << PLAY32_ADC_JDR1_JDATA_POS) /**< Bits [15:0] mask (0x0000FFFF). */
#define PLAY32_ADC_JDR2_JDATA_MSK       (0xFFFFUL << PLAY32_ADC_JDR2_JDATA_POS) /**< Bits [15:0] mask (0x0000FFFF). */
#define PLAY32_ADC_JDR3_JDATA_MSK       (0xFFFFUL << PLAY32_ADC_JDR3_JDATA_POS) /**< Bits [15:0] mask (0x0000FFFF). */
#define PLAY32_ADC_JDR4_JDATA_MSK       (0xFFFFUL << PLAY32_ADC_JDR4_JDATA_POS) /**< Bits [15:0] mask (0x0000FFFF). */
#define PLAY32_ADC_DR_DATA_MSK          (0xFFFFUL << PLAY32_ADC_DR_DATA_POS)    /**< Bits [15:0] mask (0x0000FFFF). */
#pragma endregion

#pragma region ADC_DATA_REGISTER_ENUM
typedef int16_t  PLAY32_ADC_JDR1_Data; /**< Injected channel 1 data (signed two's complement after JOFR1 offset). */
typedef int16_t  PLAY32_ADC_JDR2_Data; /**< Injected channel 2 data (signed two's complement after JOFR2 offset). */
typedef int16_t  PLAY32_ADC_JDR3_Data; /**< Injected channel 3 data (signed two's complement after JOFR3 offset). */
typedef int16_t  PLAY32_ADC_JDR4_Data; /**< Injected channel 4 data (signed two's complement after JOFR4 offset). */
typedef uint16_t PLAY32_ADC_DR_Data;   /**< Regular conversion result (12/10/8/6-bit aligned per CR2::ALIGN). */
#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_ADC_Data_Types */

/**
 * @defgroup PLAY32_ADC_CCR_Types ADC Common Control Register (ADC_CCR)
 * @brief Bit positions, masks, and common control enumerations for ADC_CCR (offset 0x304).
 * @{
 */
#pragma region ADC_CCR_REGISTER

#pragma region ADC_CCR_REGISTER_POSITION
#define PLAY32_ADC_CCR_ADCPRE_POS       (16U) /**< Bits [17:16]: ADC clock prescaler position. */
#define PLAY32_ADC_CCR_VBATE_POS        (22U) /**< Bit 22: VBAT channel enable position. */
#define PLAY32_ADC_CCR_TSVREFE_POS      (23U) /**< Bit 23: Temperature sensor and VREFINT enable position. */
#pragma endregion

#pragma region ADC_CCR_REGISTER_MASK
#define PLAY32_ADC_CCR_ADCPRE_MSK       (3UL << PLAY32_ADC_CCR_ADCPRE_POS)  /**< Bits [17:16] mask (0x00030000). */
#define PLAY32_ADC_CCR_VBATE_MSK        (1UL << PLAY32_ADC_CCR_VBATE_POS)   /**< Bit 22 mask (0x00400000). */
#define PLAY32_ADC_CCR_TSVREFE_MSK      (1UL << PLAY32_ADC_CCR_TSVREFE_POS) /**< Bit 23 mask (0x00800000). */
#pragma endregion

#pragma region ADC_CCR_REGISTER_ENUM

/**
 * @brief  ADC APB2 clock prescaler (`ADCPRE[1:0]`) enumeration.
 * @warning Ensure `PCLK2 / ADCPRE <= 36 MHz` (`VDD >= 2.4 V`) or `<= 18 MHz` (`VDD < 2.4 V`).
 */
typedef enum {
    PLAY32_ADC_CCR_PRESCALER_DIV2 = 0U, /**< PCLK2 divided by 2. */
    PLAY32_ADC_CCR_PRESCALER_DIV4 = 1U, /**< PCLK2 divided by 4. */
    PLAY32_ADC_CCR_PRESCALER_DIV6 = 2U, /**< PCLK2 divided by 6. */
    PLAY32_ADC_CCR_PRESCALER_DIV8 = 3U  /**< PCLK2 divided by 8. */
} PLAY32_ADC_CCR_Prescaler;

typedef PLAY32_ADC_State PLAY32_ADC_CCR_VbatEnable;        /**< VBATE channel enable type. */
typedef PLAY32_ADC_State PLAY32_ADC_CCR_TempVrefintEnable; /**< TSVREFE sensor/reference enable type. */

#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_ADC_CCR_Types */

/** @} */ /* End of PLAY32_ADC */

#endif /* PLAY32_ADC_TYPES_H */
