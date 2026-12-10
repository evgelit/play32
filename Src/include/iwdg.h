/**
 * @file    iwdg.h
 * @author  Eugene Litvin
 * @brief   Hardware register mapping and X-Macro code generator API
 *          for Independent Watchdog (IWDG) of STM32F401 CCU.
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

#ifndef PLAY32_IWDG_H
#define PLAY32_IWDG_H

#include "iwdg_types.h"

/**
 * @addtogroup PLAY32_IWDG
 * @{
 */

/**
 * @defgroup PLAY32_IWDG_Driver IWDG Register Accessor Generator API
 * @brief X-Macro descriptor table and compile-time inline register accessor functions.
 * @{
 */

/**
 * @brief  Master X-Macro descriptor table for the singleton IWDG peripheral (`PLAY32_IWDG`).
 * @details Maps each key command, prescaler, reload value, or synchronization status flag
 *          to its hardware register, bitfield mnemonic, strict typedef from @ref iwdg_types.h,
 *          and hardware access mode using the signature:
 *          `X(func_suffix, reg_name, bit_name, type_suffix, access_mode)`.
 *
 * @param  X  Generator macro invoked once per register field entry.
 *
 * @warning Ensure Doxygen is configured with `MACRO_EXPANSION = YES` if you want
 *          expanded inline functions to appear in the generated API documentation.
 * @see    PLAY32_IWDG_TypeDef
 * @see    PLAY32_IWDG
 */
#define IWDG_REGISTERS_TABLE(X) \
/************************************************* IWDG KR REGISTER **************************************************/\
X(key,                                             KR,           KEY,           Key,                          SET_WO  )\
\
/************************************************* IWDG PR REGISTER **************************************************/\
X(prescaler,                                       PR,           PR,            Prescaler,                    SET_RMW )\
\
/************************************************* IWDG RLR REGISTER *************************************************/\
X(reload,                                          RLR,          RL,            Reload,                       SET_RMW )\
\
/************************************************* IWDG SR REGISTER **************************************************/\
X(prescaler_value_update,                          SR,           PVU,           PrescalerValueUpdate,         RO      )\
X(reload_value_update,                             SR,           RVU,           ReloadValueUpdate,            RO      )

/*----------------------------------------------------------------------------
 * Writer Generators (Dispatched by 5th column: SET_RMW, SET_WO, RO)
 *----------------------------------------------------------------------------*/

#define GEN_SET_RMW(short_name, _reg, _sub_reg, _type)                                          \
    /**                                                                                         \
     * @brief  Sets the @c _sub_reg field (@c short_name) in @c IWDG_##_reg.                    \
     * @param[in] value  Typed value to write (@see PLAY32_IWDG_##_reg##_##_type).              \
     */                                                                                         \
    static inline void play32_iwdg_set_##short_name(                                            \
        const PLAY32_IWDG_##_reg##_##_type value                                                \
    ) {                                                                                         \
        PLAY32_IWDG->_reg = (PLAY32_IWDG->_reg & ~(PLAY32_IWDG_##_reg##_##_sub_reg##_MSK))      \
            | (((uint32_t)value << (PLAY32_IWDG_##_reg##_##_sub_reg##_POS))                     \
            & (PLAY32_IWDG_##_reg##_##_sub_reg##_MSK));                                         \
    }

#define GEN_SET_WO(short_name, _reg, _sub_reg, _type)                                           \
    /**                                                                                         \
     * @brief  Writes the write-only @c _sub_reg command (@c short_name) into @c IWDG_##_reg.   \
     * @param[in] value  Typed command key (@see PLAY32_IWDG_##_reg##_##_type).                 \
     */                                                                                         \
    static inline void play32_iwdg_set_##short_name(                                            \
        const PLAY32_IWDG_##_reg##_##_type value                                                \
    ) {                                                                                         \
        PLAY32_IWDG->_reg = ((uint32_t)value << (PLAY32_IWDG_##_reg##_##_sub_reg##_POS))        \
            & (PLAY32_IWDG_##_reg##_##_sub_reg##_MSK);                                          \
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
     * @brief  Gets the current @c _sub_reg field (@c short_name) from @c IWDG_##_reg.          \
     * @return Current field value cast to @ref PLAY32_IWDG_##_reg##_##_type.                   \
     */                                                                                         \
    static inline PLAY32_IWDG_##_reg##_##_type play32_iwdg_get_##short_name(void) {             \
        return (PLAY32_IWDG_##_reg##_##_type)                                                   \
            ((PLAY32_IWDG->_reg & (PLAY32_IWDG_##_reg##_##_sub_reg##_MSK))                      \
            >> (PLAY32_IWDG_##_reg##_##_sub_reg##_POS));                                        \
    }

/* Instantiate all IWDG setter and getter inline functions */
IWDG_REGISTERS_TABLE(DISPATCH_WRITER)
IWDG_REGISTERS_TABLE(GEN_GET)

#undef GEN_SET_RMW
#undef GEN_SET_WO
#undef GEN_RO
#undef DISPATCH_WRITER_IMPL
#undef DISPATCH_WRITER
#undef GEN_GET

/** @} */ /* End of PLAY32_IWDG_Driver */
/** @} */ /* End of PLAY32_IWDG */

#endif /* PLAY32_IWDG_H */
