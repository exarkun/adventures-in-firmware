#include "hal/hal.h"

#include "board.h"
#include "app.h"

int main(void) {
    hal_init();

    // Supply the board-specific configuration.
    static struct hal_pin_s led = {
        .port = HAL_PORT_B,
        .bit = 1
    };
    static blink_config_t config = {
        .led_pin = &led
    };

    app_init(&config);

    while (1) {
        app_loop();
    }

    return 0;
}
