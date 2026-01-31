#include <avr/io.h> // bundled with avr-gcc

#include "hal/hal.h"

uint8_t abstract_pin_to_digital_pin(uint8_t abstract_pin) {
  return abstract_pin;
}

void hal_init(void) {
  /* ATmega644PA initialization */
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

void hal_gpio_set_output(uint8_t pin) {
  DDRB |= 1 << abstract_pin_to_digital_pin(pin);
}


void hal_gpio_set(uint8_t pin, uint8_t state) {
    const uint8_t digital_pin = abstract_pin_to_digital_pin(pin);
    if (state) {
        PORTB |= 1 << digital_pin;
    } else {
        PORTB &= ~(1 << digital_pin);
    }
}
