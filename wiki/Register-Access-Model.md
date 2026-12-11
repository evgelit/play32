# Register Access Model

Play32 describes STM32F401 peripheral registers and their fields with typed definitions in the `*_types.h` headers. The corresponding `*.h` files use X-Macro tables to generate `static inline` getters and setters for the fields supported by each register.

## Typed fields

Each field uses a dedicated enumeration or typedef instead of requiring callers to construct raw masks and shifts. Peripheral instances are passed explicitly where appropriate (for example, `PLAY32_TIM2`); singleton peripherals use their defined peripheral pointer.

## Hardware access semantics

The access mode in a register description determines the operation generated for the field. The project README describes these modes:

| Mode | Purpose |
| --- | --- |
| `SET_RMW` | Read-modify-write for ordinary writable fields |
| `SET_DIRECT` | Direct register write for fields whose hardware semantics require it |
| `SET_WO` | Write-only register access |
| `CLEAR_RC_W0` | Clear read/clear-by-writing-zero status flags with a write-zero operation |
| `CLEAR_RC_W1` | Clear read/clear-by-writing-one status flags with a write-one operation |
| `RO` | Read-only fields; no setter is generated |

Using the mode specified for each hardware field avoids inappropriate read-modify-write sequences for write-only registers and status flags. Do not replace these generated operations with generic bitwise writes unless the reference manual specifies that access pattern.

## Doxygen macro expansion

The API is generated through macros. The repository's `Doxyfile` enables `ENABLE_PREPROCESSING` and `MACRO_EXPANSION`, and `EXTRACT_ALL`, so Doxygen can expose the generated inline accessor API. See [Doxygen API Reference](Doxygen-API-Reference.md).
