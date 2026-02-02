#include "app.h"
#include "hal/hal.h"

void map_pins(pin_tool_config_t *config, void (*action)(hal_pin_t*));
void map_pins1(pin_tool_config_t *config, void (*action)(hal_pin_t*, void*), void *userdata);

void diagnostic(pin_tool_config_t *config, uint8_t blink_number);

void turn_on(hal_pin_t *pin);
void turn_off(hal_pin_t *pin);
void conditional_turn_on(hal_pin_t *pin, void *blink_up_to);

static pin_tool_config_t *app_config;

void app_init(pin_tool_config_t *config) {
  app_config = config;

  // Let us produce output on all the probe pins.
  map_pins(app_config, hal_gpio_set_output);
}

void app_loop(void) {
  map_pins(app_config, turn_on);
  hal_delay_ms(500);
  map_pins(app_config, turn_off);
  hal_delay_ms(500);

  uint8_t max_blinks = app_config->num_probe_pins;

  for (uint8_t blink_number = 0; blink_number < max_blinks; ++blink_number) {
    diagnostic(app_config, blink_number);
  }

  hal_delay_ms(1000);
}

void diagnostic(pin_tool_config_t *config, uint8_t blink_number) {
  map_pins1(config, conditional_turn_on, config->probe_pins[blink_number]);
  hal_delay_ms(100);
  map_pins(config, turn_off);
  hal_delay_ms(100);
}

void map_pins(pin_tool_config_t *config, void (*action)(hal_pin_t *)) {
  for (uint8_t pin_number = 0; pin_number < config->num_probe_pins; ++pin_number) {
    action(config->probe_pins[pin_number]);
  }
}

void map_pins1(pin_tool_config_t *config, void (*action)(hal_pin_t *, void*), void *userdata) {
  for (uint8_t pin_number = 0; pin_number < config->num_probe_pins; ++pin_number) {
    action(config->probe_pins[pin_number], userdata);
  }
}

void turn_on(hal_pin_t *pin) {
  hal_gpio_set(pin, 1);
}

void turn_off(hal_pin_t *pin) {
  hal_gpio_set(pin, 0);
}

void conditional_turn_on(hal_pin_t *pin, void *blink_up_to) {
  if (hal_pin_cmp(pin, (hal_pin_t*)blink_up_to) >= 0) {
    turn_on(pin);
  }
}
