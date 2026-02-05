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

hal_pulse_result_t hal_gpio_measure_pulse(
    hal_pin_t *pin,
    uint8_t state,
    uint32_t timeout_us,
    uint64_t *out_duration_us
) {
    // Check pin is PD6 (Port D, bit 6)
    if (pin->port != HAL_PORT_D || pin->bit != 6) {
        return HAL_PULSE_INVALID_PIN;
    }

    // Configure Timer1 for input capture
    // Prescaler /8 = 0.5µs per tick at 16MHz
    TCCR1A = 0;  // Normal mode
    TCCR1B = (1 << CS11);  // Prescaler /8, no noise canceler
    TCNT1 = 0;   // Reset counter

    // Set edge detection based on desired state
    // If state==1, we want to measure high pulse: rising edge first
    // If state==0, we want to measure low pulse: falling edge first
    if (state) {
        TCCR1B |= (1 << ICES1);  // Rising edge
    } else {
        TCCR1B &= ~(1 << ICES1); // Falling edge
    }

    // Clear any pending capture flag
    TIFR1 = (1 << ICF1);

    // Wait for first edge (pulse starts) with timeout
    uint32_t timeout_ticks = timeout_us * 2;  // Convert µs to ticks (0.5µs per tick)
    uint32_t start_time = TCNT1;

    while (!(TIFR1 & (1 << ICF1))) {
        if ((uint32_t)(TCNT1 - start_time) > timeout_ticks) {
            return HAL_PULSE_TIMEOUT;
        }
    }

    // First edge detected - record start time
    uint16_t pulse_start = ICR1;
    TIFR1 = (1 << ICF1);  // Clear flag

    // Switch edge detection for end of pulse
    if (state) {
        TCCR1B &= ~(1 << ICES1);  // Now detect falling edge
    } else {
        TCCR1B |= (1 << ICES1);   // Now detect rising edge
    }

    // Wait for second edge (pulse ends) with timeout
    start_time = TCNT1;

    while (!(TIFR1 & (1 << ICF1))) {
        if ((uint32_t)(TCNT1 - start_time) > timeout_ticks) {
            return HAL_PULSE_TIMEOUT;
        }
    }

    // Second edge detected - record end time
    uint16_t pulse_end = ICR1;

    // Calculate duration in timer ticks
    uint16_t duration_ticks = pulse_end - pulse_start;

    // Convert to microseconds (each tick is 0.5µs)
    *out_duration_us = (uint64_t)duration_ticks / 2;

    return HAL_PULSE_SUCCESS;
}
