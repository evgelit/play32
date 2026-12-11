/**
 * @file    i2c_types.h
 * @author  Eugene Litvin
 * @brief   Universal type definitions, bit positions, masks, and enums
 *          for Inter-Integrated Circuit Interface (I2C) of STM32F401 CCU.
 * @version 1.0.0
 * @date    2026-12-11
 *
 * @note    This file provides a strict compile-time type-safe interface
 *          for hardware registers manipulation without runtime overhead.
 *
 * @license This project is open-source, free, and community-driven.
 *          Distributed under the MIT License. See LICENSE for details.
 *          Feel free to use, modify, and distribute for any purpose.
 */

#ifndef PLAY32_I2C_TYPES_H
#define PLAY32_I2C_TYPES_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @defgroup PLAY32_I2C Inter-Integrated Circuit Interface (I2C)
 * @brief Hardware register map, base addresses, bit masks, and type-safe enumerations for I2C1-I2C3.
 * @{
 */

/**
 * @defgroup PLAY32_I2C_Memory_Map Peripheral Base Addresses and Register Map
 * @brief APB1 base address calculations and memory-mapped register structure for I2C.
 * @{
 */

/** @brief Base address of the APB1 peripheral bus (0x40000000). */
#define PLAY32_APB1_PERIPHERAL       (1UL << 30)

/** @brief Standard peripheral memory block stride (0x0400 bytes / 1 KB). */
#define PLAY32_BLOCK_SIZE            (1UL << 10)

/** @brief APB1 memory slot indices for I2C1, I2C2, and I2C3. */
#define PLAY32_I2C1_BASE_POS         (21U) /**< 0x40005400 (21 * 0x0400). */
#define PLAY32_I2C2_BASE_POS         (22U) /**< 0x40005800 (22 * 0x0400). */
#define PLAY32_I2C3_BASE_POS         (23U) /**< 0x40005C00 (23 * 0x0400). */

/** @brief Computed peripheral base addresses for I2C1, I2C2, and I2C3. */
#define PLAY32_I2C1_BASE             (PLAY32_APB1_PERIPHERAL + (PLAY32_I2C1_BASE_POS * PLAY32_BLOCK_SIZE))
#define PLAY32_I2C2_BASE             (PLAY32_APB1_PERIPHERAL + (PLAY32_I2C2_BASE_POS * PLAY32_BLOCK_SIZE))
#define PLAY32_I2C3_BASE             (PLAY32_APB1_PERIPHERAL + (PLAY32_I2C3_BASE_POS * PLAY32_BLOCK_SIZE))

/**
 * @brief  Inter-Integrated Circuit Interface (I2C) hardware register map structure.
 * @note   Matches the memory-mapped register layout in STM32F401 RM0368 (Section 18.6.11, offsets 0x00-0x24).
 */
typedef struct {
    volatile uint32_t CR1;   /**< Offset: 0x00 - I2C Control register 1. */
    volatile uint32_t CR2;   /**< Offset: 0x04 - I2C Control register 2. */
    volatile uint32_t OAR1;  /**< Offset: 0x08 - I2C Own address register 1. */
    volatile uint32_t OAR2;  /**< Offset: 0x0C - I2C Own address register 2. */
    volatile uint32_t DR;    /**< Offset: 0x10 - I2C Data register. */
    volatile uint32_t SR1;   /**< Offset: 0x14 - I2C Status register 1. */
    volatile uint32_t SR2;   /**< Offset: 0x18 - I2C Status register 2. */
    volatile uint32_t CCR;   /**< Offset: 0x1C - I2C Clock control register. */
    volatile uint32_t TRISE; /**< Offset: 0x20 - I2C TRISE register. */
    volatile uint32_t FLTR;  /**< Offset: 0x24 - I2C FLTR register (analog & digital noise filters). */
} PLAY32_I2C_TypeDef;

/** @brief Peripheral register map pointers for I2C1, I2C2, and I2C3 (APB1). */
#define PLAY32_I2C1                  ((PLAY32_I2C_TypeDef *)PLAY32_I2C1_BASE)
#define PLAY32_I2C2                  ((PLAY32_I2C_TypeDef *)PLAY32_I2C2_BASE)
#define PLAY32_I2C3                  ((PLAY32_I2C_TypeDef *)PLAY32_I2C3_BASE)

/** @} */ /* End of PLAY32_I2C_Memory_Map */

/**
 * @defgroup PLAY32_I2C_Common_Types Common I2C Enumerations
 * @brief Reusable control switch and status flag enumerations across I2C registers.
 * @{
 */
#pragma region I2C_COMMON_ENUM

/**
 * @brief  Standard active-high control switch states for I2C feature and interrupt enable bits.
 */
typedef enum {
    PLAY32_I2C_SWITCH_DISABLED = 0U, /**< Feature or interrupt disabled (0). */
    PLAY32_I2C_SWITCH_ENABLED  = 1U  /**< Feature or interrupt enabled (1). */
} PLAY32_I2C_Switch;

/**
 * @brief  I2C hardware status flag state enumeration.
 */
typedef enum {
    PLAY32_I2C_FLAG_NOT_SET = 0U, /**< Status flag is cleared (0). */
    PLAY32_I2C_FLAG_SET     = 1U  /**< Status flag is set (1). */
} PLAY32_I2C_Flag;

#pragma endregion
/** @} */ /* End of PLAY32_I2C_Common_Types */

/**
 * @defgroup PLAY32_I2C_CR1_Types I2C Control Register 1 (I2C_CR1)
 * @brief Bit positions, masks, and protocol/SMBus/PEC enumerations for I2C_CR1 (offset 0x00).
 * @{
 */
#pragma region I2C_CR1_REGISTER

#pragma region I2C_CR1_REGISTER_POSITION
#define PLAY32_I2C_CR1_PE_POS            (0U)  /**< Bit 0: Peripheral enable position. */
#define PLAY32_I2C_CR1_SMBUS_POS         (1U)  /**< Bit 1: SMBus mode position. */
#define PLAY32_I2C_CR1_SMBTYPE_POS       (3U)  /**< Bit 3: SMBus type position. */
#define PLAY32_I2C_CR1_ENARP_POS         (4U)  /**< Bit 4: ARP enable position. */
#define PLAY32_I2C_CR1_ENPEC_POS         (5U)  /**< Bit 5: PEC enable position. */
#define PLAY32_I2C_CR1_ENGC_POS          (6U)  /**< Bit 6: General call enable position. */
#define PLAY32_I2C_CR1_NOSTRETCH_POS     (7U)  /**< Bit 7: Clock stretching disable (Slave mode) position. */
#define PLAY32_I2C_CR1_START_POS         (8U)  /**< Bit 8: Start generation position. */
#define PLAY32_I2C_CR1_STOP_POS          (9U)  /**< Bit 9: Stop generation position. */
#define PLAY32_I2C_CR1_ACK_POS           (10U) /**< Bit 10: Acknowledge enable position. */
#define PLAY32_I2C_CR1_POS_POS           (11U) /**< Bit 11: Acknowledge/PEC Position (for data reception) position. */
#define PLAY32_I2C_CR1_PEC_POS           (12U) /**< Bit 12: Packet error checking transfer position. */
#define PLAY32_I2C_CR1_ALERT_POS         (13U) /**< Bit 13: SMBus alert position. */
#define PLAY32_I2C_CR1_SWRST_POS         (15U) /**< Bit 15: Software reset position. */
#pragma endregion

#pragma region I2C_CR1_REGISTER_MASK
#define PLAY32_I2C_CR1_PE_MSK            (1UL << PLAY32_I2C_CR1_PE_POS)        /**< Bit 0 mask (0x00000001). */
#define PLAY32_I2C_CR1_SMBUS_MSK         (1UL << PLAY32_I2C_CR1_SMBUS_POS)     /**< Bit 1 mask (0x00000002). */
#define PLAY32_I2C_CR1_SMBTYPE_MSK       (1UL << PLAY32_I2C_CR1_SMBTYPE_POS)   /**< Bit 3 mask (0x00000008). */
#define PLAY32_I2C_CR1_ENARP_MSK         (1UL << PLAY32_I2C_CR1_ENARP_POS)     /**< Bit 4 mask (0x00000010). */
#define PLAY32_I2C_CR1_ENPEC_MSK         (1UL << PLAY32_I2C_CR1_ENPEC_POS)     /**< Bit 5 mask (0x00000020). */
#define PLAY32_I2C_CR1_ENGC_MSK          (1UL << PLAY32_I2C_CR1_ENGC_POS)      /**< Bit 6 mask (0x00000040). */
#define PLAY32_I2C_CR1_NOSTRETCH_MSK     (1UL << PLAY32_I2C_CR1_NOSTRETCH_POS) /**< Bit 7 mask (0x00000080). */
#define PLAY32_I2C_CR1_START_MSK         (1UL << PLAY32_I2C_CR1_START_POS)     /**< Bit 8 mask (0x00000100). */
#define PLAY32_I2C_CR1_STOP_MSK          (1UL << PLAY32_I2C_CR1_STOP_POS)      /**< Bit 9 mask (0x00000200). */
#define PLAY32_I2C_CR1_ACK_MSK           (1UL << PLAY32_I2C_CR1_ACK_POS)       /**< Bit 10 mask (0x00000400). */
#define PLAY32_I2C_CR1_POS_MSK           (1UL << PLAY32_I2C_CR1_POS_POS)       /**< Bit 11 mask (0x00000800). */
#define PLAY32_I2C_CR1_PEC_MSK           (1UL << PLAY32_I2C_CR1_PEC_POS)       /**< Bit 12 mask (0x00001000). */
#define PLAY32_I2C_CR1_ALERT_MSK         (1UL << PLAY32_I2C_CR1_ALERT_POS)     /**< Bit 13 mask (0x00002000). */
#define PLAY32_I2C_CR1_SWRST_MSK         (1UL << PLAY32_I2C_CR1_SWRST_POS)     /**< Bit 15 mask (0x00008000). */
#pragma endregion

#pragma region I2C_CR1_REGISTER_ENUM

/** @brief I2C peripheral enable (`PE`) control state type. */
typedef PLAY32_I2C_Switch PLAY32_I2C_CR1_PeripheralEnable;

/**
 * @brief  SMBus mode (`SMBUS`) selection enumeration.
 */
typedef enum {
    PLAY32_I2C_CR1_SMBUS_MODE_I2C   = 0U, /**< I2C mode (0). */
    PLAY32_I2C_CR1_SMBUS_MODE_SMBUS = 1U  /**< SMBus mode (1). */
} PLAY32_I2C_CR1_SmbusMode;

/**
 * @brief  SMBus type (`SMBTYPE`) selection enumeration.
 */
typedef enum {
    PLAY32_I2C_CR1_SMBUS_TYPE_DEVICE = 0U, /**< SMBus Device (0). */
    PLAY32_I2C_CR1_SMBUS_TYPE_HOST   = 1U  /**< SMBus Host (1). */
} PLAY32_I2C_CR1_SmbusType;

/** @brief Address Resolution Protocol (`ENARP`) enable control state type. */
typedef PLAY32_I2C_Switch PLAY32_I2C_CR1_ArpEnable;

/** @brief Packet Error Checking (`ENPEC`) enable control state type. */
typedef PLAY32_I2C_Switch PLAY32_I2C_CR1_PecEnable;

/** @brief General call (`ENGC`, address 00h) enable control state type. */
typedef PLAY32_I2C_Switch PLAY32_I2C_CR1_GeneralCallEnable;

/**
 * @brief  Clock stretching (`NOSTRETCH`) control enumeration (Slave mode).
 */
typedef enum {
    PLAY32_I2C_CR1_CLOCK_STRETCHING_ENABLED  = 0U, /**< Clock stretching enabled (0). */
    PLAY32_I2C_CR1_CLOCK_STRETCHING_DISABLED = 1U  /**< Clock stretching disabled (1). */
} PLAY32_I2C_CR1_NoStretch;

/** @brief Start condition generation (`START`) control state type (cleared by hardware after start is sent). */
typedef PLAY32_I2C_Switch PLAY32_I2C_CR1_StartGeneration;

/** @brief Stop condition generation (`STOP`) control state type (cleared by hardware when stop is detected). */
typedef PLAY32_I2C_Switch PLAY32_I2C_CR1_StopGeneration;

/** @brief Acknowledge (`ACK`) enable control state type. */
typedef PLAY32_I2C_Switch PLAY32_I2C_CR1_AcknowledgeEnable;

/**
 * @brief  Acknowledge/PEC Position (`POS`) enumeration for 2-byte master reception.
 */
typedef enum {
    PLAY32_I2C_CR1_ACK_POSITION_CURRENT_BYTE = 0U, /**< ACK bit controls the (N)ACK of the current byte being received (0). */
    PLAY32_I2C_CR1_ACK_POSITION_NEXT_BYTE    = 1U  /**< ACK bit controls the (N)ACK of the next byte received in the shift register (1). */
} PLAY32_I2C_CR1_AckPosition;

/** @brief Packet Error Checking transfer (`PEC`) request control state type. */
typedef PLAY32_I2C_Switch PLAY32_I2C_CR1_PecTransfer;

/**
 * @brief  SMBus alert (`ALERT`) pin drive enumeration (in SMBus mode).
 */
typedef enum {
    PLAY32_I2C_CR1_SMBUS_ALERT_RELEASE = 0U, /**< Releases SMBA pin high (0). */
    PLAY32_I2C_CR1_SMBUS_ALERT_LOW     = 1U  /**< Drives SMBA pin low (1). */
} PLAY32_I2C_CR1_SmbusAlert;

/**
 * @brief  Software reset (`SWRST`) state enumeration (useful for clearing locked I2C `BUSY` state).
 */
typedef enum {
    PLAY32_I2C_CR1_SOFTWARE_RESET_RELEASE = 0U, /**< I2C peripheral not under reset (0). */
    PLAY32_I2C_CR1_SOFTWARE_RESET_ASSERT  = 1U  /**< I2C peripheral under reset state (1). */
} PLAY32_I2C_CR1_SoftwareReset;

#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_I2C_CR1_Types */

/**
 * @defgroup PLAY32_I2C_CR2_Types I2C Control Register 2 (I2C_CR2)
 * @brief Bit positions, masks, and APB1 frequency/interrupt/DMA enumerations for I2C_CR2 (offset 0x04).
 * @{
 */
#pragma region I2C_CR2_REGISTER

#pragma region I2C_CR2_REGISTER_POSITION
#define PLAY32_I2C_CR2_FREQ_POS          (0U)  /**< Bits [5:0]: Peripheral clock frequency in MHz (2..42 MHz) position. */
#define PLAY32_I2C_CR2_ITERREN_POS       (8U)  /**< Bit 8: Error interrupt enable position. */
#define PLAY32_I2C_CR2_ITEVTEN_POS       (9U)  /**< Bit 9: Event interrupt enable position. */
#define PLAY32_I2C_CR2_ITBUFEN_POS       (10U) /**< Bit 10: Buffer interrupt enable position. */
#define PLAY32_I2C_CR2_DMAEN_POS         (11U) /**< Bit 11: DMA requests enable position. */
#define PLAY32_I2C_CR2_LAST_POS          (12U) /**< Bit 12: DMA last transfer position. */
#pragma endregion

#pragma region I2C_CR2_REGISTER_MASK
#define PLAY32_I2C_CR2_FREQ_MSK          (0x3FUL << PLAY32_I2C_CR2_FREQ_POS)    /**< Bits [5:0] mask (0x0000003F). */
#define PLAY32_I2C_CR2_ITERREN_MSK       (1UL << PLAY32_I2C_CR2_ITERREN_POS)    /**< Bit 8 mask (0x00000100). */
#define PLAY32_I2C_CR2_ITEVTEN_MSK       (1UL << PLAY32_I2C_CR2_ITEVTEN_POS)    /**< Bit 9 mask (0x00000200). */
#define PLAY32_I2C_CR2_ITBUFEN_MSK       (1UL << PLAY32_I2C_CR2_ITBUFEN_POS)    /**< Bit 10 mask (0x00000400). */
#define PLAY32_I2C_CR2_DMAEN_MSK         (1UL << PLAY32_I2C_CR2_DMAEN_POS)      /**< Bit 11 mask (0x00000800). */
#define PLAY32_I2C_CR2_LAST_MSK          (1UL << PLAY32_I2C_CR2_LAST_POS)       /**< Bit 12 mask (0x00001000). */
#pragma endregion

#pragma region I2C_CR2_REGISTER_ENUM

/** @brief Peripheral APB1 clock frequency value in MHz (`FREQ[5:0]`, valid range `2..42` on STM32F401). */
typedef uint8_t PLAY32_I2C_CR2_PeripheralClockFreqMHz;

/** @brief Error interrupt enable (`ITERREN`) control state type. */
typedef PLAY32_I2C_Switch PLAY32_I2C_CR2_ErrorInterruptEnable;

/** @brief Event interrupt enable (`ITEVTEN`) control state type. */
typedef PLAY32_I2C_Switch PLAY32_I2C_CR2_EventInterruptEnable;

/** @brief Buffer interrupt enable (`ITBUFEN`) control state type. */
typedef PLAY32_I2C_Switch PLAY32_I2C_CR2_BufferInterruptEnable;

/** @brief DMA requests enable (`DMAEN`) control state type. */
typedef PLAY32_I2C_Switch PLAY32_I2C_CR2_DmaEnable;

/**
 * @brief  DMA last transfer (`LAST`) selection enumeration (for master receiver EOT NACK).
 */
typedef enum {
    PLAY32_I2C_CR2_DMA_LAST_NOT_LAST = 0U, /**< Next DMA EOT is not the last transfer (0). */
    PLAY32_I2C_CR2_DMA_LAST_IS_LAST  = 1U  /**< Next DMA EOT is the last transfer (1). */
} PLAY32_I2C_CR2_DmaLastTransfer;

#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_I2C_CR2_Types */

/**
 * @defgroup PLAY32_I2C_OAR_Types I2C Own Address Registers (I2C_OAR1, I2C_OAR2)
 * @brief Bit positions, masks, and slave addressing types for I2C_OAR1 and I2C_OAR2 (offsets 0x08-0x0C).
 * @{
 */
#pragma region I2C_OAR_REGISTERS

#pragma region I2C_OAR_REGISTER_POSITION
#define PLAY32_I2C_OAR1_ADD0_POS         (0U)  /**< Bit 0: Interface address bit 0 (10-bit mode) position. */
#define PLAY32_I2C_OAR1_ADD7_1_POS       (1U)  /**< Bits [7:1]: Interface address bits [7:1] position. */
#define PLAY32_I2C_OAR1_ADD9_8_POS       (8U)  /**< Bits [9:8]: Interface address bits [9:8] (10-bit mode) position. */
#define PLAY32_I2C_OAR1_ADDMODE_POS      (15U) /**< Bit 15: Addressing mode (7-bit / 10-bit slave address) position. */

#define PLAY32_I2C_OAR2_ENDUAL_POS       (0U)  /**< Bit 0: Dual addressing mode enable position. */
#define PLAY32_I2C_OAR2_ADD2_POS         (1U)  /**< Bits [7:1]: Interface address 2 bits [7:1] position. */
#pragma endregion

#pragma region I2C_OAR_REGISTER_MASK
#define PLAY32_I2C_OAR1_ADD0_MSK         (1UL << PLAY32_I2C_OAR1_ADD0_POS)       /**< Bit 0 mask (0x00000001). */
#define PLAY32_I2C_OAR1_ADD7_1_MSK       (0x7FUL << PLAY32_I2C_OAR1_ADD7_1_POS)  /**< Bits [7:1] mask (0x000000FE). */
#define PLAY32_I2C_OAR1_ADD9_8_MSK       (0x3UL << PLAY32_I2C_OAR1_ADD9_8_POS)   /**< Bits [9:8] mask (0x00000300). */
#define PLAY32_I2C_OAR1_ADDMODE_MSK      (1UL << PLAY32_I2C_OAR1_ADDMODE_POS)    /**< Bit 15 mask (0x00008000). */

#define PLAY32_I2C_OAR2_ENDUAL_MSK       (1UL << PLAY32_I2C_OAR2_ENDUAL_POS)     /**< Bit 0 mask (0x00000001). */
#define PLAY32_I2C_OAR2_ADD2_MSK         (0x7FUL << PLAY32_I2C_OAR2_ADD2_POS)    /**< Bits [7:1] mask (0x000000FE). */
#pragma endregion

#pragma region I2C_OAR_REGISTER_ENUM
/** @brief Bit 0 of 10-bit own slave address (`ADD0`). */
typedef uint8_t PLAY32_I2C_OAR1_AddressBit0;

/** @brief 7-bit own slave address value (`ADD[7:1]`). */
typedef uint8_t PLAY32_I2C_OAR1_Address7Bit;

/** @brief Upper 2 bits of 10-bit own slave address (`ADD[9:8]`). */
typedef uint8_t PLAY32_I2C_OAR1_AddressBits9To8;

/**
 * @brief  Slave addressing mode (`ADDMODE`) selection enumeration.
 */
typedef enum {
    PLAY32_I2C_OAR1_ADDRESS_MODE_7_BIT  = 0U, /**< 7-bit slave address (10-bit address not acknowledged) (0). */
    PLAY32_I2C_OAR1_ADDRESS_MODE_10_BIT = 1U  /**< 10-bit slave address (7-bit address not acknowledged) (1). */
} PLAY32_I2C_OAR1_AddressMode;

/** @brief Dual addressing mode (`ENDUAL`) enable control state type. */
typedef PLAY32_I2C_Switch PLAY32_I2C_OAR2_DualAddressEnable;

/** @brief Secondary 7-bit own slave address value (`ADD2[7:1]`). */
typedef uint8_t PLAY32_I2C_OAR2_Address2;
#pragma endregion

#pragma endregion
/** @} */ /* End of PLAY32_I2C_OAR_Types */

/**
 * @defgroup PLAY32_I2C_DR_Types I2C Data Register (I2C_DR)
 * @brief Bit positions, masks, and 8-bit data byte typedef for I2C_DR (offset 0x10).
 * @{
 */
#pragma region I2C_DR_REGISTER

#pragma region I2C_DR_REGISTER_POSITION
#define PLAY32_I2C_DR_DR_POS             (0U) /**< Bits [7:0]: 8-bit Data register position. */
#pragma endregion

#pragma region I2C_DR_REGISTER_MASK
#define PLAY32_I2C_DR_DR_MSK             (0xFFUL << PLAY32_I2C_DR_DR_POS) /**< Bits [7:0] mask (0x000000FF). */
#pragma endregion

#pragma region I2C_DR_REGISTER_ENUM
/** @brief 8-bit I2C transmit/receive data byte type (`DR[7:0]`). */
typedef uint8_t PLAY32_I2C_DR_Data;
#pragma endregion

#pragma endregion
/** @} */ /* End of PLAY32_I2C_DR_Types */

/**
 * @defgroup PLAY32_I2C_SR1_Types I2C Status Register 1 (I2C_SR1)
 * @brief Bit positions, masks, and event/error status flag types for I2C_SR1 (offset 0x14).
 * @{
 */
#pragma region I2C_SR1_REGISTER

#pragma region I2C_SR1_REGISTER_POSITION
#define PLAY32_I2C_SR1_SB_POS            (0U)  /**< Bit 0: Start bit (Master mode) flag position. */
#define PLAY32_I2C_SR1_ADDR_POS          (1U)  /**< Bit 1: Address sent (master) / matched (slave) flag position. */
#define PLAY32_I2C_SR1_BTF_POS           (2U)  /**< Bit 2: Byte transfer finished flag position. */
#define PLAY32_I2C_SR1_ADD10_POS         (3U)  /**< Bit 3: 10-bit header sent (Master mode) flag position. */
#define PLAY32_I2C_SR1_STOPF_POS         (4U)  /**< Bit 4: Stop detection (Slave mode) flag position. */
#define PLAY32_I2C_SR1_RXNE_POS          (6U)  /**< Bit 6: Data register not empty (receivers) flag position. */
#define PLAY32_I2C_SR1_TXE_POS           (7U)  /**< Bit 7: Data register empty (transmitters) flag position. */
#define PLAY32_I2C_SR1_BERR_POS          (8U)  /**< Bit 8: Bus error flag position (`rc_w0`). */
#define PLAY32_I2C_SR1_ARLO_POS          (9U)  /**< Bit 9: Arbitration lost (master) flag position (`rc_w0`). */
#define PLAY32_I2C_SR1_AF_POS            (10U) /**< Bit 10: Acknowledge failure flag position (`rc_w0`). */
#define PLAY32_I2C_SR1_OVR_POS           (11U) /**< Bit 11: Overrun/Underrun flag position (`rc_w0`). */
#define PLAY32_I2C_SR1_PECERR_POS        (12U) /**< Bit 12: PEC Error in reception flag position (`rc_w0`). */
#define PLAY32_I2C_SR1_TIMEOUT_POS       (14U) /**< Bit 14: Timeout or Tlow error flag position (`rc_w0`). */
#define PLAY32_I2C_SR1_SMBALERT_POS      (15U) /**< Bit 15: SMBus alert flag position (`rc_w0`). */
#pragma endregion

#pragma region I2C_SR1_REGISTER_MASK
#define PLAY32_I2C_SR1_SB_MSK            (1UL << PLAY32_I2C_SR1_SB_POS)       /**< Bit 0 mask (0x00000001). */
#define PLAY32_I2C_SR1_ADDR_MSK          (1UL << PLAY32_I2C_SR1_ADDR_POS)     /**< Bit 1 mask (0x00000002). */
#define PLAY32_I2C_SR1_BTF_MSK           (1UL << PLAY32_I2C_SR1_BTF_POS)      /**< Bit 2 mask (0x00000004). */
#define PLAY32_I2C_SR1_ADD10_MSK         (1UL << PLAY32_I2C_SR1_ADD10_POS)    /**< Bit 3 mask (0x00000008). */
#define PLAY32_I2C_SR1_STOPF_MSK         (1UL << PLAY32_I2C_SR1_STOPF_POS)    /**< Bit 4 mask (0x00000010). */
#define PLAY32_I2C_SR1_RXNE_MSK          (1UL << PLAY32_I2C_SR1_RXNE_POS)     /**< Bit 6 mask (0x00000040). */
#define PLAY32_I2C_SR1_TXE_MSK           (1UL << PLAY32_I2C_SR1_TXE_POS)      /**< Bit 7 mask (0x00000080). */
#define PLAY32_I2C_SR1_BERR_MSK          (1UL << PLAY32_I2C_SR1_BERR_POS)     /**< Bit 8 mask (0x00000100). */
#define PLAY32_I2C_SR1_ARLO_MSK          (1UL << PLAY32_I2C_SR1_ARLO_POS)     /**< Bit 9 mask (0x00000200). */
#define PLAY32_I2C_SR1_AF_MSK            (1UL << PLAY32_I2C_SR1_AF_POS)       /**< Bit 10 mask (0x00000400). */
#define PLAY32_I2C_SR1_OVR_MSK           (1UL << PLAY32_I2C_SR1_OVR_POS)      /**< Bit 11 mask (0x00000800). */
#define PLAY32_I2C_SR1_PECERR_MSK        (1UL << PLAY32_I2C_SR1_PECERR_POS)   /**< Bit 12 mask (0x00001000). */
#define PLAY32_I2C_SR1_TIMEOUT_MSK       (1UL << PLAY32_I2C_SR1_TIMEOUT_POS)  /**< Bit 14 mask (0x00004000). */
#define PLAY32_I2C_SR1_SMBALERT_MSK      (1UL << PLAY32_I2C_SR1_SMBALERT_POS) /**< Bit 15 mask (0x00008000). */
#pragma endregion

#pragma region I2C_SR1_REGISTER_ENUM
typedef PLAY32_I2C_Flag PLAY32_I2C_SR1_StartBit;             /**< Start bit (`SB`) status flag type. */
typedef PLAY32_I2C_Flag PLAY32_I2C_SR1_AddressSentMatched;   /**< Address sent/matched (`ADDR`) status flag type. */
typedef PLAY32_I2C_Flag PLAY32_I2C_SR1_ByteTransferFinished; /**< Byte transfer finished (`BTF`) status flag type. */
typedef PLAY32_I2C_Flag PLAY32_I2C_SR1_Address10BitHeaderSent; /**< 10-bit header sent (`ADD10`) status flag type. */
typedef PLAY32_I2C_Flag PLAY32_I2C_SR1_StopDetection;        /**< Stop detection (`STOPF`) status flag type. */
typedef PLAY32_I2C_Flag PLAY32_I2C_SR1_RxNotEmpty;           /**< Receive data register not empty (`RXNE`) status flag type. */
typedef PLAY32_I2C_Flag PLAY32_I2C_SR1_TxEmpty;              /**< Transmit data register empty (`TXE`) status flag type. */
typedef PLAY32_I2C_Flag PLAY32_I2C_SR1_BusError;             /**< Bus error (`BERR`) status flag type (`rc_w0`). */
typedef PLAY32_I2C_Flag PLAY32_I2C_SR1_ArbitrationLost;      /**< Arbitration lost (`ARLO`) status flag type (`rc_w0`). */
typedef PLAY32_I2C_Flag PLAY32_I2C_SR1_AcknowledgeFailure;   /**< Acknowledge failure (`AF`) status flag type (`rc_w0`). */
typedef PLAY32_I2C_Flag PLAY32_I2C_SR1_OverrunUnderrun;      /**< Overrun/Underrun (`OVR`) status flag type (`rc_w0`). */
typedef PLAY32_I2C_Flag PLAY32_I2C_SR1_PecError;             /**< PEC reception error (`PECERR`) status flag type (`rc_w0`). */
typedef PLAY32_I2C_Flag PLAY32_I2C_SR1_TimeoutError;         /**< Timeout/Tlow error (`TIMEOUT`) status flag type (`rc_w0`). */
typedef PLAY32_I2C_Flag PLAY32_I2C_SR1_SmbusAlertStatus;     /**< SMBus alert (`SMBALERT`) status flag type (`rc_w0`). */
#pragma endregion

#pragma endregion
/** @} */ /* End of PLAY32_I2C_SR1_Types */

/**
 * @defgroup PLAY32_I2C_SR2_Types I2C Status Register 2 (I2C_SR2)
 * @brief Bit positions, masks, and bus/role/PEC status types for I2C_SR2 (offset 0x18).
 * @{
 */
#pragma region I2C_SR2_REGISTER

#pragma region I2C_SR2_REGISTER_POSITION
#define PLAY32_I2C_SR2_MSL_POS           (0U) /**< Bit 0: Master/slave status position. */
#define PLAY32_I2C_SR2_BUSY_POS          (1U) /**< Bit 1: Bus busy flag position. */
#define PLAY32_I2C_SR2_TRA_POS           (2U) /**< Bit 2: Transmitter/receiver status position. */
#define PLAY32_I2C_SR2_GENCALL_POS       (4U) /**< Bit 4: General call address (Slave mode) flag position. */
#define PLAY32_I2C_SR2_SMBDEFAULT_POS    (5U) /**< Bit 5: SMBus device default address flag position. */
#define PLAY32_I2C_SR2_SMBHOST_POS       (6U) /**< Bit 6: SMBus host header (Slave mode) flag position. */
#define PLAY32_I2C_SR2_DUALF_POS         (7U) /**< Bit 7: Dual flag (Slave mode) position. */
#define PLAY32_I2C_SR2_PEC_POS           (8U) /**< Bits [15:8]: Packet error checking register value position. */
#pragma endregion

#pragma region I2C_SR2_REGISTER_MASK
#define PLAY32_I2C_SR2_MSL_MSK           (1UL << PLAY32_I2C_SR2_MSL_POS)        /**< Bit 0 mask (0x00000001). */
#define PLAY32_I2C_SR2_BUSY_MSK          (1UL << PLAY32_I2C_SR2_BUSY_POS)       /**< Bit 1 mask (0x00000002). */
#define PLAY32_I2C_SR2_TRA_MSK           (1UL << PLAY32_I2C_SR2_TRA_POS)        /**< Bit 2 mask (0x00000004). */
#define PLAY32_I2C_SR2_GENCALL_MSK       (1UL << PLAY32_I2C_SR2_GENCALL_POS)    /**< Bit 4 mask (0x00000010). */
#define PLAY32_I2C_SR2_SMBDEFAULT_MSK    (1UL << PLAY32_I2C_SR2_SMBDEFAULT_POS) /**< Bit 5 mask (0x00000020). */
#define PLAY32_I2C_SR2_SMBHOST_MSK       (1UL << PLAY32_I2C_SR2_SMBHOST_POS)    /**< Bit 6 mask (0x00000040). */
#define PLAY32_I2C_SR2_DUALF_MSK         (1UL << PLAY32_I2C_SR2_DUALF_POS)      /**< Bit 7 mask (0x00000080). */
#define PLAY32_I2C_SR2_PEC_MSK           (0xFFUL << PLAY32_I2C_SR2_PEC_POS)     /**< Bits [15:8] mask (0x0000FF00). */
#pragma endregion

#pragma region I2C_SR2_REGISTER_ENUM

/**
 * @brief  Current Master/Slave mode (`MSL`) status enumeration.
 */
typedef enum {
    PLAY32_I2C_SR2_MODE_SLAVE  = 0U, /**< Slave Mode (0). */
    PLAY32_I2C_SR2_MODE_MASTER = 1U  /**< Master Mode (1). */
} PLAY32_I2C_SR2_MasterSlave;

/** @brief Bus busy (`BUSY`) status flag type (`1` = communication ongoing on SDA/SCL). */
typedef PLAY32_I2C_Flag PLAY32_I2C_SR2_Busy;

/**
 * @brief  Transmitter/Receiver (`TRA`) direction status enumeration.
 */
typedef enum {
    PLAY32_I2C_SR2_DIRECTION_RECEIVER    = 0U, /**< Data bytes received (0). */
    PLAY32_I2C_SR2_DIRECTION_TRANSMITTER = 1U  /**< Data bytes transmitted (1). */
} PLAY32_I2C_SR2_TransmitterReceiver;

/** @brief General call (`GENCALL`) reception status flag type. */
typedef PLAY32_I2C_Flag PLAY32_I2C_SR2_GeneralCall;

/** @brief SMBus device default address (`SMBDEFAULT`) status flag type. */
typedef PLAY32_I2C_Flag PLAY32_I2C_SR2_SmbusDefault;

/** @brief SMBus host header (`SMBHOST`) status flag type. */
typedef PLAY32_I2C_Flag PLAY32_I2C_SR2_SmbusHost;

/**
 * @brief  Matched own address flag (`DUALF`) enumeration (Slave mode).
 */
typedef enum {
    PLAY32_I2C_SR2_DUAL_FLAG_OAR1 = 0U, /**< Received address matched with OAR1 (0). */
    PLAY32_I2C_SR2_DUAL_FLAG_OAR2 = 1U  /**< Received address matched with OAR2 (1). */
} PLAY32_I2C_SR2_DualFlag;

/** @brief Internal Packet Error Checking byte value (`PEC[7:0]`). */
typedef uint8_t PLAY32_I2C_SR2_PecValue;

#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_I2C_SR2_Types */

/**
 * @defgroup PLAY32_I2C_Timing_Types I2C Clock Control, Rise Time, and Filter Registers (I2C_CCR, I2C_TRISE, I2C_FLTR)
 * @brief Bit positions, masks, and SCL timing/noise filter types (offsets 0x1C-0x24).
 * @{
 */
#pragma region I2C_TIMING_REGISTERS

#pragma region I2C_TIMING_REGISTER_POSITION
#define PLAY32_I2C_CCR_CCR_POS           (0U)  /**< Bits [11:0]: Clock control register divider value position. */
#define PLAY32_I2C_CCR_DUTY_POS          (14U) /**< Bit 14: Fast mode duty cycle position. */
#define PLAY32_I2C_CCR_FS_POS            (15U) /**< Bit 15: I2C master mode speed selection (Sm / Fm) position. */

#define PLAY32_I2C_TRISE_TRISE_POS       (0U)  /**< Bits [5:0]: Maximum rise time in Fm/Sm mode position. */

#define PLAY32_I2C_FLTR_DNF_POS          (0U)  /**< Bits [3:0]: Digital noise filter capability (0..15 * t_PCLK1) position. */
#define PLAY32_I2C_FLTR_ANOFF_POS        (4U)  /**< Bit 4: Analog noise filter OFF position. */
#pragma endregion

#pragma region I2C_TIMING_REGISTER_MASK
#define PLAY32_I2C_CCR_CCR_MSK           (0xFFFUL << PLAY32_I2C_CCR_CCR_POS)   /**< Bits [11:0] mask (0x00000FFF). */
#define PLAY32_I2C_CCR_DUTY_MSK          (1UL << PLAY32_I2C_CCR_DUTY_POS)      /**< Bit 14 mask (0x00004000). */
#define PLAY32_I2C_CCR_FS_MSK            (1UL << PLAY32_I2C_CCR_FS_POS)        /**< Bit 15 mask (0x00008000). */

#define PLAY32_I2C_TRISE_TRISE_MSK       (0x3FUL << PLAY32_I2C_TRISE_TRISE_POS)/**< Bits [5:0] mask (0x0000003F). */

#define PLAY32_I2C_FLTR_DNF_MSK          (0xFUL << PLAY32_I2C_FLTR_DNF_POS)    /**< Bits [3:0] mask (0x0000000F). */
#define PLAY32_I2C_FLTR_ANOFF_MSK        (1UL << PLAY32_I2C_FLTR_ANOFF_POS)    /**< Bit 4 mask (0x00000010). */
#pragma endregion

#pragma region I2C_TIMING_REGISTER_ENUM

/** @brief 12-bit SCL clock control divider value (`CCR[11:0]`). */
typedef uint16_t PLAY32_I2C_CCR_ClockControl;

/**
 * @brief  Fast mode (`400 kHz`) duty cycle (`DUTY`) enumeration.
 */
typedef enum {
    PLAY32_I2C_CCR_FAST_MODE_DUTY_2    = 0U, /**< Fm mode t_low / t_high = 2 (0). */
    PLAY32_I2C_CCR_FAST_MODE_DUTY_16_9 = 1U  /**< Fm mode t_low / t_high = 16/9 (1). */
} PLAY32_I2C_CCR_FastModeDuty;

/**
 * @brief  I2C master speed mode (`F/S`) selection enumeration.
 */
typedef enum {
    PLAY32_I2C_CCR_SPEED_MODE_STANDARD = 0U, /**< Standard Mode I2C (up to 100 kHz) (0). */
    PLAY32_I2C_CCR_SPEED_MODE_FAST     = 1U  /**< Fast Mode I2C (up to 400 kHz) (1). */
} PLAY32_I2C_CCR_SpeedMode;

/** @brief 6-bit maximum SCL rise time value (`TRISE[5:0]`, e.g., `FREQ_MHz + 1` in Sm mode). */
typedef uint8_t PLAY32_I2C_TRISE_RiseTime;

/** @brief Digital noise filter width (`DNF[3:0]`, `0` = disabled, `1..15` = filter spikes up to `N * t_PCLK1`). */
typedef uint8_t PLAY32_I2C_FLTR_DigitalNoiseFilter;

/**
 * @brief  Analog noise filter (`ANOFF`) control enumeration.
 */
typedef enum {
    PLAY32_I2C_FLTR_ANALOG_FILTER_ENABLED  = 0U, /**< Analog noise filter enabled (0). */
    PLAY32_I2C_FLTR_ANALOG_FILTER_DISABLED = 1U  /**< Analog noise filter disabled (1). */
} PLAY32_I2C_FLTR_AnalogFilterOff;

#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_I2C_Timing_Types */

/** @} */ /* End of PLAY32_I2C */

#endif /* PLAY32_I2C_TYPES_H */
