#include "hal/hal.h"
#include "app.h"

static blink_config_t *app_config;

void app_init(blink_config_t *config) {
    app_config = config;
    hal_gpio_set_output(app_config->led_pin);
}

void app_loop(void) {
    hal_gpio_set(app_config->led_pin, 1);  // LED on
    hal_delay_ms(500);
    hal_gpio_set(app_config->led_pin, 0);  // LED off
    hal_delay_ms(500);
}
