#include "app.h"
#include "hal/hal.h"

void map_pins(pin_tool_config_t *config, void (*action)(uint8_t));
void map_pins1(pin_tool_config_t *config, void (*action)(uint8_t, void*), void *userdata);
void turn_on(uint8_t pin);
void turn_off(uint8_t pin);
void conditional_turn_on(uint8_t pin, void *blink_number);
void diagnostic(uint8_t blink_number);

static pin_tool_config_t *app_config;

void app_init(pin_tool_config_t *config) {
  app_config = config;

  // Let us produce output on all the pins.
  map_pins(app_config, hal_gpio_set_output);
}

void app_loop(void) {
  map_pins(app_config, turn_on);
  hal_delay_ms(500);
  map_pins(app_config, turn_off);
  hal_delay_ms(500);

  map_pins(app_config, diagnostic);
  hal_delay_ms(1000);
}

void diagnostic(uint8_t blink_number) {
  map_pins1(app_config, conditional_turn_on, &blink_number);
  hal_delay_ms(100);
  map_pins(app_config, turn_off);
  hal_delay_ms(100);
}

void map_pins(pin_tool_config_t *config, void (*action)(uint8_t)) {
  for (uint8_t pin = config->first_pin; pin < config->last_pin; ++pin) {
    action(pin);
  }
}

void map_pins1(pin_tool_config_t *config, void (*action)(uint8_t, void*), void *userdata) {
  for (uint8_t pin = config->first_pin; pin < config->last_pin; ++pin) {
    action(pin, userdata);
  }
}

void turn_on(uint8_t pin) {
  hal_gpio_set(pin, 1);
}

void turn_off(uint8_t pin) {
  hal_gpio_set(pin, 0);
}

void conditional_turn_on(uint8_t pin, void *blink_number) {
  if (pin > *(uint8_t*)blink_number) {
    turn_on(pin);
  }
}
