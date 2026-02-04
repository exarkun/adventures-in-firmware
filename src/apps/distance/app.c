#include "hal/hal.h"

#include "app.h"

static distance_config_t *app_config;

void app_init(distance_config_t *config) {
    app_config = config;

    hal_gpio_set_output(config->led);
    hal_gpio_set_output(config->trigger);
    hal_gpio_set_input(config->echo);
}

void app_loop(void) {
    hal_gpio_set(app_config->led, 1);
    hal_delay_ms(100);
    hal_gpio_set(app_config->led, 0);
    hal_delay_ms(100);
}
