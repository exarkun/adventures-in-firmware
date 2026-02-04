#include "hal/hal.h"

#include "app.h"
#include "board.h"

int main(void) {
  hal_init();

  static struct hal_pin_s led_pin = {
    .port = HAL_PORT_B,
    .bit = 1,
  };
  static struct hal_pin_s trigger_pin = {
    .port = HAL_PORT_B,
    .bit = 5,
  };
  static struct hal_pin_s echo_pin = {
    .port = HAL_PORT_B,
    .bit = 6,
  };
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

