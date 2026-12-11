/**
 * @file    i2c.h
 * @author  Eugene Litvin
 * @brief   Hardware register mapping and X-Macro code generator API
 *          for Inter-Integrated Circuit Interface (I2C) of STM32F401 CCU.
 * @version 1.0.0
 * @date    2026-12-11
 *
 * @note    Uses advanced Computed Macro Calls for linear register dispatching,
 *          providing zero-cost abstractions and eliminating code duplication.
 *
 * @license This project is open-source, free, and community-driven.
 *          Distributed under the MIT License. See LICENSE for details.
 *          Feel free to use, modify, and distribute for any purpose.
 */

#ifndef PLAY32_I2C_H
#define PLAY32_I2C_H

#include "i2c_types.h"

/**
 * @addtogroup PLAY32_I2C
 * @{
 */

/**
 * @defgroup PLAY32_I2C_Driver I2C Register Accessor Generator API
 * @brief X-Macro descriptor table and compile-time inline register accessor functions.
 * @{
 */

/**
 * @brief  Master X-Macro descriptor table for I2C peripherals (`PLAY32_I2C1`..`PLAY32_I2C3`).
 * @details Maps each configuration, address, data, status/error flag, clock timing, or noise filter
 *          field to its hardware register, bitfield mnemonic, strict typedef from @ref i2c_types.h,
 *          and hardware access mode using the signature:
 *          `X(func_suffix, reg_name, bit_name, type_suffix, access_mode)`.
 *
 * @param  X  Generator macro invoked once per register field entry.
 *
 * @warning Ensure Doxygen is configured with `MACRO_EXPANSION = YES` if you want
 *          expanded inline functions to appear in the generated API documentation.
 * @see    PLAY32_I2C_TypeDef
 * @see    PLAY32_I2C1
 * @see    PLAY32_I2C2
 * @see    PLAY32_I2C3
 */
#define I2C_REGISTERS_TABLE(X) \
/************************************************* I2C CR1 REGISTER ***************************************************/\
X(peripheral_enable,                               CR1,          PE,            PeripheralEnable,                  SET_RMW     )\
X(smbus_mode,                                      CR1,          SMBUS,         SmbusMode,                         SET_RMW     )\
X(smbus_type,                                      CR1,          SMBTYPE,       SmbusType,                         SET_RMW     )\
X(arp_enable,                                      CR1,          ENARP,         ArpEnable,                         SET_RMW     )\
X(pec_enable,                                      CR1,          ENPEC,         PecEnable,                         SET_RMW     )\
X(general_call_enable,                             CR1,          ENGC,          GeneralCallEnable,                 SET_RMW     )\
X(no_stretch,                                      CR1,          NOSTRETCH,     NoStretch,                         SET_RMW     )\
X(start_generation,                                CR1,          START,         StartGeneration,                   SET_RMW     )\
X(stop_generation,                                 CR1,          STOP,          StopGeneration,                    SET_RMW     )\
X(acknowledge_enable,                              CR1,          ACK,           AcknowledgeEnable,                 SET_RMW     )\
X(ack_position,                                    CR1,          POS,           AckPosition,                       SET_RMW     )\
X(pec_transfer,                                    CR1,          PEC,           PecTransfer,                       SET_RMW     )\
X(smbus_alert,                                     CR1,          ALERT,         SmbusAlert,                        SET_RMW     )\
X(software_reset,                                  CR1,          SWRST,         SoftwareReset,                     SET_RMW     )\
\
/************************************************* I2C CR2 REGISTER ***************************************************/\
X(peripheral_clock_freq_mhz,                       CR2,          FREQ,          PeripheralClockFreqMHz,    SET_RMW     )\
X(error_interrupt_enable,                          CR2,          ITERREN,       ErrorInterruptEnable,      SET_RMW     )\
X(event_interrupt_enable,                          CR2,          ITEVTEN,       EventInterruptEnable,      SET_RMW     )\
X(buffer_interrupt_enable,                         CR2,          ITBUFEN,       BufferInterruptEnable,     SET_RMW     )\
X(dma_enable,                                      CR2,          DMAEN,         DmaEnable,                 SET_RMW     )\
X(dma_last_transfer,                               CR2,          LAST,          DmaLastTransfer,           SET_RMW     )\
\
/************************************************* I2C OAR1 REGISTER **************************************************/\
X(address_bit_0,                                   OAR1,         ADD0,          AddressBit0,               SET_RMW     )\
X(address_7_bit,                                   OAR1,         ADD7_1,        Address7Bit,               SET_RMW     )\
X(address_bits_9_to_8,                             OAR1,         ADD9_8,        AddressBits9To8,           SET_RMW     )\
X(address_mode,                                    OAR1,         ADDMODE,       AddressMode,               SET_RMW     )\
\
/************************************************* I2C OAR2 REGISTER **************************************************/\
X(dual_address_enable,                             OAR2,         ENDUAL,        DualAddressEnable,         SET_RMW     )\
X(address_2,                                       OAR2,         ADD2,          Address2,                  SET_RMW     )\
\
/************************************************* I2C DR REGISTER ****************************************************/\
X(data,                                            DR,           DR,            Data,                      SET_DIRECT  )\
/************************************************* I2C SR1 REGISTER ***************************************************/\
X(start_bit,                                       SR1,          SB,            StartBit,                          RO          )\
X(address_sent_matched,                            SR1,          ADDR,          AddressSentMatched,                RO          )\
X(byte_transfer_finished,                          SR1,          BTF,           ByteTransferFinished,              RO          )\
X(address_10_bit_header_sent,                      SR1,          ADD10,         Address10BitHeaderSent,            RO          )\
X(stop_detection,                                  SR1,          STOPF,         StopDetection,                     RO          )\
X(rx_not_empty,                                    SR1,          RXNE,          RxNotEmpty,                        RO          )\
X(tx_empty,                                        SR1,          TXE,           TxEmpty,                           RO          )\
X(bus_error,                                       SR1,          BERR,          BusError,                          CLEAR_RC_W0 )\
X(arbitration_lost,                                SR1,          ARLO,          ArbitrationLost,                   CLEAR_RC_W0 )\
X(acknowledge_failure,                             SR1,          AF,            AcknowledgeFailure,                CLEAR_RC_W0 )\
X(overrun_underrun,                                SR1,          OVR,           OverrunUnderrun,                   CLEAR_RC_W0 )\
X(pec_error,                                       SR1,          PECERR,        PecError,                          CLEAR_RC_W0 )\
X(timeout_error,                                   SR1,          TIMEOUT,       TimeoutError,                      CLEAR_RC_W0 )\
X(smbus_alert_status,                              SR1,          SMBALERT,      SmbusAlertStatus,                  CLEAR_RC_W0 )\
\
/************************************************* I2C SR2 REGISTER ***************************************************/\
X(master_slave,                                    SR2,          MSL,           MasterSlave,                       RO          )\
X(busy,                                            SR2,          BUSY,          Busy,                              RO          )\
X(transmitter_receiver,                            SR2,          TRA,           TransmitterReceiver,               RO          )\
X(general_call,                                    SR2,          GENCALL,       GeneralCall,                       RO          )\
X(smbus_default,                                   SR2,          SMBDEFAULT,    SmbusDefault,                      RO          )\
X(smbus_host,                                      SR2,          SMBHOST,       SmbusHost,                         RO          )\
X(dual_flag,                                       SR2,          DUALF,         DualFlag,                          RO          )\
X(pec_value,                                       SR2,          PEC,           PecValue,                          RO          )\
\
/************************************************* I2C CCR REGISTER ***************************************************/\
X(clock_control,                                   CCR,          CCR,           ClockControl,                      SET_RMW     )\
X(fast_mode_duty,                                  CCR,          DUTY,          FastModeDuty,                      SET_RMW     )\
X(speed_mode,                                      CCR,          FS,            SpeedMode,                         SET_RMW     )\
\
/************************************************* I2C TRISE REGISTER *************************************************/\
X(rise_time,                                       TRISE,        TRISE,         RiseTime,                          SET_RMW     )\
\
/************************************************* I2C FLTR REGISTER **************************************************/\
X(digital_noise_filter,                            FLTR,         DNF,           DigitalNoiseFilter,                SET_RMW     )\
X(analog_filter_off,                               FLTR,         ANOFF,         AnalogFilterOff,                   SET_RMW     )

/*----------------------------------------------------------------------------
 * Writer & Flag-Clearer Generators (Dispatched by 5th column)
 *----------------------------------------------------------------------------*/

#define GEN_SET_RMW(short_name, _reg, _sub_reg, _type)                                          \
    /**                                                                                         \
     * @brief  Sets the @c _sub_reg field (@c short_name) in @c I2C_##_reg.                     \
     * @param[in,out] i2c    Pointer to I2C instance (@see PLAY32_I2C1..PLAY32_I2C3).           \
     * @param[in]     value  Typed value to write (@see PLAY32_I2C_##_reg##_##_type).           \
     */                                                                                         \
    static inline void play32_i2c_set_##short_name(                                             \
        PLAY32_I2C_TypeDef * const i2c,                                                         \
        const PLAY32_I2C_##_reg##_##_type value                                                 \
    ) {                                                                                         \
        i2c->_reg = (i2c->_reg & ~(PLAY32_I2C_##_reg##_##_sub_reg##_MSK))                       \
            | (((uint32_t)value << (PLAY32_I2C_##_reg##_##_sub_reg##_POS))                      \
            & (PLAY32_I2C_##_reg##_##_sub_reg##_MSK));                                          \
    }

#define GEN_SET_DIRECT(short_name, _reg, _sub_reg, _type)                                       \
    /**                                                                                         \
     * @brief  Directly writes @c _sub_reg (@c short_name) into @c I2C_##_reg (single `STR`).   \
     * @param[in,out] i2c    Pointer to I2C instance (@see PLAY32_I2C1..PLAY32_I2C3).           \
     * @param[in]     value  Typed 8-bit value to write (@see PLAY32_I2C_##_reg##_##_type).     \
     */                                                                                         \
    static inline void play32_i2c_set_##short_name(                                             \
        PLAY32_I2C_TypeDef * const i2c,                                                         \
        const PLAY32_I2C_##_reg##_##_type value                                                 \
    ) {                                                                                         \
        i2c->_reg = ((uint32_t)value << (PLAY32_I2C_##_reg##_##_sub_reg##_POS))                 \
            & (PLAY32_I2C_##_reg##_##_sub_reg##_MSK);                                           \
    }

#define GEN_CLEAR_RC_W0(short_name, _reg, _sub_reg, _type)                                      \
    /**                                                                                         \
     * @brief  Atomically clears the @c _sub_reg (`rc_w0`) flag (@c short_name) in @c I2C_##_reg.\
     * @param[in,out] i2c  Pointer to I2C instance (@see PLAY32_I2C1..PLAY32_I2C3).             \
     */                                                                                         \
    static inline void play32_i2c_clear_##short_name(                                           \
        PLAY32_I2C_TypeDef * const i2c                                                          \
    ) {                                                                                         \
        i2c->_reg = ~(PLAY32_I2C_##_reg##_##_sub_reg##_MSK);                                    \
    }

#define GEN_RO(short_name, _reg, _sub_reg, _type) /* Read-only: no setter emitted */

#define DISPATCH_WRITER_IMPL(short_name, _reg, _sub_reg, _type, mode)                           \
    GEN_##mode(short_name, _reg, _sub_reg, _type)

#define DISPATCH_WRITER(short_name, _reg, _sub_reg, _type, mode)                                \
    DISPATCH_WRITER_IMPL(short_name, _reg, _sub_reg, _type, mode)

/*----------------------------------------------------------------------------
 * Reader Generator
 *----------------------------------------------------------------------------*/

#define GEN_GET(short_name, _reg, _sub_reg, _type, mode)                                        \
    /**                                                                                         \
     * @brief  Gets the current @c _sub_reg field (@c short_name) from @c I2C_##_reg.           \
     * @param[in] i2c  Pointer to I2C instance (@see PLAY32_I2C1..PLAY32_I2C3).                 \
     * @return Current field value cast to @ref PLAY32_I2C_##_reg##_##_type.                    \
     */                                                                                         \
    static inline PLAY32_I2C_##_reg##_##_type play32_i2c_get_##short_name(                      \
        const PLAY32_I2C_TypeDef * const i2c                                                    \
    ) {                                                                                         \
        return (PLAY32_I2C_##_reg##_##_type)                                                    \
            ((i2c->_reg & (PLAY32_I2C_##_reg##_##_sub_reg##_MSK))                               \
            >> (PLAY32_I2C_##_reg##_##_sub_reg##_POS));                                         \
    }

/* Instantiate all I2C setter, clearer, and getter inline functions */
I2C_REGISTERS_TABLE(DISPATCH_WRITER)
I2C_REGISTERS_TABLE(GEN_GET)

#undef GEN_SET_RMW
#undef GEN_SET_DIRECT
#undef GEN_CLEAR_RC_W0
#undef GEN_RO
#undef DISPATCH_WRITER_IMPL
#undef DISPATCH_WRITER
#undef GEN_GET

/** @} */ /* End of PLAY32_I2C_Driver */
/** @} */ /* End of PLAY32_I2C */

#endif /* PLAY32_I2C_H */
