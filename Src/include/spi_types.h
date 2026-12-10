/**
 * @file    spi_types.h
 * @author  Eugene Litvin
 * @brief   Universal type definitions, bit positions, masks, and enums
 *          for Serial Peripheral Interface / Inter-IC Sound (SPI/I2S) of STM32F401 CCU.
 * @version 1.0.0
 * @date    2026-12-10
 *
 * @note    This file provides a strict compile-time type-safe interface
 *          for hardware registers manipulation without runtime overhead.
 *
 * @license This project is open-source, free, and community-driven.
 *          Distributed under the MIT License. See LICENSE for details.
 *          Feel free to use, modify, and distribute for any purpose.
 */

#ifndef PLAY32_SPI_TYPES_H
#define PLAY32_SPI_TYPES_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @defgroup PLAY32_SPI Serial Peripheral Interface / I2S (SPI)
 * @brief Hardware register map, base addresses, bit masks, and type-safe enumerations for SPI1-SPI4 / I2S2-I2S3.
 * @{
 */

/**
 * @defgroup PLAY32_SPI_Memory_Map Peripheral Base Addresses and Register Map
 * @brief APB1/APB2 base address calculations and memory-mapped register structure for SPI/I2S.
 * @{
 */

/** @brief Base address of the APB1 peripheral bus (0x40000000). */
#define PLAY32_APB1_PERIPHERAL       (1UL << 30)

/** @brief Base address of the APB2 peripheral bus (0x40010000). */
#define PLAY32_APB2_PERIPHERAL       ((1UL << 30) | (1UL << 16))

/** @brief Standard peripheral memory block stride (0x0400 bytes / 1 KB). */
#define PLAY32_BLOCK_SIZE            (1UL << 10)

/** @brief APB1 memory slot indices for SPI2/I2S2, SPI3/I2S3, and full-duplex I2S extensions. */
#define PLAY32_I2S2EXT_BASE_POS      (13U) /**< 0x40003400 (13 * 0x0400). */
#define PLAY32_SPI2_I2S2_BASE_POS    (14U) /**< 0x40003800 (14 * 0x0400). */
#define PLAY32_SPI3_I2S3_BASE_POS    (15U) /**< 0x40003C00 (15 * 0x0400). */
#define PLAY32_I2S3EXT_BASE_POS      (16U) /**< 0x40004000 (16 * 0x0400). */

/** @brief APB2 memory slot indices for SPI1 and SPI4. */
#define PLAY32_SPI1_BASE_POS         (12U) /**< 0x40013000 (12 * 0x0400). */
#define PLAY32_SPI4_BASE_POS         (13U) /**< 0x40013400 (13 * 0x0400). */

/** @brief Computed peripheral base addresses for all SPI and I2S instances. */
#define PLAY32_I2S2EXT_BASE          (PLAY32_APB1_PERIPHERAL + (PLAY32_I2S2EXT_BASE_POS * PLAY32_BLOCK_SIZE))
#define PLAY32_SPI2_I2S2_BASE        (PLAY32_APB1_PERIPHERAL + (PLAY32_SPI2_I2S2_BASE_POS * PLAY32_BLOCK_SIZE))
#define PLAY32_SPI3_I2S3_BASE        (PLAY32_APB1_PERIPHERAL + (PLAY32_SPI3_I2S3_BASE_POS * PLAY32_BLOCK_SIZE))
#define PLAY32_I2S3EXT_BASE          (PLAY32_APB1_PERIPHERAL + (PLAY32_I2S3EXT_BASE_POS * PLAY32_BLOCK_SIZE))
#define PLAY32_SPI1_BASE             (PLAY32_APB2_PERIPHERAL + (PLAY32_SPI1_BASE_POS * PLAY32_BLOCK_SIZE))
#define PLAY32_SPI4_BASE             (PLAY32_APB2_PERIPHERAL + (PLAY32_SPI4_BASE_POS * PLAY32_BLOCK_SIZE))

/**
 * @brief  Serial Peripheral Interface / I2S (SPI/I2S) hardware register map structure.
 * @note   Matches the memory-mapped register layout in STM32F401 RM0368 (Section 20.7.9, offsets 0x00-0x20).
 */
typedef struct {
    volatile uint32_t CR1;     /**< Offset: 0x00 - SPI control register 1 (not used in I2S mode). */
    volatile uint32_t CR2;     /**< Offset: 0x04 - SPI control register 2. */
    volatile uint32_t SR;      /**< Offset: 0x08 - SPI status register. */
    volatile uint32_t DR;      /**< Offset: 0x0C - SPI data register. */
    volatile uint32_t CRCPR;   /**< Offset: 0x10 - SPI CRC polynomial register (not used in I2S mode). */
    volatile uint32_t RXCRCR;  /**< Offset: 0x14 - SPI RX CRC register (not used in I2S mode). */
    volatile uint32_t TXCRCR;  /**< Offset: 0x18 - SPI TX CRC register (not used in I2S mode). */
    volatile uint32_t I2SCFGR; /**< Offset: 0x1C - SPI_I2S configuration register. */
    volatile uint32_t I2SPR;   /**< Offset: 0x20 - SPI_I2S prescaler register. */
} PLAY32_SPI_TypeDef;

/** @brief Peripheral register map pointers for SPI1-SPI4 and I2S2-I2S3. */
#define PLAY32_SPI1                  ((PLAY32_SPI_TypeDef *)PLAY32_SPI1_BASE)
#define PLAY32_SPI2                  ((PLAY32_SPI_TypeDef *)PLAY32_SPI2_I2S2_BASE)
#define PLAY32_SPI3                  ((PLAY32_SPI_TypeDef *)PLAY32_SPI3_I2S3_BASE)
#define PLAY32_SPI4                  ((PLAY32_SPI_TypeDef *)PLAY32_SPI4_BASE)
#define PLAY32_I2S2                  ((PLAY32_SPI_TypeDef *)PLAY32_SPI2_I2S2_BASE)
#define PLAY32_I2S3                  ((PLAY32_SPI_TypeDef *)PLAY32_SPI3_I2S3_BASE)
#define PLAY32_I2S2EXT               ((PLAY32_SPI_TypeDef *)PLAY32_I2S2EXT_BASE)
#define PLAY32_I2S3EXT               ((PLAY32_SPI_TypeDef *)PLAY32_I2S3EXT_BASE)

/** @} */ /* End of PLAY32_SPI_Memory_Map */

/**
 * @defgroup PLAY32_SPI_Common_Types Common SPI/I2S Enumerations
 * @brief Reusable control switch and status flag enumerations across SPI/I2S registers.
 * @{
 */
#pragma region SPI_COMMON_ENUM

/**
 * @brief  Standard active-high control switch states for SPI/I2S feature and interrupt enable bits.
 */
typedef enum {
    PLAY32_SPI_SWITCH_DISABLED = 0U, /**< Feature or interrupt disabled (0). */
    PLAY32_SPI_SWITCH_ENABLED  = 1U  /**< Feature or interrupt enabled (1). */
} PLAY32_SPI_Switch;

/**
 * @brief  SPI/I2S hardware status flag state enumeration.
 */
typedef enum {
    PLAY32_SPI_FLAG_NOT_SET = 0U, /**< Status flag is cleared (0). */
    PLAY32_SPI_FLAG_SET     = 1U  /**< Status flag is set (1). */
} PLAY32_SPI_Flag;

#pragma endregion
/** @} */ /* End of PLAY32_SPI_Common_Types */

/**
 * @defgroup PLAY32_SPI_CR1_Types SPI Control Register 1 (SPI_CR1)
 * @brief Bit positions, masks, and configuration enumerations for SPI_CR1 (offset 0x00).
 * @{
 */
#pragma region SPI_CR1_REGISTER

#pragma region SPI_CR1_REGISTER_POSITION
#define PLAY32_SPI_CR1_CPHA_POS          (0U)  /**< Bit 0: Clock phase position. */
#define PLAY32_SPI_CR1_CPOL_POS          (1U)  /**< Bit 1: Clock polarity position. */
#define PLAY32_SPI_CR1_MSTR_POS          (2U)  /**< Bit 2: Master selection position. */
#define PLAY32_SPI_CR1_BR_POS            (3U)  /**< Bits [5:3]: Baud rate control position. */
#define PLAY32_SPI_CR1_SPE_POS           (6U)  /**< Bit 6: SPI enable position. */
#define PLAY32_SPI_CR1_LSBFIRST_POS      (7U)  /**< Bit 7: Frame format (MSB/LSB first) position. */
#define PLAY32_SPI_CR1_SSI_POS           (8U)  /**< Bit 8: Internal slave select position. */
#define PLAY32_SPI_CR1_SSM_POS           (9U)  /**< Bit 9: Software slave management position. */
#define PLAY32_SPI_CR1_RXONLY_POS        (10U) /**< Bit 10: Receive only mode position. */
#define PLAY32_SPI_CR1_DFF_POS           (11U) /**< Bit 11: Data frame format (8/16-bit) position. */
#define PLAY32_SPI_CR1_CRCNEXT_POS       (12U) /**< Bit 12: CRC transfer next position. */
#define PLAY32_SPI_CR1_CRCEN_POS         (13U) /**< Bit 13: Hardware CRC calculation enable position. */
#define PLAY32_SPI_CR1_BIDIOE_POS        (14U) /**< Bit 14: Output enable in bidirectional mode position. */
#define PLAY32_SPI_CR1_BIDIMODE_POS      (15U) /**< Bit 15: Bidirectional data mode enable position. */
#pragma endregion

#pragma region SPI_CR1_REGISTER_MASK
#define PLAY32_SPI_CR1_CPHA_MSK          (1UL << PLAY32_SPI_CR1_CPHA_POS)     /**< Bit 0 mask (0x00000001). */
#define PLAY32_SPI_CR1_CPOL_MSK          (1UL << PLAY32_SPI_CR1_CPOL_POS)     /**< Bit 1 mask (0x00000002). */
#define PLAY32_SPI_CR1_MSTR_MSK          (1UL << PLAY32_SPI_CR1_MSTR_POS)     /**< Bit 2 mask (0x00000004). */
#define PLAY32_SPI_CR1_BR_MSK            (7UL << PLAY32_SPI_CR1_BR_POS)       /**< Bits [5:3] mask (0x00000038). */
#define PLAY32_SPI_CR1_SPE_MSK           (1UL << PLAY32_SPI_CR1_SPE_POS)      /**< Bit 6 mask (0x00000040). */
#define PLAY32_SPI_CR1_LSBFIRST_MSK      (1UL << PLAY32_SPI_CR1_LSBFIRST_POS) /**< Bit 7 mask (0x00000080). */
#define PLAY32_SPI_CR1_SSI_MSK           (1UL << PLAY32_SPI_CR1_SSI_POS)      /**< Bit 8 mask (0x00000100). */
#define PLAY32_SPI_CR1_SSM_MSK           (1UL << PLAY32_SPI_CR1_SSM_POS)      /**< Bit 9 mask (0x00000200). */
#define PLAY32_SPI_CR1_RXONLY_MSK        (1UL << PLAY32_SPI_CR1_RXONLY_POS)   /**< Bit 10 mask (0x00000400). */
#define PLAY32_SPI_CR1_DFF_MSK           (1UL << PLAY32_SPI_CR1_DFF_POS)      /**< Bit 11 mask (0x00000800). */
#define PLAY32_SPI_CR1_CRCNEXT_MSK       (1UL << PLAY32_SPI_CR1_CRCNEXT_POS)  /**< Bit 12 mask (0x00001000). */
#define PLAY32_SPI_CR1_CRCEN_MSK         (1UL << PLAY32_SPI_CR1_CRCEN_POS)    /**< Bit 13 mask (0x00002000). */
#define PLAY32_SPI_CR1_BIDIOE_MSK        (1UL << PLAY32_SPI_CR1_BIDIOE_POS)   /**< Bit 14 mask (0x00004000). */
#define PLAY32_SPI_CR1_BIDIMODE_MSK      (1UL << PLAY32_SPI_CR1_BIDIMODE_POS) /**< Bit 15 mask (0x00008000). */
#pragma endregion

#pragma region SPI_CR1_REGISTER_ENUM

/**
 * @brief  Clock phase (`CPHA`) selection enumeration.
 */
typedef enum {
    PLAY32_SPI_CR1_CLOCK_PHASE_FIRST_EDGE  = 0U, /**< The first clock transition is the first data capture edge (0). */
    PLAY32_SPI_CR1_CLOCK_PHASE_SECOND_EDGE = 1U  /**< The second clock transition is the first data capture edge (1). */
} PLAY32_SPI_CR1_ClockPhase;

/**
 * @brief  Clock polarity (`CPOL`) selection enumeration.
 */
typedef enum {
    PLAY32_SPI_CR1_CLOCK_POLARITY_LOW  = 0U, /**< CK to 0 when idle (0). */
    PLAY32_SPI_CR1_CLOCK_POLARITY_HIGH = 1U  /**< CK to 1 when idle (1). */
} PLAY32_SPI_CR1_ClockPolarity;

/**
 * @brief  Master/Slave mode (`MSTR`) selection enumeration.
 */
typedef enum {
    PLAY32_SPI_CR1_MASTER_SELECTION_SLAVE  = 0U, /**< Slave configuration (0). */
    PLAY32_SPI_CR1_MASTER_SELECTION_MASTER = 1U  /**< Master configuration (1). */
} PLAY32_SPI_CR1_MasterSelection;

/**
 * @brief  Baud rate control (`BR[2:0]`) prescaler enumeration (`f_PCLK / div`).
 */
typedef enum {
    PLAY32_SPI_CR1_BAUD_RATE_DIV_2   = 0U, /**< f_PCLK / 2 (000). */
    PLAY32_SPI_CR1_BAUD_RATE_DIV_4   = 1U, /**< f_PCLK / 4 (001). */
    PLAY32_SPI_CR1_BAUD_RATE_DIV_8   = 2U, /**< f_PCLK / 8 (010). */
    PLAY32_SPI_CR1_BAUD_RATE_DIV_16  = 3U, /**< f_PCLK / 16 (011). */
    PLAY32_SPI_CR1_BAUD_RATE_DIV_32  = 4U, /**< f_PCLK / 32 (100). */
    PLAY32_SPI_CR1_BAUD_RATE_DIV_64  = 5U, /**< f_PCLK / 64 (101). */
    PLAY32_SPI_CR1_BAUD_RATE_DIV_128 = 6U, /**< f_PCLK / 128 (110). */
    PLAY32_SPI_CR1_BAUD_RATE_DIV_256 = 7U  /**< f_PCLK / 256 (111). */
} PLAY32_SPI_CR1_BaudRate;

/** @brief SPI peripheral enable (`SPE`) control state type. */
typedef PLAY32_SPI_Switch PLAY32_SPI_CR1_SpiEnable;

/**
 * @brief  Frame bit order (`LSBFIRST`) enumeration.
 */
typedef enum {
    PLAY32_SPI_CR1_FRAME_FORMAT_MSB_FIRST = 0U, /**< MSB transmitted first (0). */
    PLAY32_SPI_CR1_FRAME_FORMAT_LSB_FIRST = 1U  /**< LSB transmitted first (1). */
} PLAY32_SPI_CR1_FrameFormat;

/**
 * @brief  Internal slave select (`SSI`) level enumeration (effective when `SSM = 1`).
 */
typedef enum {
    PLAY32_SPI_CR1_INTERNAL_SLAVE_SELECT_LOW  = 0U, /**< Internal NSS forced low (0). */
    PLAY32_SPI_CR1_INTERNAL_SLAVE_SELECT_HIGH = 1U  /**< Internal NSS forced high (1). */
} PLAY32_SPI_CR1_InternalSlaveSelect;

/** @brief Software slave management (`SSM`) control state type. */
typedef PLAY32_SPI_Switch PLAY32_SPI_CR1_SoftwareSlaveManagement;

/**
 * @brief  Receive-only mode (`RXONLY`) enumeration (in 2-line unidirectional mode).
 */
typedef enum {
    PLAY32_SPI_CR1_RECEIVE_ONLY_FULL_DUPLEX = 0U, /**< Full duplex: transmit and receive (0). */
    PLAY32_SPI_CR1_RECEIVE_ONLY_OUTPUT_DIS  = 1U  /**< Output disabled: receive-only mode (1). */
} PLAY32_SPI_CR1_ReceiveOnly;

/**
 * @brief  Data frame format (`DFF`) bit width enumeration.
 */
typedef enum {
    PLAY32_SPI_CR1_DATA_FRAME_FORMAT_8_BIT  = 0U, /**< 8-bit data frame format (0). */
    PLAY32_SPI_CR1_DATA_FRAME_FORMAT_16_BIT = 1U  /**< 16-bit data frame format (1). */
} PLAY32_SPI_CR1_DataFrameFormat;

/**
 * @brief  CRC transfer next (`CRCNEXT`) selection enumeration.
 */
typedef enum {
    PLAY32_SPI_CR1_CRC_NEXT_DATA_PHASE = 0U, /**< Data phase: no CRC phase (0). */
    PLAY32_SPI_CR1_CRC_NEXT_CRC_PHASE  = 1U  /**< Next transfer is CRC (1). */
} PLAY32_SPI_CR1_CrcNext;

/** @brief Hardware CRC calculation enable (`CRCEN`) control state type. */
typedef PLAY32_SPI_Switch PLAY32_SPI_CR1_CrcEnable;

/**
 * @brief  Output enable in bidirectional mode (`BIDIOE`) enumeration.
 */
typedef enum {
    PLAY32_SPI_CR1_BIDIRECTIONAL_OUTPUT_DISABLED = 0U, /**< Output disabled: receive-only mode (0). */
    PLAY32_SPI_CR1_BIDIRECTIONAL_OUTPUT_ENABLED  = 1U  /**< Output enabled: transmit-only mode (1). */
} PLAY32_SPI_CR1_BidirectionalOutputEnable;

/**
 * @brief  Bidirectional data mode (`BIDIMODE`) enumeration.
 */
typedef enum {
    PLAY32_SPI_CR1_BIDIRECTIONAL_MODE_2_LINE = 0U, /**< 2-line unidirectional data mode selected (0). */
    PLAY32_SPI_CR1_BIDIRECTIONAL_MODE_1_LINE = 1U  /**< 1-line bidirectional data mode selected (1). */
} PLAY32_SPI_CR1_BidirectionalMode;

#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_SPI_CR1_Types */

/**
 * @defgroup PLAY32_SPI_CR2_Types SPI Control Register 2 (SPI_CR2)
 * @brief Bit positions, masks, and interrupt/DMA/NSS enumerations for SPI_CR2 (offset 0x04).
 * @{
 */
#pragma region SPI_CR2_REGISTER

#pragma region SPI_CR2_REGISTER_POSITION
#define PLAY32_SPI_CR2_RXDMAEN_POS       (0U) /**< Bit 0: Rx buffer DMA enable position. */
#define PLAY32_SPI_CR2_TXDMAEN_POS       (1U) /**< Bit 1: Tx buffer DMA enable position. */
#define PLAY32_SPI_CR2_SSOE_POS          (2U) /**< Bit 2: SS output enable position. */
#define PLAY32_SPI_CR2_FRF_POS           (4U) /**< Bit 4: Frame format (Motorola/TI) position. */
#define PLAY32_SPI_CR2_ERRIE_POS         (5U) /**< Bit 5: Error interrupt enable position. */
#define PLAY32_SPI_CR2_RXNEIE_POS        (6U) /**< Bit 6: RX buffer not empty interrupt enable position. */
#define PLAY32_SPI_CR2_TXEIE_POS         (7U) /**< Bit 7: Tx buffer empty interrupt enable position. */
#pragma endregion

#pragma region SPI_CR2_REGISTER_MASK
#define PLAY32_SPI_CR2_RXDMAEN_MSK       (1UL << PLAY32_SPI_CR2_RXDMAEN_POS) /**< Bit 0 mask (0x00000001). */
#define PLAY32_SPI_CR2_TXDMAEN_MSK       (1UL << PLAY32_SPI_CR2_TXDMAEN_POS) /**< Bit 1 mask (0x00000002). */
#define PLAY32_SPI_CR2_SSOE_MSK          (1UL << PLAY32_SPI_CR2_SSOE_POS)    /**< Bit 2 mask (0x00000004). */
#define PLAY32_SPI_CR2_FRF_MSK           (1UL << PLAY32_SPI_CR2_FRF_POS)     /**< Bit 4 mask (0x00000010). */
#define PLAY32_SPI_CR2_ERRIE_MSK         (1UL << PLAY32_SPI_CR2_ERRIE_POS)   /**< Bit 5 mask (0x00000020). */
#define PLAY32_SPI_CR2_RXNEIE_MSK        (1UL << PLAY32_SPI_CR2_RXNEIE_POS)  /**< Bit 6 mask (0x00000040). */
#define PLAY32_SPI_CR2_TXEIE_MSK         (1UL << PLAY32_SPI_CR2_TXEIE_POS)   /**< Bit 7 mask (0x00000080). */
#pragma endregion

#pragma region SPI_CR2_REGISTER_ENUM

/** @brief Rx buffer DMA enable (`RXDMAEN`) control state type. */
typedef PLAY32_SPI_Switch PLAY32_SPI_CR2_RxDmaEnable;

/** @brief Tx buffer DMA enable (`TXDMAEN`) control state type. */
typedef PLAY32_SPI_Switch PLAY32_SPI_CR2_TxDmaEnable;

/** @brief Hardware Slave Select output enable (`SSOE`) control state type. */
typedef PLAY32_SPI_Switch PLAY32_SPI_CR2_SsOutputEnable;

/**
 * @brief  Serial protocol frame format (`FRF`) selection enumeration.
 */
typedef enum {
    PLAY32_SPI_CR2_FRAME_FORMAT_MOTOROLA = 0U, /**< SPI Motorola mode (0). */
    PLAY32_SPI_CR2_FRAME_FORMAT_TI       = 1U  /**< SPI TI mode (1). */
} PLAY32_SPI_CR2_FrameFormat;

/** @brief Error interrupt enable (`ERRIE`) control state type. */
typedef PLAY32_SPI_Switch PLAY32_SPI_CR2_ErrorInterruptEnable;

/** @brief RX buffer not empty interrupt enable (`RXNEIE`) control state type. */
typedef PLAY32_SPI_Switch PLAY32_SPI_CR2_RxNotEmptyInterruptEnable;

/** @brief Tx buffer empty interrupt enable (`TXEIE`) control state type. */
typedef PLAY32_SPI_Switch PLAY32_SPI_CR2_TxEmptyInterruptEnable;

#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_SPI_CR2_Types */

/**
 * @defgroup PLAY32_SPI_SR_Types SPI Status Register (SPI_SR)
 * @brief Bit positions, masks, and status/error flag types for SPI_SR (offset 0x08).
 * @{
 */
#pragma region SPI_SR_REGISTER

#pragma region SPI_SR_REGISTER_POSITION
#define PLAY32_SPI_SR_RXNE_POS           (0U) /**< Bit 0: Receive buffer not empty flag position. */
#define PLAY32_SPI_SR_TXE_POS            (1U) /**< Bit 1: Transmit buffer empty flag position. */
#define PLAY32_SPI_SR_CHSIDE_POS         (2U) /**< Bit 2: Channel side flag position (I2S mode). */
#define PLAY32_SPI_SR_UDR_POS            (3U) /**< Bit 3: Underrun flag position (I2S mode). */
#define PLAY32_SPI_SR_CRCERR_POS         (4U) /**< Bit 4: CRC error flag position (`rc_w0`). */
#define PLAY32_SPI_SR_MODF_POS           (5U) /**< Bit 5: Mode fault flag position. */
#define PLAY32_SPI_SR_OVR_POS            (6U) /**< Bit 6: Overrun flag position. */
#define PLAY32_SPI_SR_BSY_POS            (7U) /**< Bit 7: Busy flag position. */
#define PLAY32_SPI_SR_FRE_POS            (8U) /**< Bit 8: Frame format error flag position (TI/I2S slave mode). */
#pragma endregion

#pragma region SPI_SR_REGISTER_MASK
#define PLAY32_SPI_SR_RXNE_MSK           (1UL << PLAY32_SPI_SR_RXNE_POS)   /**< Bit 0 mask (0x00000001). */
#define PLAY32_SPI_SR_TXE_MSK            (1UL << PLAY32_SPI_SR_TXE_POS)    /**< Bit 1 mask (0x00000002). */
#define PLAY32_SPI_SR_CHSIDE_MSK         (1UL << PLAY32_SPI_SR_CHSIDE_POS) /**< Bit 2 mask (0x00000004). */
#define PLAY32_SPI_SR_UDR_MSK            (1UL << PLAY32_SPI_SR_UDR_POS)    /**< Bit 3 mask (0x00000008). */
#define PLAY32_SPI_SR_CRCERR_MSK         (1UL << PLAY32_SPI_SR_CRCERR_POS) /**< Bit 4 mask (0x00000010). */
#define PLAY32_SPI_SR_MODF_MSK           (1UL << PLAY32_SPI_SR_MODF_POS)   /**< Bit 5 mask (0x00000020). */
#define PLAY32_SPI_SR_OVR_MSK            (1UL << PLAY32_SPI_SR_OVR_POS)    /**< Bit 6 mask (0x00000040). */
#define PLAY32_SPI_SR_BSY_MSK            (1UL << PLAY32_SPI_SR_BSY_POS)    /**< Bit 7 mask (0x00000080). */
#define PLAY32_SPI_SR_FRE_MSK            (1UL << PLAY32_SPI_SR_FRE_POS)    /**< Bit 8 mask (0x00000100). */
#pragma endregion

#pragma region SPI_SR_REGISTER_ENUM

/** @brief Receive buffer not empty (`RXNE`) status flag type. */
typedef PLAY32_SPI_Flag PLAY32_SPI_SR_RxNotEmpty;

/** @brief Transmit buffer empty (`TXE`) status flag type. */
typedef PLAY32_SPI_Flag PLAY32_SPI_SR_TxEmpty;

/**
 * @brief  I2S Channel side (`CHSIDE`) indicator enumeration.
 */
typedef enum {
    PLAY32_SPI_SR_CHANNEL_SIDE_LEFT  = 0U, /**< Channel Left has to be transmitted or has been received (0). */
    PLAY32_SPI_SR_CHANNEL_SIDE_RIGHT = 1U  /**< Channel Right has to be transmitted or has been received (1). */
} PLAY32_SPI_SR_ChannelSide;

/** @brief I2S Underrun (`UDR`) status flag type. */
typedef PLAY32_SPI_Flag PLAY32_SPI_SR_Underrun;

/** @brief CRC error (`CRCERR`) status flag type (cleared by writing 0). */
typedef PLAY32_SPI_Flag PLAY32_SPI_SR_CrcError;

/** @brief Mode fault (`MODF`) status flag type. */
typedef PLAY32_SPI_Flag PLAY32_SPI_SR_ModeFault;

/** @brief Overrun (`OVR`) status flag type. */
typedef PLAY32_SPI_Flag PLAY32_SPI_SR_Overrun;

/** @brief Busy (`BSY`) communication status flag type. */
typedef PLAY32_SPI_Flag PLAY32_SPI_SR_Busy;

/** @brief Frame format error (`FRE`) status flag type. */
typedef PLAY32_SPI_Flag PLAY32_SPI_SR_FrameFormatError;

#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_SPI_SR_Types */

/**
 * @defgroup PLAY32_SPI_DR_Types SPI Data Register (SPI_DR)
 * @brief Bit positions, masks, and data frame typedef for SPI_DR (offset 0x0C).
 * @{
 */
#pragma region SPI_DR_REGISTER

#pragma region SPI_DR_REGISTER_POSITION
#define PLAY32_SPI_DR_DR_POS             (0U) /**< Bits [15:0]: Data register value position. */
#pragma endregion

#pragma region SPI_DR_REGISTER_MASK
#define PLAY32_SPI_DR_DR_MSK             (0xFFFFUL << PLAY32_SPI_DR_DR_POS) /**< Bits [15:0] mask (0x0000FFFF). */
#pragma endregion

#pragma region SPI_DR_REGISTER_ENUM

/**
 * @brief  SPI/I2S 8-bit or 16-bit data buffer value type (`DR[15:0]`).
 */
typedef uint16_t PLAY32_SPI_DR_Data;

#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_SPI_DR_Types */

/**
 * @defgroup PLAY32_SPI_CRC_Types SPI CRC Registers (SPI_CRCPR, SPI_RXCRCR, SPI_TXCRCR)
 * @brief Bit positions, masks, and CRC polynomial/checksum typedefs (offsets 0x10-0x18).
 * @{
 */
#pragma region SPI_CRC_REGISTERS

#pragma region SPI_CRC_REGISTER_POSITION
#define PLAY32_SPI_CRCPR_CRCPOLY_POS     (0U) /**< Bits [15:0]: CRC polynomial register value position. */
#define PLAY32_SPI_RXCRCR_RXCRC_POS      (0U) /**< Bits [15:0]: Rx CRC register value position. */
#define PLAY32_SPI_TXCRCR_TXCRC_POS      (0U) /**< Bits [15:0]: Tx CRC register value position. */
#pragma endregion

#pragma region SPI_CRC_REGISTER_MASK
#define PLAY32_SPI_CRCPR_CRCPOLY_MSK     (0xFFFFUL << PLAY32_SPI_CRCPR_CRCPOLY_POS) /**< Bits [15:0] mask (0x0000FFFF). */
#define PLAY32_SPI_RXCRCR_RXCRC_MSK      (0xFFFFUL << PLAY32_SPI_RXCRCR_RXCRC_POS)  /**< Bits [15:0] mask (0x0000FFFF). */
#define PLAY32_SPI_TXCRCR_TXCRC_MSK      (0xFFFFUL << PLAY32_SPI_TXCRCR_TXCRC_POS)  /**< Bits [15:0] mask (0x0000FFFF). */
#pragma endregion

#pragma region SPI_CRC_REGISTER_ENUM
/** @brief 16-bit CRC polynomial value type (`CRCPOLY[15:0]`, reset value `0x0007`). */
typedef uint16_t PLAY32_SPI_CRCPR_CrcPolynomial;

/** @brief 16-bit received hardware CRC value type (`RXCRC[15:0]`). */
typedef uint16_t PLAY32_SPI_RXCRCR_RxCrc;

/** @brief 16-bit transmitted hardware CRC value type (`TXCRC[15:0]`). */
typedef uint16_t PLAY32_SPI_TXCRCR_TxCrc;
#pragma endregion

#pragma endregion
/** @} */ /* End of PLAY32_SPI_CRC_Types */

/**
 * @defgroup PLAY32_SPI_I2SCFGR_Types SPI_I2S Configuration Register (SPI_I2SCFGR)
 * @brief Bit positions, masks, and I2S audio protocol enumerations for SPI_I2SCFGR (offset 0x1C).
 * @{
 */
#pragma region SPI_I2SCFGR_REGISTER

#pragma region SPI_I2SCFGR_REGISTER_POSITION
#define PLAY32_SPI_I2SCFGR_CHLEN_POS     (0U)  /**< Bit 0: Channel length (number of bits per audio channel) position. */
#define PLAY32_SPI_I2SCFGR_DATLEN_POS    (1U)  /**< Bits [2:1]: Data length to be transferred position. */
#define PLAY32_SPI_I2SCFGR_CKPOL_POS     (3U)  /**< Bit 3: Steady state clock polarity position. */
#define PLAY32_SPI_I2SCFGR_I2SSTD_POS    (4U)  /**< Bits [5:4]: I2S standard selection position. */
#define PLAY32_SPI_I2SCFGR_PCMSYNC_POS   (7U)  /**< Bit 7: PCM frame synchronization position. */
#define PLAY32_SPI_I2SCFGR_I2SCFG_POS    (8U)  /**< Bits [9:8]: I2S configuration mode position. */
#define PLAY32_SPI_I2SCFGR_I2SE_POS      (10U) /**< Bit 10: I2S enable position. */
#define PLAY32_SPI_I2SCFGR_I2SMOD_POS    (11U) /**< Bit 11: I2S mode selection position. */
#pragma endregion

#pragma region SPI_I2SCFGR_REGISTER_MASK
#define PLAY32_SPI_I2SCFGR_CHLEN_MSK     (1UL << PLAY32_SPI_I2SCFGR_CHLEN_POS)   /**< Bit 0 mask (0x00000001). */
#define PLAY32_SPI_I2SCFGR_DATLEN_MSK    (3UL << PLAY32_SPI_I2SCFGR_DATLEN_POS)  /**< Bits [2:1] mask (0x00000006). */
#define PLAY32_SPI_I2SCFGR_CKPOL_MSK     (1UL << PLAY32_SPI_I2SCFGR_CKPOL_POS)   /**< Bit 3 mask (0x00000008). */
#define PLAY32_SPI_I2SCFGR_I2SSTD_MSK    (3UL << PLAY32_SPI_I2SCFGR_I2SSTD_POS)  /**< Bits [5:4] mask (0x00000030). */
#define PLAY32_SPI_I2SCFGR_PCMSYNC_MSK   (1UL << PLAY32_SPI_I2SCFGR_PCMSYNC_POS) /**< Bit 7 mask (0x00000080). */
#define PLAY32_SPI_I2SCFGR_I2SCFG_MSK    (3UL << PLAY32_SPI_I2SCFGR_I2SCFG_POS)  /**< Bits [9:8] mask (0x00000300). */
#define PLAY32_SPI_I2SCFGR_I2SE_MSK      (1UL << PLAY32_SPI_I2SCFGR_I2SE_POS)    /**< Bit 10 mask (0x00000400). */
#define PLAY32_SPI_I2SCFGR_I2SMOD_MSK    (1UL << PLAY32_SPI_I2SCFGR_I2SMOD_POS)  /**< Bit 11 mask (0x00000800). */
#pragma endregion

#pragma region SPI_I2SCFGR_REGISTER_ENUM

/**
 * @brief  I2S channel length (`CHLEN`) enumeration.
 */
typedef enum {
    PLAY32_SPI_I2SCFGR_CHANNEL_LENGTH_16_BIT = 0U, /**< 16-bit wide channel (0). */
    PLAY32_SPI_I2SCFGR_CHANNEL_LENGTH_32_BIT = 1U  /**< 32-bit wide channel (1). */
} PLAY32_SPI_I2SCFGR_ChannelLength;

/**
 * @brief  I2S data length (`DATLEN[1:0]`) enumeration.
 */
typedef enum {
    PLAY32_SPI_I2SCFGR_DATA_LENGTH_16_BIT = 0U, /**< 16-bit data length (00). */
    PLAY32_SPI_I2SCFGR_DATA_LENGTH_24_BIT = 1U, /**< 24-bit data length (01). */
    PLAY32_SPI_I2SCFGR_DATA_LENGTH_32_BIT = 2U  /**< 32-bit data length (10). */
} PLAY32_SPI_I2SCFGR_DataLength;

/**
 * @brief  I2S steady-state clock polarity (`CKPOL`) enumeration.
 */
typedef enum {
    PLAY32_SPI_I2SCFGR_CLOCK_POLARITY_LOW  = 0U, /**< I2S clock steady state is low level (0). */
    PLAY32_SPI_I2SCFGR_CLOCK_POLARITY_HIGH = 1U  /**< I2S clock steady state is high level (1). */
} PLAY32_SPI_I2SCFGR_ClockPolarity;

/**
 * @brief  I2S audio standard (`I2SSTD[1:0]`) selection enumeration.
 */
typedef enum {
    PLAY32_SPI_I2SCFGR_STANDARD_PHILIPS       = 0U, /**< I2S Philips standard (00). */
    PLAY32_SPI_I2SCFGR_STANDARD_MSB_JUSTIFIED = 1U, /**< MSB justified standard (left justified) (01). */
    PLAY32_SPI_I2SCFGR_STANDARD_LSB_JUSTIFIED = 2U, /**< LSB justified standard (right justified) (10). */
    PLAY32_SPI_I2SCFGR_STANDARD_PCM           = 3U  /**< PCM standard (11). */
} PLAY32_SPI_I2SCFGR_I2SStandard;

/**
 * @brief  PCM frame synchronization (`PCMSYNC`) enumeration.
 */
typedef enum {
    PLAY32_SPI_I2SCFGR_PCM_SYNC_SHORT = 0U, /**< Short frame synchronization (0). */
    PLAY32_SPI_I2SCFGR_PCM_SYNC_LONG  = 1U  /**< Long frame synchronization (1). */
} PLAY32_SPI_I2SCFGR_PcmSync;

/**
 * @brief  I2S configuration mode (`I2SCFG[1:0]`) enumeration.
 */
typedef enum {
    PLAY32_SPI_I2SCFGR_MODE_SLAVE_TX  = 0U, /**< Slave - transmit (00). */
    PLAY32_SPI_I2SCFGR_MODE_SLAVE_RX  = 1U, /**< Slave - receive (01). */
    PLAY32_SPI_I2SCFGR_MODE_MASTER_TX = 2U, /**< Master - transmit (10). */
    PLAY32_SPI_I2SCFGR_MODE_MASTER_RX = 3U  /**< Master - receive (11). */
} PLAY32_SPI_I2SCFGR_I2SConfig;

/** @brief I2S peripheral enable (`I2SE`) control state type. */
typedef PLAY32_SPI_Switch PLAY32_SPI_I2SCFGR_I2SEnable;

/**
 * @brief  SPI / I2S peripheral mode (`I2SMOD`) selection enumeration.
 */
typedef enum {
    PLAY32_SPI_I2SCFGR_PERIPHERAL_MODE_SPI = 0U, /**< SPI mode is selected (0). */
    PLAY32_SPI_I2SCFGR_PERIPHERAL_MODE_I2S = 1U  /**< I2S mode is selected (1). */
} PLAY32_SPI_I2SCFGR_I2SMode;

#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_SPI_I2SCFGR_Types */

/**
 * @defgroup PLAY32_SPI_I2SPR_Types SPI_I2S Prescaler Register (SPI_I2SPR)
 * @brief Bit positions, masks, and audio clock divider types for SPI_I2SPR (offset 0x20).
 * @{
 */
#pragma region SPI_I2SPR_REGISTER

#pragma region SPI_I2SPR_REGISTER_POSITION
#define PLAY32_SPI_I2SPR_I2SDIV_POS      (0U) /**< Bits [7:0]: I2S linear prescaler value position. */
#define PLAY32_SPI_I2SPR_ODD_POS         (8U) /**< Bit 8: Odd factor for the prescaler position. */
#define PLAY32_SPI_I2SPR_MCKOE_POS       (9U) /**< Bit 9: Master clock output enable position. */
#pragma endregion

#pragma region SPI_I2SPR_REGISTER_MASK
#define PLAY32_SPI_I2SPR_I2SDIV_MSK      (0xFFUL << PLAY32_SPI_I2SPR_I2SDIV_POS) /**< Bits [7:0] mask (0x000000FF). */
#define PLAY32_SPI_I2SPR_ODD_MSK         (1UL << PLAY32_SPI_I2SPR_ODD_POS)     /**< Bit 8 mask (0x00000100). */
#define PLAY32_SPI_I2SPR_MCKOE_MSK       (1UL << PLAY32_SPI_I2SPR_MCKOE_POS)   /**< Bit 9 mask (0x00000200). */
#pragma endregion

#pragma region SPI_I2SPR_REGISTER_ENUM

/** @brief I2S linear prescaler divider value type (`I2SDIV[7:0]`, valid values `2..255`). */
typedef uint8_t PLAY32_SPI_I2SPR_I2SDivider;

/**
 * @brief  Odd factor (`ODD`) for the I2S prescaler enumeration.
 */
typedef enum {
    PLAY32_SPI_I2SPR_ODD_FACTOR_2X        = 0U, /**< Real divider value is I2SDIV * 2 (0). */
    PLAY32_SPI_I2SPR_ODD_FACTOR_2X_PLUS_1 = 1U  /**< Real divider value is (I2SDIV * 2) + 1 (1). */
} PLAY32_SPI_I2SPR_OddFactor;

/** @brief Master clock output enable (`MCKOE`) control state type. */
typedef PLAY32_SPI_Switch PLAY32_SPI_I2SPR_MasterClockOutputEnable;

#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_SPI_I2SPR_Types */

/** @} */ /* End of PLAY32_SPI */

#endif /* PLAY32_SPI_TYPES_H */