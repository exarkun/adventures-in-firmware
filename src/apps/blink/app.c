#include "app/app.h"
#include "hal/hal.h"

// TODO Pin mappings are Core+ specific, need better factoring
// TODO PARAMETERS NOT GLOBALS!!
#define LED_PIN 1 // D5 - TODO get the full mapping

void app_init(void) {
    hal_gpio_set_output(LED_PIN);
}

void app_loop(void) {
    hal_gpio_set(LED_PIN, 1);      // LED on
    hal_delay_ms(100);
    hal_gpio_set(LED_PIN, 0);      // LED off
    hal_delay_ms(100);
}
