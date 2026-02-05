#include "hal/hal.h"

#include "rcwl_1601.h"

#include "app.h"

void blink(uint8_t count, hal_pin_t *pin);

static distance_config_t *app_config;
static rcwl_config_t sensor_config;

void app_init(distance_config_t *config) {
    app_config = config;
    
    // Set up LED
    hal_gpio_set_output(config->led);
    
    // Initialize sensor
    sensor_config.trigger_pin = config->trigger;
    sensor_config.echo_pin = config->echo;
    rcwl_1601_init(&sensor_config);

    hal_delay_ms(100);
    blink(3, config->trigger);
}

void app_loop(void) {
    uint64_t duration_us;
    hal_pulse_result_t result = rcwl_1601_sample(&sensor_config, &duration_us);

    switch (result) {
    case HAL_PULSE_SUCCESS:
      // Distance measured proportional to the measurement.
      blink(duration_us / 1000, app_config->led);
      break;
    case HAL_PULSE_TIMEOUT:
      // Error - rapid blink
      blink(2, app_config->led);
      break;
    case HAL_PULSE_INVALID_PIN:
      // Another error, blink more
      blink(3, app_config->led);
      break;
    }
  
    hal_delay_ms(500);  // Wait between measurements
}

void blink(uint8_t count, hal_pin_t *pin) {
  for (uint8_t i = 0; i < count; ++i) {
    hal_gpio_set(pin, 1);
    hal_delay_ms(50);
    hal_gpio_set(pin, 0);
    hal_delay_ms(50);
  }
}
