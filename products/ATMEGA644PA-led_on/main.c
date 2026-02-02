#include "hal/hal.h"
#include "app.h"

int main(void) {
    hal_init();

    // Supply the board-specific configuration.
    static led_on_config_t config = {
        .led_pin = 1
    };

    app_init(&config);

    while (1) {
        app_loop();
    }

    return 0;
}
