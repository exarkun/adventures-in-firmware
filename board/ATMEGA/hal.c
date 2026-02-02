#include <avr/io.h> // bundled with avr-gcc
#include <assert.h>

#include "hal/hal.h"
#include "board.h"

// Helper to get DDR register pointer for a port.
static volatile uint8_t* get_port(hal_port_t port) {
    switch (port) {
        case HAL_PORT_A: return &PORTA;
        case HAL_PORT_B: return &PORTB;
        case HAL_PORT_C: return &PORTC;
        case HAL_PORT_D: return &PORTD;
        default:
          // This is meant to be unreachable.  We covered all of the cases of
          // the enum.  However, C's not super safe so it's hard to have a lot
          // of confidence that it's _definitely_ unreachable.  Hang the
          // system rather than proceed from this point.  TODO Replace assert
          // with something that makes the hung-state externally visible.
          assert(0 && "Invalid port");
          __builtin_unreachable();
    }
}
  
// Helper to get PORT register pointer for a port.
static volatile uint8_t* get_ddr(hal_port_t port) {
    switch (port) {
        case HAL_PORT_A: return &DDRA;
        case HAL_PORT_B: return &DDRB;
        case HAL_PORT_C: return &DDRC;
        case HAL_PORT_D: return &DDRD;
        default:
          // This is meant to be unreachable.  We covered all of the cases of
          // the enum.  However, C's not super safe so it's hard to have a lot
          // of confidence that it's _definitely_ unreachable.  Hang the
          // system rather than proceed from this point.  TODO Replace assert
          // with something that makes the hung-state externally visible.
          assert(0 && "Invalid port");
          __builtin_unreachable();
    }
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

int8_t hal_pin_cmp(hal_pin_t *left, hal_pin_t *right) {
  if (left->port < right->port) {
    return -1;
  } else if (left->port == right->port) {
    if (left->bit < right->bit) {
      return -1;
    } else if (left->bit == right->bit) {
      return 0;
    } else {
      return 1;
    }
  } else {
    return 1;
  }
}

void hal_gpio_set_output(hal_pin_t *pin) {
    volatile uint8_t *ddr = get_ddr(pin->port);
    uint8_t mask = 1 << pin->bit;
    *ddr |= mask;
}

void hal_gpio_set_input(hal_pin_t *pin) {
    volatile uint8_t *ddr = get_ddr(pin->port);
    uint8_t mask = 1 << pin->bit;
    *ddr &= ~mask;
}

void hal_gpio_set(hal_pin_t *pin, uint8_t state) {
    volatile uint8_t *ddr = get_port(pin->port);
    uint8_t mask = 1 << pin->bit;
    if (state) {
        *ddr |= mask;
    } else {
        *ddr &= ~mask;
    }
}
