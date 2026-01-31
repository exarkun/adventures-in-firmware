/* Startup code for STM32F030F4 */

#include <stdint.h>

/* Linker symbols from linker script */
extern uint32_t _estack;    /* Top of stack */
extern uint32_t _sdata;     /* Start of .data in RAM */
extern uint32_t _edata;     /* End of .data in RAM */
extern uint32_t _sidata;    /* Start of .data in FLASH */
extern uint32_t _sbss;      /* Start of .bss */
extern uint32_t _ebss;      /* End of .bss */

// 
void hal_init(void);

/* Main application entry point */
extern int main(void);

/* Default handler for unhandled interrupts */
void Default_Handler(void) {
    while (1) {
        /* Trap */
    }
}

/* Cortex-M0 core interrupts */
void Reset_Handler(void);
void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));

/* STM32F030F4 specific interrupts (28 external interrupts) */
void WWDG_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void RTC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void FLASH_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void RCC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI0_1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI2_3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI4_15_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel2_3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel4_5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void ADC1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_BRK_UP_TRG_COM_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_CC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM14_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM16_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM17_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPI1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USART1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));

/* Vector table - must be placed at address 0x08000000 */
__attribute__((section(".isr_vector")))
uint32_t vector_table[] = {
    (uint32_t)&_estack,                     /* Initial Stack Pointer */
    (uint32_t)Reset_Handler,                /* Reset Handler */
    (uint32_t)NMI_Handler,                  /* NMI Handler */
    (uint32_t)HardFault_Handler,            /* Hard Fault Handler */
    0,                                       /* Reserved */
    0,                                       /* Reserved */
    0,                                       /* Reserved */
    0,                                       /* Reserved */
    0,                                       /* Reserved */
    0,                                       /* Reserved */
    0,                                       /* Reserved */
    (uint32_t)SVC_Handler,                  /* SVCall Handler */
    0,                                       /* Reserved */
    0,                                       /* Reserved */
    (uint32_t)PendSV_Handler,               /* PendSV Handler */
    (uint32_t)SysTick_Handler,              /* SysTick Handler */
    
    /* External Interrupts - STM32F030F4 specific */
    (uint32_t)WWDG_IRQHandler,              /* Window Watchdog */
    0,                                       /* Reserved */
    (uint32_t)RTC_IRQHandler,               /* RTC */
    (uint32_t)FLASH_IRQHandler,             /* FLASH */
    (uint32_t)RCC_IRQHandler,               /* RCC */
    (uint32_t)EXTI0_1_IRQHandler,           /* EXTI Line 0 and 1 */
    (uint32_t)EXTI2_3_IRQHandler,           /* EXTI Line 2 and 3 */
    (uint32_t)EXTI4_15_IRQHandler,          /* EXTI Line 4 to 15 */
    0,                                       /* Reserved */
    (uint32_t)DMA1_Channel1_IRQHandler,     /* DMA1 Channel 1 */
    (uint32_t)DMA1_Channel2_3_IRQHandler,   /* DMA1 Channel 2 and 3 */
    (uint32_t)DMA1_Channel4_5_IRQHandler,   /* DMA1 Channel 4 and 5 */
    (uint32_t)ADC1_IRQHandler,              /* ADC1 */
    (uint32_t)TIM1_BRK_UP_TRG_COM_IRQHandler, /* TIM1 Break, Update, Trigger and Commutation */
    (uint32_t)TIM1_CC_IRQHandler,           /* TIM1 Capture Compare */
    0,                                       /* Reserved */
    (uint32_t)TIM3_IRQHandler,              /* TIM3 */
    0,                                       /* Reserved */
    0,                                       /* Reserved */
    (uint32_t)TIM14_IRQHandler,             /* TIM14 */
    0,                                       /* Reserved */
    (uint32_t)TIM16_IRQHandler,             /* TIM16 */
    (uint32_t)TIM17_IRQHandler,             /* TIM17 */
    (uint32_t)I2C1_IRQHandler,              /* I2C1 */
    0,                                       /* Reserved */
    (uint32_t)SPI1_IRQHandler,              /* SPI1 */
    0,                                       /* Reserved */
    (uint32_t)USART1_IRQHandler,            /* USART1 */
};

/* Reset handler - entry point after reset */
void Reset_Handler(void) {
    uint32_t *src, *dst;
    
    /* Copy .data section from FLASH to RAM */
    src = &_sidata;
    dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }
    
    /* Zero-initialize .bss section in RAM */
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }

    hal_init();

    /* Call main application */
    main();
    
    /* If main returns, loop forever */
    while (1) {
        /* Trap */
    }
}
