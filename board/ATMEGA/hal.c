#include <avr/io.h> // bundled with avr-gcc

#include "hal/hal.h"

// TODO Pin mappings are Core+ specific, need better factoring
// TODO PARAMETERS NOT GLOBALS!!
#define LED_PIN 1 // D5 - TODO get the full mapping

#define SET_OUTPUT(pin) { DDRB |= 1 << (pin); }

void hal_init(void) {
  /* ATmega644PA initialization */
  SET_OUTPUT(LED_PIN);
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

void hal_led_set(uint8_t state) {
    if (state) {
        PORTB |= 1 << LED_PIN;
    } else {
        PORTB &= ~(1 << LED_PIN);
    }
}
