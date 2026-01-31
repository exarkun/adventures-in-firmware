#include "app/app.h"
#include "hal/hal.h"

void app_init(void) {
    hal_gpio_set(1);  // Turn LED on
}

void app_loop(void) {
    // Nothing - LED stays on
}
