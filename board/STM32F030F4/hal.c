#include <stdint.h>

#define SCR     (*((volatile uint32_t*)0xE000ED10))
#define SCR_SLEEPDEEP    (1 << 2)

static inline void sleep(void) {
    __asm volatile ("wfi");
}

void hal_init(void) {
    // ARM-specific initialization
}
