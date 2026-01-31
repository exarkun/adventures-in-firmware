#include "hal/hal.h"

void hal_init(void) {
    /* ATmega644PA initialization - nothing needed yet */
}

void hal_delay_ms(uint32_t ms) {
    /* Simple busy-wait delay */
    while (ms--) {
        /* Roughly 1ms at 16MHz - very approximate */
        for (volatile uint16_t i = 0; i < 2000; i++) {
            __asm__ volatile ("nop");
        }
    }
}

void hal_gpio_set(uint8_t state) {
    /* TODO: Actually control an LED pin */
    /* For now, just a stub so it links */
    (void)state;
}
