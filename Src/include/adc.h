/**
 * @file    adc.h
 * @author  Eugene Litvin
 * @brief   Hardware register mapping and X-Macro code generator API
 *          for Analog-to-Digital Converter (ADC1 & ADC Common) of STM32F401 MCU.
 * @version 1.0.0
 * @date    2027-01-01
 *
 * @note    Uses advanced Computed Macro Calls for linear register dispatching,
 *          providing zero-cost abstractions and eliminating code duplication.
 *
 * @license This project is open-source, free, and community-driven.
 *          Distributed under the MIT License. See LICENSE for details.
 *          Feel free to use, modify, and distribute for any purpose.
 */

#ifndef PLAY32_ADC_H
#define PLAY32_ADC_H

#include "adc_types.h"

/**
 * @addtogroup PLAY32_ADC
 * @{
 */

/**
 * @defgroup PLAY32_ADC_Driver ADC Register Accessor Generator API
 * @brief X-Macro descriptor tables and compile-time inline register accessor functions.
 * @{
 */

/**
 * @brief  Master X-Macro descriptor table for `ADC1` registers (`PLAY32_ADC_TypeDef`).
 * @details Maps each ADC control, status, sequence, and data field to its hardware register,
 *          bitfield mnemonic, strict typedef from @ref adc_types.h, and hardware access mode
 *          using the signature: `X(func_suffix, reg_name, bit_name, type_suffix, access_mode)`.
 *          Access modes:
 *          - `SET_RMW`: Read-modify-write setter + getter.
 *          - `RC_W0`  : Read-only getter + atomic `clear_<name>` (writes `~MSK` so other flags stay intact).
 *          - `RO`     : Read-only getter only (no setter or clear emitted).
 *
 * @param  X  Generator macro invoked once per register field entry.
 * @see    PLAY32_ADC_TypeDef
 */
#define ADC_REGISTERS_TABLE(X) \
/************************ ADC SR REGISTER *********************************************/\
X(analog_watchdog_flag,          SR,    AWD,      AnalogWatchdogFlag,          RC_W0   )\
X(end_of_conversion_flag,        SR,    EOC,      EndOfConversionFlag,         RC_W0   )\
X(injected_end_of_conv_flag,     SR,    JEOC,     InjectedEndOfConvFlag,       RC_W0   )\
X(injected_start_flag,           SR,    JSTRT,    InjectedStartFlag,           RC_W0   )\
X(regular_start_flag,            SR,    STRT,     RegularStartFlag,            RC_W0   )\
X(overrun_flag,                  SR,    OVR,      OverrunFlag,                 RC_W0   )\
\
/************************ ADC CR1 REGISTER ********************************************/\
X(watchdog_channel,              CR1,   AWDCH,    WatchdogChannel,             SET_RMW )\
X(eoc_interrupt,                 CR1,   EOCIE,    EndOfConversionInterrupt,    SET_RMW )\
X(watchdog_interrupt,            CR1,   AWDIE,    AnalogWatchdogInterrupt,     SET_RMW )\
X(jeoc_interrupt,                CR1,   JEOCIE,   InjectedEndOfConvInterrupt,  SET_RMW )\
X(scan_mode,                     CR1,   SCAN,     ScanMode,                    SET_RMW )\
X(watchdog_scope,                CR1,   AWDSGL,   WatchdogScope,               SET_RMW )\
X(auto_injected_conversion,      CR1,   JAUTO,    AutoInjectedConversion,      SET_RMW )\
X(discontinuous_mode,            CR1,   DISCEN,   DiscontinuousMode,           SET_RMW )\
X(injected_discontinuous_mode,   CR1,   JDISCEN,  InjectedDiscontinuousMode,   SET_RMW )\
X(discontinuous_count,           CR1,   DISCNUM,  DiscontinuousCount,          SET_RMW )\
X(injected_watchdog,             CR1,   JAWDEN,   InjectedWatchdog,            SET_RMW )\
X(regular_watchdog,              CR1,   AWDEN,    RegularWatchdog,             SET_RMW )\
X(resolution,                    CR1,   RES,      Resolution,                  SET_RMW )\
X(overrun_interrupt,             CR1,   OVRIE,    OverrunInterrupt,            SET_RMW )\
\
/************************ ADC CR2 REGISTER ********************************************/\
X(converter_enable,              CR2,   ADON,     ConverterEnable,             SET_RMW )\
X(continuous_conversion,         CR2,   CONT,     ContinuousConversion,        SET_RMW )\
X(dma_enable,                    CR2,   DMA,      DmaEnable,                   SET_RMW )\
X(dma_request_mode,              CR2,   DDS,      DmaRequestMode,              SET_RMW )\
X(eoc_mode,                      CR2,   EOCS,     EndOfConversionMode,         SET_RMW )\
X(data_alignment,                CR2,   ALIGN,    DataAlignment,               SET_RMW )\
X(injected_trigger_source,       CR2,   JEXTSEL,  InjectedTriggerSource,       SET_RMW )\
X(injected_trigger_edge,         CR2,   JEXTEN,   InjectedTriggerEdge,         SET_RMW )\
X(injected_software_start,       CR2,   JSWSTART, InjectedSoftwareStart,       SET_RMW )\
X(regular_trigger_source,        CR2,   EXTSEL,   RegularTriggerSource,        SET_RMW )\
X(regular_trigger_edge,          CR2,   EXTEN,    RegularTriggerEdge,          SET_RMW )\
X(regular_software_start,        CR2,   SWSTART,  RegularSoftwareStart,        SET_RMW )\
\
/************************ ADC SMPR1 REGISTER ******************************************/\
X(sample_time10,                 SMPR1, SMP10,    SampleTime,                  SET_RMW )\
X(sample_time11,                 SMPR1, SMP11,    SampleTime,                  SET_RMW )\
X(sample_time12,                 SMPR1, SMP12,    SampleTime,                  SET_RMW )\
X(sample_time13,                 SMPR1, SMP13,    SampleTime,                  SET_RMW )\
X(sample_time14,                 SMPR1, SMP14,    SampleTime,                  SET_RMW )\
X(sample_time15,                 SMPR1, SMP15,    SampleTime,                  SET_RMW )\
X(sample_time16,                 SMPR1, SMP16,    SampleTime,                  SET_RMW )\
X(sample_time17,                 SMPR1, SMP17,    SampleTime,                  SET_RMW )\
X(sample_time18,                 SMPR1, SMP18,    SampleTime,                  SET_RMW )\
\
/************************ ADC SMPR2 REGISTER ******************************************/\
X(sample_time0,                  SMPR2, SMP0,     SampleTime,                  SET_RMW )\
X(sample_time1,                  SMPR2, SMP1,     SampleTime,                  SET_RMW )\
X(sample_time2,                  SMPR2, SMP2,     SampleTime,                  SET_RMW )\
X(sample_time3,                  SMPR2, SMP3,     SampleTime,                  SET_RMW )\
X(sample_time4,                  SMPR2, SMP4,     SampleTime,                  SET_RMW )\
X(sample_time5,                  SMPR2, SMP5,     SampleTime,                  SET_RMW )\
X(sample_time6,                  SMPR2, SMP6,     SampleTime,                  SET_RMW )\
X(sample_time7,                  SMPR2, SMP7,     SampleTime,                  SET_RMW )\
X(sample_time8,                  SMPR2, SMP8,     SampleTime,                  SET_RMW )\
X(sample_time9,                  SMPR2, SMP9,     SampleTime,                  SET_RMW )\
/************************ ADC JOFR1-JOFR4 REGISTERS ****************************************/\
X(injected_offset1,              JOFR1, JOFFSET1, Offset,                      SET_RMW )\
X(injected_offset2,              JOFR2, JOFFSET2, Offset,                      SET_RMW )\
X(injected_offset3,              JOFR3, JOFFSET3, Offset,                      SET_RMW )\
X(injected_offset4,              JOFR4, JOFFSET4, Offset,                      SET_RMW )\
\
/************************ ADC HTR & LTR REGISTERS ******************************************/\
X(watchdog_high_threshold,       HTR,   HT,       HighThreshold,               SET_RMW )\
X(watchdog_low_threshold,        LTR,   LT,       LowThreshold,                SET_RMW )\
\
/************************ ADC SQR1 REGISTER ************************************************/\
X(regular_sequence13,            SQR1,  SQ13,     SequenceChannel,             SET_RMW )\
X(regular_sequence14,            SQR1,  SQ14,     SequenceChannel,             SET_RMW )\
X(regular_sequence15,            SQR1,  SQ15,     SequenceChannel,             SET_RMW )\
X(regular_sequence16,            SQR1,  SQ16,     SequenceChannel,             SET_RMW )\
X(regular_sequence_length,       SQR1,  L,        SequenceLength,              SET_RMW )\
\
/************************ ADC SQR2 REGISTER ************************************************/\
X(regular_sequence7,             SQR2,  SQ7,      SequenceChannel,             SET_RMW )\
X(regular_sequence8,             SQR2,  SQ8,      SequenceChannel,             SET_RMW )\
X(regular_sequence9,             SQR2,  SQ9,      SequenceChannel,             SET_RMW )\
X(regular_sequence10,            SQR2,  SQ10,     SequenceChannel,             SET_RMW )\
X(regular_sequence11,            SQR2,  SQ11,     SequenceChannel,             SET_RMW )\
X(regular_sequence12,            SQR2,  SQ12,     SequenceChannel,             SET_RMW )\
\
/************************ ADC SQR3 REGISTER ************************************************/\
X(regular_sequence1,             SQR3,  SQ1,      SequenceChannel,             SET_RMW )\
X(regular_sequence2,             SQR3,  SQ2,      SequenceChannel,             SET_RMW )\
X(regular_sequence3,             SQR3,  SQ3,      SequenceChannel,             SET_RMW )\
X(regular_sequence4,             SQR3,  SQ4,      SequenceChannel,             SET_RMW )\
X(regular_sequence5,             SQR3,  SQ5,      SequenceChannel,             SET_RMW )\
X(regular_sequence6,             SQR3,  SQ6,      SequenceChannel,             SET_RMW )\
\
/************************ ADC JSQR REGISTER ************************************************/\
X(injected_sequence1,            JSQR,  JSQ1,     SequenceChannel,             SET_RMW )\
X(injected_sequence2,            JSQR,  JSQ2,     SequenceChannel,             SET_RMW )\
X(injected_sequence3,            JSQR,  JSQ3,     SequenceChannel,             SET_RMW )\
X(injected_sequence4,            JSQR,  JSQ4,     SequenceChannel,             SET_RMW )\
X(injected_sequence_length,      JSQR,  JL,       SequenceLength,              SET_RMW )\
\
/************************ ADC JDR1-JDR4 & DR REGISTERS *************************************/\
X(injected_data1,                JDR1,  JDATA,    Data,                        RO      )\
X(injected_data2,                JDR2,  JDATA,    Data,                        RO      )\
X(injected_data3,                JDR3,  JDATA,    Data,                        RO      )\
X(injected_data4,                JDR4,  JDATA,    Data,                        RO      )\
X(regular_data,                  DR,    DATA,     Data,                        RO      )

/**
 * @brief  Master X-Macro descriptor table for `ADC_COMMON` registers (`PLAY32_ADC_Common_TypeDef`).
 * @param  X  Generator macro invoked once per common register field entry.
 * @see    PLAY32_ADC_Common_TypeDef
 */
#define ADC_COMMON_REGISTERS_TABLE(X) \
/************************ ADC CCR REGISTER *************************************************/\
X(prescaler,                     CCR,   ADCPRE,   Prescaler,                   SET_RMW )\
X(vbat_enable,                   CCR,   VBATE,    VbatEnable,                  SET_RMW )\
X(temp_vrefint_enable,           CCR,   TSVREFE,  TempVrefintEnable,           SET_RMW )
/*----------------------------------------------------------------------------
 * ADC1 Writer / Flag-Clear Generators (Dispatched by 5th column: SET_RMW, RC_W0, RO)
 *----------------------------------------------------------------------------*/

/**
 * @brief  Generates a read-modify-write `static inline` setter for `ADC1` registers.
 */
#define GEN_ADC_SET_RMW(short_name, _reg, _sub_reg, _type)                                          \
    /**                                                                                             \
     * @brief  Sets the @c _sub_reg field (@c short_name) in @c ADC_##_reg.                         \
     * @param[in,out] adc    Pointer to ADC peripheral instance (@ref PLAY32_ADC1).                 \
     * @param[in]     value  Typed value to write (@see PLAY32_ADC_##_reg##_##_type).               \
     */                                                                                             \
    static inline void play32_adc_set_##short_name(                                                 \
        PLAY32_ADC_TypeDef *adc,                                                                    \
        const PLAY32_ADC_##_reg##_##_type value                                                     \
    ) {                                                                                             \
        adc->_reg = (adc->_reg & ~(PLAY32_ADC_##_reg##_##_sub_reg##_MSK))                           \
            | (((uint32_t)value << (PLAY32_ADC_##_reg##_##_sub_reg##_POS))                          \
            & (PLAY32_ADC_##_reg##_##_sub_reg##_MSK));                                              \
    }

/**
 * @brief  Generates an atomic `rc_w0` flag-clear `static inline` function for `ADC_SR`.
 * @details Writes `~MSK` directly to `ADC_SR` so all other active `rc_w0` flags stay `1`
 *          and are not inadvertently cleared by a read-modify-write cycle.
 */
#define GEN_ADC_RC_W0(short_name, _reg, _sub_reg, _type)                                            \
    /**                                                                                             \
     * @brief  Clears the @c _sub_reg status flag (@c short_name) in @c ADC_##_reg (`rc_w0`).        \
     * @param[in,out] adc  Pointer to ADC peripheral instance (@ref PLAY32_ADC1).                   \
     */                                                                                             \
    static inline void play32_adc_clear_##short_name(                                               \
        PLAY32_ADC_TypeDef *adc                                                                     \
    ) {                                                                                             \
        adc->_reg = ~(PLAY32_ADC_##_reg##_##_sub_reg##_MSK);                                        \
    }

/** @brief Read-only field guard: emits no setter function. */
#define GEN_ADC_RO(short_name, _reg, _sub_reg, _type) /* Read-only: no setter emitted */

/** @brief Dispatches writer/clearer generation based on the table's access-mode column. */
#define DISPATCH_ADC_WRITER(short_name, _reg, _sub_reg, _type, mode)                                \
    GEN_ADC_##mode(short_name, _reg, _sub_reg, _type)

/*----------------------------------------------------------------------------
 * ADC1 Reader Generators
 *----------------------------------------------------------------------------*/

/**
 * @brief  Generates a `static inline` getter for a readable `ADC1` register field.
 */
#define GEN_ADC_GET_COMMON(short_name, _reg, _sub_reg, _type)                                       \
    /**                                                                                             \
     * @brief  Gets the current @c _sub_reg field (@c short_name) from @c ADC_##_reg.               \
     * @param[in] adc  Const pointer to ADC peripheral instance (@ref PLAY32_ADC1).                 \
     * @return Current field value cast to @ref PLAY32_ADC_##_reg##_##_type.                        \
     */                                                                                             \
    static inline PLAY32_ADC_##_reg##_##_type play32_adc_get_##short_name(                          \
        const PLAY32_ADC_TypeDef *adc                                                               \
    ) {                                                                                             \
        return (PLAY32_ADC_##_reg##_##_type)                                                        \
            ((adc->_reg & (PLAY32_ADC_##_reg##_##_sub_reg##_MSK))                                   \
            >> (PLAY32_ADC_##_reg##_##_sub_reg##_POS));                                             \
    }

#define GET_ADC_SET_RMW(short_name, _reg, _sub_reg, _type) GEN_ADC_GET_COMMON(short_name, _reg, _sub_reg, _type)
#define GET_ADC_RC_W0(short_name, _reg, _sub_reg, _type)   GEN_ADC_GET_COMMON(short_name, _reg, _sub_reg, _type)
#define GET_ADC_RO(short_name, _reg, _sub_reg, _type)      GEN_ADC_GET_COMMON(short_name, _reg, _sub_reg, _type)

/** @brief Dispatches reader generation based on the table's access-mode column. */
#define DISPATCH_ADC_READER(short_name, _reg, _sub_reg, _type, mode)                                \
    GET_ADC_##mode(short_name, _reg, _sub_reg, _type)

/*----------------------------------------------------------------------------
 * ADC Common (ADC_CCR) Writer & Reader Generators
 *----------------------------------------------------------------------------*/

#define GEN_ADC_COMMON_SET_RMW(short_name, _reg, _sub_reg, _type)                                   \
    static inline void play32_adc_common_set_##short_name(                                          \
        PLAY32_ADC_Common_TypeDef *adc_common,                                                      \
        const PLAY32_ADC_##_reg##_##_type value                                                     \
    ) {                                                                                             \
        adc_common->_reg = (adc_common->_reg & ~(PLAY32_ADC_##_reg##_##_sub_reg##_MSK))             \
            | (((uint32_t)value << (PLAY32_ADC_##_reg##_##_sub_reg##_POS))                          \
            & (PLAY32_ADC_##_reg##_##_sub_reg##_MSK));                                              \
    }

#define GEN_ADC_COMMON_GET_COMMON(short_name, _reg, _sub_reg, _type)                                \
    static inline PLAY32_ADC_##_reg##_##_type play32_adc_common_get_##short_name(                   \
        const PLAY32_ADC_Common_TypeDef *adc_common                                                 \
    ) {                                                                                             \
        return (PLAY32_ADC_##_reg##_##_type)                                                        \
            ((adc_common->_reg & (PLAY32_ADC_##_reg##_##_sub_reg##_MSK))                            \
            >> (PLAY32_ADC_##_reg##_##_sub_reg##_POS));                                             \
    }

#define DISPATCH_ADC_COMMON_WRITER(short_name, _reg, _sub_reg, _type, mode)                         \
    GEN_ADC_COMMON_##mode(short_name, _reg, _sub_reg, _type)

#define DISPATCH_ADC_COMMON_READER(short_name, _reg, _sub_reg, _type, mode)                         \
    GEN_ADC_COMMON_GET_COMMON(short_name, _reg, _sub_reg, _type)

/* Instantiate all ADC1 and ADC Common inline functions */
ADC_REGISTERS_TABLE(DISPATCH_ADC_WRITER)
ADC_REGISTERS_TABLE(DISPATCH_ADC_READER)
ADC_COMMON_REGISTERS_TABLE(DISPATCH_ADC_COMMON_WRITER)
ADC_COMMON_REGISTERS_TABLE(DISPATCH_ADC_COMMON_READER)

#undef GEN_ADC_SET_RMW
#undef GEN_ADC_RC_W0
#undef GEN_ADC_RO
#undef DISPATCH_ADC_WRITER
#undef GEN_ADC_GET_COMMON
#undef GET_ADC_SET_RMW
#undef GET_ADC_RC_W0
#undef GET_ADC_RO
#undef DISPATCH_ADC_READER
#undef GEN_ADC_COMMON_SET_RMW
#undef GEN_ADC_COMMON_GET_COMMON
#undef DISPATCH_ADC_COMMON_WRITER
#undef DISPATCH_ADC_COMMON_READER

/** @} */ /* End of PLAY32_ADC_Driver */
/** @} */ /* End of PLAY32_ADC */

#endif /* PLAY32_ADC_H */
