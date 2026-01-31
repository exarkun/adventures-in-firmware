#include <stdint.h>
#include "hal/hal.h"

#define SCR     (*((volatile uint32_t*)0xE000ED10))
#define SCR_SLEEPDEEP    (1 << 2)

static inline void sleep(void) {
    __asm volatile ("wfi");
}

void hal_init(void) {
    // ARM-specific initialization
}

void hal_delay_ms(uint32_t ms) {
#error "hal_delay_ms not implemented for STM"
}

void hal_gpio_set(uint8_t state) {
#error "hal_gpio_set not implemented for STM"
}
