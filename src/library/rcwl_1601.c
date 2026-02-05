#include "hal/hal.h"
#include "rcwl_1601.h"

void rcwl_1601_init(rcwl_config_t *config) {
  hal_gpio_set_output(config->trigger_pin);
  hal_gpio_set_input(config->echo_pin);
}

hal_pulse_result_t rcwl_1601_sample(rcwl_config_t *config, uint64_t *out_duration_us) {
  hal_gpio_set(config->trigger_pin, 0);
  hal_delay_ms(2);
  hal_gpio_set(config->trigger_pin, 1);
  hal_delay_ms(10);
  hal_gpio_set(config->trigger_pin, 0);

  // The maximum echo duration is around 25000µs, we'll set a timeout of twice
  // that which is still pretty short.
  return hal_gpio_measure_pulse(config->echo_pin, 1, 100000, out_duration_us);
}
