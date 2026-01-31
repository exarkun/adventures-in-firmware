#include "hal/hal.h"

typedef struct {
  uint8_t trigger_pin;
  uint8_t echo_pin;
} rcwl_config_t;

void rcwl_1601_init(rcwl_config_t config) {
  hal_gpio_set_output(config.trigger_pin);
  hal_gpio_set_input(config.echo_pin);
}

float rcwl_1601_sample(rcwl_config_t config) {
  hal_gpio_set(config.trigger_pin, 0);
  hal_delay_ms(2);
  hal_gpio_set(config.trigger_pin, 1);
  hal_delay_ms(10);
  hal_gpio_set(config.trigger_pin, 0);

  const duration = hal_gpio_measure_pulse(config.echo_pin);
  const distance = (duration / 2) / 29.1; // ???

  return distance;
}
