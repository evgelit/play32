/**
 * @file    spi.h
 * @author  Eugene Litvin
 * @brief   Hardware register mapping and X-Macro code generator API
 *          for Serial Peripheral Interface / I2S (SPI/I2S) of STM32F401 CCU.
 * @version 1.0.0
 * @date    2026-12-10
 *
 * @note    Uses advanced Computed Macro Calls for linear register dispatching,
 *          providing zero-cost abstractions and eliminating code duplication.
 *
 * @license This project is open-source, free, and community-driven.
 *          Distributed under the MIT License. See LICENSE for details.
 *          Feel free to use, modify, and distribute for any purpose.
 */

#ifndef PLAY32_SPI_H
#define PLAY32_SPI_H

#include "spi_types.h"

/**
 * @addtogroup PLAY32_SPI
 * @{
 */

/**
 * @defgroup PLAY32_SPI_Driver SPI/I2S Register Accessor Generator API
 * @brief X-Macro descriptor table and compile-time inline register accessor functions.
 * @{
 */

/**
 * @brief  Master X-Macro descriptor table for SPI/I2S peripherals (`PLAY32_SPI1`..`PLAY32_SPI4`, `PLAY32_I2S2`..`PLAY32_I2S3`).
 * @details Maps each configuration, interrupt, DMA, status flag, data, or I2S audio field
 *          to its hardware register, bitfield mnemonic, strict typedef from @ref spi_types.h,
 *          and hardware access mode using the signature:
 *          `X(func_suffix, reg_name, bit_name, type_suffix, access_mode)`.
 *
 * @param  X  Generator macro invoked once per register field entry.
 *
 * @warning Ensure Doxygen is configured with `MACRO_EXPANSION = YES` if you want
 *          expanded inline functions to appear in the generated API documentation.
 * @see    PLAY32_SPI_TypeDef
 * @see    PLAY32_SPI1
 * @see    PLAY32_SPI2
 * @see    PLAY32_SPI3
 * @see    PLAY32_SPI4
 */
#define SPI_REGISTERS_TABLE(X) \
/************************************************* SPI CR1 REGISTER ***************************************************/\
X(clock_phase,                                     CR1,          CPHA,          ClockPhase,                        SET_RMW     )\
X(clock_polarity,                                  CR1,          CPOL,          ClockPolarity,                     SET_RMW     )\
X(master_selection,                                CR1,          MSTR,          MasterSelection,                   SET_RMW     )\
X(baud_rate,                                       CR1,          BR,            BaudRate,                          SET_RMW     )\
X(spi_enable,                                      CR1,          SPE,           SpiEnable,                         SET_RMW     )\
X(frame_format,                                    CR1,          LSBFIRST,      FrameFormat,                       SET_RMW     )\
X(internal_slave_select,                           CR1,          SSI,           InternalSlaveSelect,               SET_RMW     )\
X(software_slave_management,                       CR1,          SSM,           SoftwareSlaveManagement,           SET_RMW     )\
X(receive_only,                                    CR1,          RXONLY,        ReceiveOnly,                       SET_RMW     )\
X(data_frame_format,                               CR1,          DFF,           DataFrameFormat,                   SET_RMW     )\
X(crc_next,                                        CR1,          CRCNEXT,       CrcNext,                           SET_RMW     )\
X(crc_enable,                                      CR1,          CRCEN,         CrcEnable,                         SET_RMW     )\
X(bidirectional_output_enable,                     CR1,          BIDIOE,        BidirectionalOutputEnable,         SET_RMW     )\
X(bidirectional_mode,                              CR1,          BIDIMODE,      BidirectionalMode,                 SET_RMW     )\
\
/************************************************* SPI CR2 REGISTER ***************************************************/\
X(rx_dma_enable,                                   CR2,          RXDMAEN,       RxDmaEnable,                       SET_RMW     )\
X(tx_dma_enable,                                   CR2,          TXDMAEN,       TxDmaEnable,                       SET_RMW     )\
X(ss_output_enable,                                CR2,          SSOE,          SsOutputEnable,                    SET_RMW     )\
X(protocol_frame_format,                           CR2,          FRF,           FrameFormat,                       SET_RMW     )\
X(error_interrupt_enable,                          CR2,          ERRIE,         ErrorInterruptEnable,              SET_RMW     )\
X(rx_not_empty_interrupt_enable,                   CR2,          RXNEIE,        RxNotEmptyInterruptEnable,         SET_RMW     )\
X(tx_empty_interrupt_enable,                       CR2,          TXEIE,         TxEmptyInterruptEnable,            SET_RMW     )\
\
/************************************************* SPI SR REGISTER ****************************************************/\
X(rx_not_empty,                                    SR,           RXNE,          RxNotEmpty,                        RO          )\
X(tx_empty,                                        SR,           TXE,           TxEmpty,                           RO          )\
X(channel_side,                                    SR,           CHSIDE,        ChannelSide,                       RO          )\
X(underrun,                                        SR,           UDR,           Underrun,                          RO          )\
X(crc_error,                                       SR,           CRCERR,        CrcError,                          CLEAR_RC_W0 )\
X(mode_fault,                                      SR,           MODF,          ModeFault,                         RO          )\
X(overrun,                                         SR,           OVR,           Overrun,                           RO          )\
X(busy,                                            SR,           BSY,           Busy,                              RO          )\
X(frame_format_error,                              SR,           FRE,           FrameFormatError,                  RO          )\
\
/************************************************* SPI DR REGISTER ****************************************************/\
X(data,                                            DR,           DR,            Data,                              SET_DIRECT  )\
\
/************************************************* SPI CRC REGISTERS **************************************************/\
X(crc_polynomial,                                  CRCPR,        CRCPOLY,       CrcPolynomial,                     SET_DIRECT  )\
X(rx_crc,                                          RXCRCR,       RXCRC,         RxCrc,                             RO          )\
X(tx_crc,                                          TXCRCR,       TXCRC,         TxCrc,                             RO          )\
\
/************************************************* SPI I2SCFGR REGISTER ***********************************************/\
X(channel_length,                                  I2SCFGR,      CHLEN,         ChannelLength,                     SET_RMW     )\
X(data_length,                                     I2SCFGR,      DATLEN,        DataLength,                        SET_RMW     )\
X(i2s_clock_polarity,                              I2SCFGR,      CKPOL,         ClockPolarity,                     SET_RMW     )\
X(i2s_standard,                                    I2SCFGR,      I2SSTD,        I2SStandard,                       SET_RMW     )\
X(pcm_sync,                                        I2SCFGR,      PCMSYNC,       PcmSync,                           SET_RMW     )\
X(i2s_config,                                      I2SCFGR,      I2SCFG,        I2SConfig,                         SET_RMW     )\
X(i2s_enable,                                      I2SCFGR,      I2SE,          I2SEnable,                         SET_RMW     )\
X(i2s_mode,                                        I2SCFGR,      I2SMOD,        I2SMode,                           SET_RMW     )\
\
/************************************************* SPI I2SPR REGISTER *************************************************/\
X(i2s_divider,                                     I2SPR,        I2SDIV,        I2SDivider,                        SET_RMW     )\
X(odd_factor,                                      I2SPR,        ODD,           OddFactor,                         SET_RMW     )\
X(master_clock_output_enable,                      I2SPR,        MCKOE,         MasterClockOutputEnable,           SET_RMW     )

/*----------------------------------------------------------------------------
 * Writer & Flag-Clearer Generators (Dispatched by 5th column)
 *----------------------------------------------------------------------------*/

#define GEN_SET_RMW(short_name, _reg, _sub_reg, _type)                                          \
    /**                                                                                         \
     * @brief  Sets the @c _sub_reg field (@c short_name) in @c SPI_##_reg.                     \
     * @param[in,out] spi    Pointer to SPI/I2S instance (@see PLAY32_SPI1..PLAY32_SPI4).       \
     * @param[in]     value  Typed value to write (@see PLAY32_SPI_##_reg##_##_type).           \
     */                                                                                         \
    static inline void play32_spi_set_##short_name(                                             \
        PLAY32_SPI_TypeDef * const spi,                                                         \
        const PLAY32_SPI_##_reg##_##_type value                                                 \
    ) {                                                                                         \
        spi->_reg = (spi->_reg & ~(PLAY32_SPI_##_reg##_##_sub_reg##_MSK))                       \
            | (((uint32_t)value << (PLAY32_SPI_##_reg##_##_sub_reg##_POS))                      \
            & (PLAY32_SPI_##_reg##_##_sub_reg##_MSK));                                          \
    }

#define GEN_SET_DIRECT(short_name, _reg, _sub_reg, _type)                                       \
    /**                                                                                         \
     * @brief  Directly writes @c _sub_reg (@c short_name) into @c SPI_##_reg (single `STR`).   \
     * @param[in,out] spi    Pointer to SPI/I2S instance (@see PLAY32_SPI1..PLAY32_SPI4).       \
     * @param[in]     value  Typed 16-bit value to write (@see PLAY32_SPI_##_reg##_##_type).    \
     */                                                                                         \
    static inline void play32_spi_set_##short_name(                                             \
        PLAY32_SPI_TypeDef * const spi,                                                         \
        const PLAY32_SPI_##_reg##_##_type value                                                 \
    ) {                                                                                         \
        spi->_reg = ((uint32_t)value << (PLAY32_SPI_##_reg##_##_sub_reg##_POS))                 \
            & (PLAY32_SPI_##_reg##_##_sub_reg##_MSK);                                           \
    }

#define GEN_CLEAR_RC_W0(short_name, _reg, _sub_reg, _type)                                      \
    /**                                                                                         \
     * @brief  Atomically clears the @c _sub_reg (`rc_w0`) flag (@c short_name) in @c SPI_##_reg.\
     * @param[in,out] spi  Pointer to SPI/I2S instance (@see PLAY32_SPI1..PLAY32_SPI4).         \
     */                                                                                         \
    static inline void play32_spi_clear_##short_name(                                           \
        PLAY32_SPI_TypeDef * const spi                                                          \
    ) {                                                                                         \
        spi->_reg = ~(PLAY32_SPI_##_reg##_##_sub_reg##_MSK);                                    \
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
     * @brief  Gets the current @c _sub_reg field (@c short_name) from @c SPI_##_reg.           \
     * @param[in] spi  Pointer to SPI/I2S instance (@see PLAY32_SPI1..PLAY32_SPI4).             \
     * @return Current field value cast to @ref PLAY32_SPI_##_reg##_##_type.                    \
     */                                                                                         \
    static inline PLAY32_SPI_##_reg##_##_type play32_spi_get_##short_name(                      \
        const PLAY32_SPI_TypeDef * const spi                                                    \
    ) {                                                                                         \
        return (PLAY32_SPI_##_reg##_##_type)                                                    \
            ((spi->_reg & (PLAY32_SPI_##_reg##_##_sub_reg##_MSK))                               \
            >> (PLAY32_SPI_##_reg##_##_sub_reg##_POS));                                         \
    }

/* Instantiate all SPI/I2S setter, clearer, and getter inline functions */
SPI_REGISTERS_TABLE(DISPATCH_WRITER)
SPI_REGISTERS_TABLE(GEN_GET)

#undef GEN_SET_RMW
#undef GEN_SET_DIRECT
#undef GEN_CLEAR_RC_W0
#undef GEN_RO
#undef DISPATCH_WRITER_IMPL
#undef DISPATCH_WRITER
#undef GEN_GET

/** @} */ /* End of PLAY32_SPI_Driver */
/** @} */ /* End of PLAY32_SPI */

#endif /* PLAY32_SPI_H */
