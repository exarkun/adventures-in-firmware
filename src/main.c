// Minimal main.c for Cortex-M0 that immediately goes to sleep
#include <stdint.h>

// ARM Cortex-M0 System Control Register
#define SCR     (*((volatile uint32_t*)0xE000ED10))

// SCR bits
#define SCR_SLEEPONEXIT  (1 << 1)  // Sleep on return from ISR
#define SCR_SLEEPDEEP    (1 << 2)  // Deep sleep mode

// Function to enter sleep mode
static inline void sleep(void) {
    __asm volatile ("wfi");  // Wait For Interrupt instruction
}

int main(void) {
    // Optional: Configure system for deep sleep mode
    // SCR |= SCR_SLEEPDEEP;
    
    // Enter sleep mode immediately
    sleep();
    
    // If we wake up from an interrupt, go back to sleep
    while(1) {
        sleep();
    }
    
    return 0;
}
