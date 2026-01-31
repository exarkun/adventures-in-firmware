#include "hal/hal.h"
#include <stdio.h>

uint8_t abstract_pin_to_digital_pin(uint8_t abstract_pin) {
  return abstract_pin;
}

void hal_init(void) {
  printf("HAL Initialised");
}

void hal_delay_ms(uint32_t ms) {
  printf("Sleeping for %d ms", ms);
}

void hal_gpio_set_output(uint8_t pin) {
  printf("GPIO %d set to output");
}


void hal_gpio_set(uint8_t pin, uint8_t state) {
  printf("GPIO %d set to %s", state ? "hi" : "lo");
}
