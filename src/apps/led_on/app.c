#include "hal/hal.h"
#include "app.h"

void app_init(led_on_config_t *app_config) {
    // Let us produce output on the pin.
    hal_gpio_set_output(app_config->led_pin);

    // Turn it on
    hal_gpio_set(app_config->led_pin, 1);
}

void app_loop(void) {
    // Nothing - LED stays on
}
