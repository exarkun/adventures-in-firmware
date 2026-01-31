#include "app/app.h"
#include "hal/hal.h"

void app_init(void) {
  for (uint8_t pin = 0; pin < 25; ++pin) {
    // Let us produce output on the pin.
    hal_gpio_set_output(pin);
  }
}

void app_loop(void) {
  for (uint8_t pin = 0; pin < 25; ++pin) {
    hal_gpio_set(pin, 1);
  }
  hal_delay_ms(500);
  for (uint8_t pin = 0; pin < 25; ++pin) {
    hal_gpio_set(pin, 0);
  }
  hal_delay_ms(500);

  for (uint8_t blink_number = 0; blink_number < 25; ++blink_number) {
    for (uint8_t pin = 0; pin < 25; ++pin) {
      if (pin > blink_number) {
        hal_gpio_set(pin, 1);
      }
    }
    hal_delay_ms(100);
    for (uint8_t pin = 0; pin < 25; ++pin) {
      hal_gpio_set(pin, 0);
    }
    hal_delay_ms(100);
  }
  hal_delay_ms(1000);
}
