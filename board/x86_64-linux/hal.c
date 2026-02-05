#include <stdio.h>

#include "hal/hal.h"

#include "board.h"

void hal_init(void) {
  printf("HAL Initialised\n");
}

void hal_delay_ms(uint32_t ms) {
  printf("Sleeping for %d ms\n", ms);
}

int8_t hal_pin_cmp(hal_pin_t *left, hal_pin_t *right) {
  if (left->number < right->number) {
    return -1;
  } else if (left->number == right->number) {
    return 0;
  } else {
    return 1;
  }
}

void hal_gpio_set_output(hal_pin_t *pin) {
  printf("GPIO %d set to output\n", pin->number);
}

void hal_gpio_set_input(hal_pin_t *pin) {
  printf("GPIO %d set to input\n", pin->number);
}

void hal_gpio_set(hal_pin_t *pin, uint8_t state) {
  printf("GPIO %d set to %s\n", pin->number, state ? "hi" : "lo");
}

hal_pulse_result_t hal_gpio_measure_pulse(
    hal_pin_t *pin,
    uint8_t state,
    uint32_t timeout_us,
    uint64_t *out_duration_us
) {
  printf("Measuring pulse duration on %d\n", pin->number);
  *out_duration_us = 42000;
  return HAL_PULSE_SUCCESS;
}
