#include "app/app.h"
#include "hal/hal.h"

// TODO Pin mappings are Core+ specific, need better factoring
// TODO PARAMETERS NOT GLOBALS!!
#define D5  1
#define D10 4
#define D11 5

#define LED_PIN     D5
#define TRIGGER_PIN D11
#define ECHO_PIN    D10

void app_init(void) {
    hal_gpio_set_output(LED_PIN);
    hal_
}

void app_loop(void) {
    hal_gpio_set(LED_PIN, 1);      // LED on
    hal_delay_ms(100);
    hal_gpio_set(LED_PIN, 0);      // LED off
    hal_delay_ms(100);
}
