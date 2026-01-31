#include "app/app.h"
#include "hal/hal.h"

// TODO Pin mappings are Core+ specific, need better factoring
// TODO PARAMETERS NOT GLOBALS!!
#define LED_PIN 1 // D5 - TODO get the full mapping


void app_init(void) {
    // Let us produce output on the pin.
    hal_gpio_set_output(LED_PIN);

    // Turn it on
    hal_gpio_set(LED_PIN, 1);
}

void app_loop(void) {
    // Nothing - LED stays on
}
