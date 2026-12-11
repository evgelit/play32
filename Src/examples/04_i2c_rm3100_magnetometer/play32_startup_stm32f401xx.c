#include <stdint.h>

/* Символы границ памяти, определенные в скрипте линковщика (.ld) */
extern uint32_t _estack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

/* Точка входа в основную программу пользователя */
extern int main(void);

/* Прототипы системных обработчиков */
void Reset_Handler(void);
void Default_Handler(void);

/* Системные исключения ядра ARM Cortex-M4 (слабые ссылки на заглушку) */
void NMI_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)    __attribute__((weak, alias("Default_Handler")));

/* Обработчики прерываний периферии (пример для уже написанных таймеров TIM2-TIM5) */
/* Обработчики прерываний периферии STM32F401 (RM0368, Table 37) */
void WWDG_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));
void PVD_IRQHandler(void)                __attribute__((weak, alias("Default_Handler")));
void TAMP_STAMP_IRQHandler(void)         __attribute__((weak, alias("Default_Handler")));
void RTC_WKUP_IRQHandler(void)           __attribute__((weak, alias("Default_Handler")));
void FLASH_IRQHandler(void)              __attribute__((weak, alias("Default_Handler")));
void RCC_IRQHandler(void)                __attribute__((weak, alias("Default_Handler")));
void EXTI0_IRQHandler(void)              __attribute__((weak, alias("Default_Handler")));
void EXTI1_IRQHandler(void)              __attribute__((weak, alias("Default_Handler")));
void EXTI2_IRQHandler(void)              __attribute__((weak, alias("Default_Handler")));
void EXTI3_IRQHandler(void)              __attribute__((weak, alias("Default_Handler")));
void EXTI4_IRQHandler(void)              __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream0_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream1_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream2_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream3_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream4_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream5_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream6_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void ADC_IRQHandler(void)                __attribute__((weak, alias("Default_Handler")));
void EXTI9_5_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void TIM1_BRK_TIM9_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void TIM1_UP_TIM10_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void TIM1_TRG_COM_TIM11_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_CC_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void TIM2_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));
void TIM3_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));
void TIM4_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));
void I2C1_EV_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void I2C1_ER_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void I2C2_EV_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void I2C2_ER_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void SPI1_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));
void SPI2_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));
void USART1_IRQHandler(void)             __attribute__((weak, alias("Default_Handler")));
void USART2_IRQHandler(void)             __attribute__((weak, alias("Default_Handler")));
void EXTI15_10_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void RTC_Alarm_IRQHandler(void)          __attribute__((weak, alias("Default_Handler")));
void OTG_FS_WKUP_IRQHandler(void)        __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream7_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void SDIO_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));
void TIM5_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));
void SPI3_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream0_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream1_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream2_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream3_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream4_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void OTG_FS_IRQHandler(void)             __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream5_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream6_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream7_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void USART6_IRQHandler(void)             __attribute__((weak, alias("Default_Handler")));
void I2C3_EV_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void I2C3_ER_IRQHandler(void)            __attribute__((weak, alias("Default_Handler")));
void FPU_IRQHandler(void)                __attribute__((weak, alias("Default_Handler")));
void SPI4_IRQHandler(void)               __attribute__((weak, alias("Default_Handler")));


/**
 * @brief  Заглушка для необработанных прерываний.
 * @note   Если сработает прерывание, для которого не написан свой обработчик,
 *         процессор зависнет здесь, что удобно отловить отладчиком.
 */
void Default_Handler(void) {
    while (1) {
        /* Бесконечный цикл ожидания отладчика */
    }
}

/**
 * @brief  Точка старта микроконтроллера после сброса (Reset).
 */
void Reset_Handler(void) {
    /* 1. Копируем секцию .data (инициализированные переменные) из FLASH в RAM */
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    /* 2. Обнуляем секцию .bss (неинициализированные переменные) в RAM */
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0UL;
    }

    /* 3. Включение аппаратного FPU (Cortex-M4: CP10 и CP11 Full Access) */
    (*(volatile uint32_t *)0xE000ED88UL) |= (0xFUL << 20);
    __asm volatile ("dsb");
    __asm volatile ("isb");

    /* 4. Передаем управление в main() */
    (void)main();

    /* Защита на случай выхода из main() */
    while (1) {
    }
}

/**
 * @brief  Таблица векторов прерываний (Vector Table) для STM32F401CC.
 * @note   Атрибут section(".isr_vector") помещает этот массив в самое начало FLASH
 *         согласно директиве KEEP(*(.isr_vector)) в скрипте линковщика.
 */
__attribute__((section(".isr_vector"), used))
const uint32_t vector_table[] = {
    (uint32_t)&_estack,           /* 0x00: Начальное значение указателя стека (SP) */
    (uint32_t)Reset_Handler,      /* 0x04: Reset Handler (точка старта программы) */
    (uint32_t)NMI_Handler,        /* 0x08: Non Maskable Interrupt */
    (uint32_t)HardFault_Handler,  /* 0x0C: Hard Fault (ошибка памяти/инструкций) */
    (uint32_t)MemManage_Handler,  /* 0x10: Memory Management Fault */
    (uint32_t)BusFault_Handler,   /* 0x14: Bus Fault */
    (uint32_t)UsageFault_Handler, /* 0x18: Usage Fault */
    0UL,                          /* 0x1C: Reserved */
    0UL,                          /* 0x20: Reserved */
    0UL,                          /* 0x24: Reserved */
    0UL,                          /* 0x28: Reserved */
    (uint32_t)SVC_Handler,        /* 0x2C: SVCall */
    (uint32_t)DebugMon_Handler,   /* 0x30: Debug Monitor */
    0UL,                          /* 0x34: Reserved */
    (uint32_t)PendSV_Handler,     /* 0x38: PendSV */
    (uint32_t)SysTick_Handler,    /* 0x3C: SysTick Timer */


    /* Внешние прерывания (IRQ 0 ... 84 для STM32F401) */
    [16 + 28] = (uint32_t)TIM2_IRQHandler, /* IRQ 28: TIM2 global interrupt */
    [16 + 29] = (uint32_t)TIM3_IRQHandler, /* IRQ 29: TIM3 global interrupt */
    [16 + 30] = (uint32_t)TIM4_IRQHandler, /* IRQ 30: TIM4 global interrupt */
    [16 + 50] = (uint32_t)TIM5_IRQHandler,
    [16 + 0]  = (uint32_t)WWDG_IRQHandler,
    [16 + 1]  = (uint32_t)PVD_IRQHandler,
    [16 + 2]  = (uint32_t)TAMP_STAMP_IRQHandler,
    [16 + 3]  = (uint32_t)RTC_WKUP_IRQHandler,
    [16 + 4]  = (uint32_t)FLASH_IRQHandler,
    [16 + 5]  = (uint32_t)RCC_IRQHandler,
    [16 + 6]  = (uint32_t)EXTI0_IRQHandler,
    [16 + 7]  = (uint32_t)EXTI1_IRQHandler,
    [16 + 8]  = (uint32_t)EXTI2_IRQHandler,
    [16 + 9]  = (uint32_t)EXTI3_IRQHandler,
    [16 + 10] = (uint32_t)EXTI4_IRQHandler,
    [16 + 11] = (uint32_t)DMA1_Stream0_IRQHandler,
    [16 + 12] = (uint32_t)DMA1_Stream1_IRQHandler,
    [16 + 13] = (uint32_t)DMA1_Stream2_IRQHandler,
    [16 + 14] = (uint32_t)DMA1_Stream3_IRQHandler,
    [16 + 15] = (uint32_t)DMA1_Stream4_IRQHandler,
    [16 + 16] = (uint32_t)DMA1_Stream5_IRQHandler,
    [16 + 17] = (uint32_t)DMA1_Stream6_IRQHandler,
    [16 + 18] = (uint32_t)ADC_IRQHandler,
    [16 + 23] = (uint32_t)EXTI9_5_IRQHandler,
    [16 + 24] = (uint32_t)TIM1_BRK_TIM9_IRQHandler,
    [16 + 25] = (uint32_t)TIM1_UP_TIM10_IRQHandler,
    [16 + 26] = (uint32_t)TIM1_TRG_COM_TIM11_IRQHandler,
    [16 + 27] = (uint32_t)TIM1_CC_IRQHandler,
    [16 + 31] = (uint32_t)I2C1_EV_IRQHandler,
    [16 + 32] = (uint32_t)I2C1_ER_IRQHandler,
    [16 + 33] = (uint32_t)I2C2_EV_IRQHandler,
    [16 + 34] = (uint32_t)I2C2_ER_IRQHandler,
    [16 + 35] = (uint32_t)SPI1_IRQHandler,
    [16 + 36] = (uint32_t)SPI2_IRQHandler,
    [16 + 37] = (uint32_t)USART1_IRQHandler,
    [16 + 38] = (uint32_t)USART2_IRQHandler,
    [16 + 40] = (uint32_t)EXTI15_10_IRQHandler,
    [16 + 41] = (uint32_t)RTC_Alarm_IRQHandler,
    [16 + 42] = (uint32_t)OTG_FS_WKUP_IRQHandler,
    [16 + 47] = (uint32_t)DMA1_Stream7_IRQHandler,
    [16 + 49] = (uint32_t)SDIO_IRQHandler,
    [16 + 51] = (uint32_t)SPI3_IRQHandler,
    [16 + 56] = (uint32_t)DMA2_Stream0_IRQHandler,
    [16 + 57] = (uint32_t)DMA2_Stream1_IRQHandler,
    [16 + 58] = (uint32_t)DMA2_Stream2_IRQHandler,
    [16 + 59] = (uint32_t)DMA2_Stream3_IRQHandler,
    [16 + 60] = (uint32_t)DMA2_Stream4_IRQHandler,
    [16 + 67] = (uint32_t)OTG_FS_IRQHandler,
    [16 + 68] = (uint32_t)DMA2_Stream5_IRQHandler,
    [16 + 69] = (uint32_t)DMA2_Stream6_IRQHandler,
    [16 + 70] = (uint32_t)DMA2_Stream7_IRQHandler,
    [16 + 71] = (uint32_t)USART6_IRQHandler,
    [16 + 72] = (uint32_t)I2C3_EV_IRQHandler,
    [16 + 73] = (uint32_t)I2C3_ER_IRQHandler,
    [16 + 81] = (uint32_t)FPU_IRQHandler,
    [16 + 84] = (uint32_t)SPI4_IRQHandler
};
