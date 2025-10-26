// Minimal startup.c for Cortex-M0
#include <stdint.h>

// External symbols from linker script
extern uint32_t _estack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

// Main function prototype
extern int main(void);

// Default handler
void Default_Handler(void) {
    while(1);
}

// Weak aliases for interrupt handlers
void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));

// Reset handler
void Reset_Handler(void) {
    uint32_t *src, *dst;
    
    // Copy data section from flash to RAM
    src = &_sidata;
    dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }
    
    // Zero out BSS section
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }
    
    // Call main
    main();
    
    // Hang if main returns
    while(1);
}

// Vector table
__attribute__((section(".isr_vector")))
uint32_t vectors[] = {
    (uint32_t)&_estack,           // Initial stack pointer
    (uint32_t)Reset_Handler,      // Reset handler
    (uint32_t)NMI_Handler,        // NMI handler
    (uint32_t)HardFault_Handler,  // Hard fault handler
    0,                            // Reserved
    0,                            // Reserved
    0,                            // Reserved
    0,                            // Reserved
    0,                            // Reserved
    0,                            // Reserved
    0,                            // Reserved
    (uint32_t)SVC_Handler,        // SVCall handler
    0,                            // Reserved
    0,                            // Reserved
    (uint32_t)PendSV_Handler,     // PendSV handler
    (uint32_t)SysTick_Handler,    // SysTick handler
    // Add peripheral interrupt handlers as needed
};
// Minimal startup.c for Cortex-M0
#include <stdint.h>

// External symbols from linker script
extern uint32_t _estack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

// Main function prototype
extern int main(void);

// Default handler
void Default_Handler(void) {
    while(1);
}

// Weak aliases for interrupt handlers
void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));

// Reset handler
void Reset_Handler(void) {
    uint32_t *src, *dst;
    
    // Copy data section from flash to RAM
    src = &_sidata;
    dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }
    
    // Zero out BSS section
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }
    
    // Call main
    main();
    
    // Hang if main returns
    while(1);
}

// Vector table
__attribute__((section(".isr_vector")))
uint32_t vectors[] = {
    (uint32_t)&_estack,           // Initial stack pointer
    (uint32_t)Reset_Handler,      // Reset handler
    (uint32_t)NMI_Handler,        // NMI handler
    (uint32_t)HardFault_Handler,  // Hard fault handler
    0,                            // Reserved
    0,                            // Reserved
    0,                            // Reserved
    0,                            // Reserved
    0,                            // Reserved
    0,                            // Reserved
    0,                            // Reserved
    (uint32_t)SVC_Handler,        // SVCall handler
    0,                            // Reserved
    0,                            // Reserved
    (uint32_t)PendSV_Handler,     // PendSV handler
    (uint32_t)SysTick_Handler,    // SysTick handler
    // Add peripheral interrupt handlers as needed
};
