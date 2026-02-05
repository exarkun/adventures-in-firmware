#include "hal/hal.h"

#include "app.h"
#include "board.h"

int main(void) {
  hal_init();

  // Microduino Core+ pin D5
  static struct hal_pin_s led_pin     = { .port = HAL_PORT_B, .bit = 1 };

  // Microduino Core+ pin D9
  static struct hal_pin_s trigger_pin = { .port = HAL_PORT_D, .bit = 5 };

  // High-precision pulse measurement, required for a precise result, is only
  // available on PD6 (Microduino Core+ pin D8) on this board, so that's what
  // we must use for the echo pin.
  static struct hal_pin_s echo_pin    = { .port = HAL_PORT_D, .bit = 6 };

  static distance_config_t app_config = {
    .led = &led_pin,
    .trigger = &trigger_pin,
    .echo = &echo_pin,
  };
  
  app_init(&app_config);

  while (1) {
    app_loop();
  }

  return 0;
}
