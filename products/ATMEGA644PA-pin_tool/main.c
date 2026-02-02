#include "hal/hal.h"
#include "app.h"

int main(void) {
    hal_init();

    // Supply the board-specific configuration.
    static pin_tool_config_t config = {
      .first_pin = 0,
      .last_pin = 25
    };

    app_init(&config);

    while (1) {
        app_loop();
    }

    return 0;
}
