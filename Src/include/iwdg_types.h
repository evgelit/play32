/**
 * @file    iwdg_types.h
 * @author  Eugene Litvin
 * @brief   Universal type definitions, bit positions, masks, and enums
 *          for Independent Watchdog (IWDG) of STM32F401 CCU.
 * @version 1.0.0
 * @date    2026-12-10
 *
 * @note    This file provides a strict compile-time type-safe interface
 *          for hardware registers manipulation without runtime overhead.
 *          IWDG is clocked by the dedicated ~32 kHz LSI RC oscillator and
 *          operates independently of the main system clock and Stop/Standby modes.
 *
 * @license This project is open-source, free, and community-driven.
 *          Distributed under the MIT License. See LICENSE for details.
 *          Feel free to use, modify, and distribute for any purpose.
 */

#ifndef PLAY32_IWDG_TYPES_H
#define PLAY32_IWDG_TYPES_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @defgroup PLAY32_IWDG Independent Watchdog (IWDG)
 * @brief Hardware register map, base address, bit masks, and type-safe enumerations for IWDG.
 * @{
 */

/**
 * @defgroup PLAY32_IWDG_Memory_Map Peripheral Base Address and Register Map
 * @brief APB1 base address calculation and memory-mapped register structure for IWDG.
 * @{
 */

/** @brief Base address of the APB1 peripheral bus (0x40000000). */
#define PLAY32_APB1_PERIPHERAL       (1UL << 30)

/** @brief Standard peripheral memory block stride (0x0400 bytes / 1 KB). */
#define PLAY32_BLOCK_SIZE            (1UL << 10)

/**
 * @brief  APB1 memory slot index for IWDG (offset 12 * 0x0400 = 0x3000).
 * @see    PLAY32_IWDG_BASE
 */
#define PLAY32_IWDG_BASE_POS         (12U)

/**
 * @brief  IWDG peripheral base address (0x40003000).
 * @note   Computed from @ref PLAY32_APB1_PERIPHERAL and @ref PLAY32_IWDG_BASE_POS.
 */
#define PLAY32_IWDG_BASE             (PLAY32_APB1_PERIPHERAL + (PLAY32_IWDG_BASE_POS * PLAY32_BLOCK_SIZE))

/**
 * @brief  Independent Watchdog (IWDG) hardware register map structure.
 * @note   Matches the memory-mapped register layout in STM32F401 RM0368 (Section 15.4.5, offsets 0x00-0x0C).
 */
typedef struct {
    volatile uint32_t KR;  /**< Offset: 0x00 - Key register (write-only). */
    volatile uint32_t PR;  /**< Offset: 0x04 - Prescaler register (write-protected until 0x5555 written to KR). */
    volatile uint32_t RLR; /**< Offset: 0x08 - Reload register (write-protected until 0x5555 written to KR). */
    volatile uint32_t SR;  /**< Offset: 0x0C - Status register (read-only). */
} PLAY32_IWDG_TypeDef;

/** @brief IWDG peripheral register map pointer (APB1, 0x40003000). */
#define PLAY32_IWDG ((PLAY32_IWDG_TypeDef *)PLAY32_IWDG_BASE)

/** @} */ /* End of PLAY32_IWDG_Memory_Map */

/**
 * @defgroup PLAY32_IWDG_Common_Types Common IWDG Enumerations
 * @brief Reusable hardware status flag enumeration across IWDG registers.
 * @{
 */
#pragma region IWDG_COMMON_ENUM

/**
 * @brief  IWDG hardware status flag state enumeration.
 */
typedef enum {
    PLAY32_IWDG_FLAG_NOT_SET = 0U, /**< Update completed / flag cleared (0). */
    PLAY32_IWDG_FLAG_SET     = 1U  /**< Update ongoing / flag set (1). */
} PLAY32_IWDG_Flag;

#pragma endregion
/** @} */ /* End of PLAY32_IWDG_Common_Types */

/**
 * @defgroup PLAY32_IWDG_KR_Types IWDG Key Register (IWDG_KR)
 * @brief Bit positions, masks, and magic command keys for IWDG_KR (offset 0x00).
 * @{
 */
#pragma region IWDG_KR_REGISTER

#pragma region IWDG_KR_REGISTER_POSITION
#define PLAY32_IWDG_KR_KEY_POS       (0U) /**< Bits [15:0]: Key value position. */
#pragma endregion

#pragma region IWDG_KR_REGISTER_MASK
#define PLAY32_IWDG_KR_KEY_MSK       (0xFFFFUL << PLAY32_IWDG_KR_KEY_POS) /**< Bits [15:0] mask (0x0000FFFF). */
#pragma endregion

#pragma region IWDG_KR_REGISTER_ENUM

/**
 * @brief  IWDG command key (`KEY[15:0]`) enumeration for `IWDG_KR`.
 * @note   Write-only 16-bit command key (bits 15:0 of IWDG_KR, KEY[15:0]). Writing any other value
 *         re-enables write protection on `IWDG_PR` and `IWDG_RLR`.
 */
typedef enum {
    PLAY32_IWDG_KR_KEY_UNLOCK = 0x5555U, /**< Enable write access to `IWDG_PR` and `IWDG_RLR` registers (0x5555). */
    PLAY32_IWDG_KR_KEY_RELOAD = 0xAAAAU, /**< Reload the 12-bit downcounter with `IWDG_RLR` value (0xAAAA). */
    PLAY32_IWDG_KR_KEY_START  = 0xCCCCU  /**< Start the independent watchdog (cannot be stopped once started) (0xCCCC). */
} PLAY32_IWDG_KR_Key;

#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_IWDG_KR_Types */

/**
 * @defgroup PLAY32_IWDG_PR_Types IWDG Prescaler Register (IWDG_PR)
 * @brief Bit positions, masks, and LSI clock divider enumeration for IWDG_PR (offset 0x04).
 * @{
 */
#pragma region IWDG_PR_REGISTER

#pragma region IWDG_PR_REGISTER_POSITION
#define PLAY32_IWDG_PR_PR_POS        (0U) /**< Bits [2:0]: Prescaler divider position. */
#pragma endregion

#pragma region IWDG_PR_REGISTER_MASK
#define PLAY32_IWDG_PR_PR_MSK        (0x7UL << PLAY32_IWDG_PR_PR_POS) /**< Bits [2:0] mask (0x00000007). */
#pragma endregion

#pragma region IWDG_PR_REGISTER_ENUM

/**
 * @brief  IWDG prescaler divider (`PR[2:0]`) enumeration (`f_LSI / div`, where `f_LSI ~ 32 kHz`).
 * @note   Write-protected: write `PLAY32_IWDG_KR_KEY_UNLOCK` (`0x5555`) to `IWDG_KR` first,
 *         and wait until `PVU` in `IWDG_SR` is cleared before reading back or modifying again.
 */
typedef enum {
    PLAY32_IWDG_PR_PRESCALER_DIV_4   = 0U, /**< Divider /4   (~8.0 kHz tick, max timeout ~512 ms) (000). */
    PLAY32_IWDG_PR_PRESCALER_DIV_8   = 1U, /**< Divider /8   (~4.0 kHz tick, max timeout ~1.024 s) (001). */
    PLAY32_IWDG_PR_PRESCALER_DIV_16  = 2U, /**< Divider /16  (~2.0 kHz tick, max timeout ~2.048 s) (010). */
    PLAY32_IWDG_PR_PRESCALER_DIV_32  = 3U, /**< Divider /32  (~1.0 kHz tick -> ~1 ms/tick, max ~4.096 s) (011). */
    PLAY32_IWDG_PR_PRESCALER_DIV_64  = 4U, /**< Divider /64  (~500 Hz tick, max timeout ~8.192 s) (100). */
    PLAY32_IWDG_PR_PRESCALER_DIV_128 = 5U, /**< Divider /128 (~250 Hz tick, max timeout ~16.384 s) (101). */
    PLAY32_IWDG_PR_PRESCALER_DIV_256 = 6U  /**< Divider /256 (~125 Hz tick, max timeout ~32.768 s) (110). */
} PLAY32_IWDG_PR_Prescaler;

#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_IWDG_PR_Types */

/**
 * @defgroup PLAY32_IWDG_RLR_Types IWDG Reload Register (IWDG_RLR)
 * @brief Bit positions, masks, and 12-bit reload value typedef for IWDG_RLR (offset 0x08).
 * @{
 */
#pragma region IWDG_RLR_REGISTER

#pragma region IWDG_RLR_REGISTER_POSITION
#define PLAY32_IWDG_RLR_RL_POS       (0U) /**< Bits [11:0]: Watchdog counter reload value position. */
#pragma endregion

#pragma region IWDG_RLR_REGISTER_MASK
#define PLAY32_IWDG_RLR_RL_MSK       (0xFFFUL << PLAY32_IWDG_RLR_RL_POS) /**< Bits [11:0] mask (0x00000FFF). */
#pragma endregion

#pragma region IWDG_RLR_REGISTER_ENUM

/**
 * @brief  12-bit watchdog counter reload value (`RL[11:0]`, valid range `0x000` to `0xFFF` / `0..4095`).
 * @note   Write-protected: write `PLAY32_IWDG_KR_KEY_UNLOCK` (`0x5555`) to `IWDG_KR` first,
 *         and wait until `RVU` in `IWDG_SR` is cleared before modifying again.
 */
typedef uint16_t PLAY32_IWDG_RLR_Reload;

#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_IWDG_RLR_Types */

/**
 * @defgroup PLAY32_IWDG_SR_Types IWDG Status Register (IWDG_SR)
 * @brief Bit positions, masks, and update-busy status flag types for IWDG_SR (offset 0x0C).
 * @{
 */
#pragma region IWDG_SR_REGISTER

#pragma region IWDG_SR_REGISTER_POSITION
#define PLAY32_IWDG_SR_PVU_POS       (0U) /**< Bit 0: Watchdog prescaler value update flag position. */
#define PLAY32_IWDG_SR_RVU_POS       (1U) /**< Bit 1: Watchdog counter reload value update flag position. */
#pragma endregion

#pragma region IWDG_SR_REGISTER_MASK
#define PLAY32_IWDG_SR_PVU_MSK       (1UL << PLAY32_IWDG_SR_PVU_POS) /**< Bit 0 mask (0x00000001). */
#define PLAY32_IWDG_SR_RVU_MSK       (1UL << PLAY32_IWDG_SR_RVU_POS) /**< Bit 1 mask (0x00000002). */
#pragma endregion

#pragma region IWDG_SR_REGISTER_ENUM

/** @brief Watchdog prescaler value update (`PVU`) ongoing status flag type. */
typedef PLAY32_IWDG_Flag PLAY32_IWDG_SR_PrescalerValueUpdate;

/** @brief Watchdog counter reload value update (`RVU`) ongoing status flag type. */
typedef PLAY32_IWDG_Flag PLAY32_IWDG_SR_ReloadValueUpdate;

#pragma endregion
#pragma endregion
/** @} */ /* End of PLAY32_IWDG_SR_Types */

/** @} */ /* End of PLAY32_IWDG */

#endif /* PLAY32_IWDG_TYPES_H */
