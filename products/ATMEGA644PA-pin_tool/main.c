#include <alloca.h>

#include "hal/hal.h"
#include "app.h"
#include "board.h"

int main(void) {
    hal_init();

    // Compute an array of every pin on every port.  I don't know whether all
    // of these exist or not.
    static struct hal_pin_s *pins[32];
    for (uint8_t port = HAL_PORT_A; port <= HAL_PORT_D; ++port) {
      for (uint8_t bit = 0; bit < 8; ++bit) {
        uint8_t index = port * 8 + bit;
        pins[index] = alloca(sizeof (struct hal_pin_s));
        pins[index]->port = port;
        pins[index]->bit = bit;
      }
    }
    
    // Supply the board-specific configuration.
    static pin_tool_config_t config = {
      .num_probe_pins = 32,
      .probe_pins = &pins[0],
    };

    app_init(&config);

    while (1) {
        app_loop();
    }

    return 0;
}
