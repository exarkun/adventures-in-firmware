#include "app/app.h"
#include "hal/hal.h"

void app_init(void) {
    // Nothing to initialize
}

void app_loop(void) {
    hal_led_set(1);      // LED on
    hal_delay_ms(100);
    hal_led_set(0);      // LED off
    hal_delay_ms(100);
}
