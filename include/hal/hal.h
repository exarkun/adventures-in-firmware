#ifndef HAL_H
#define HAL_H

#include <stdint.h>

void hal_init(void);
void hal_delay_ms(uint32_t ms);

typedef struct hal_pin_s hal_pin_t;

// Define a total ordering on pins.
int8_t hal_pin_cmp(hal_pin_t *left, hal_pin_t *right);

void hal_gpio_set(hal_pin_t *pin, uint8_t state);  // 1 = LED on, 0 = LED off
void hal_gpio_set_output(hal_pin_t *pin);
void hal_gpio_set_input(hal_pin_t *pin);

typedef enum {
  HAL_PULSE_SUCCESS = 0,
  HAL_PULSE_TIMEOUT = 1,
  HAL_PULSE_INVALID_PIN = 2,
} hal_pulse_result_t;

hal_pulse_result_t hal_gpio_measure_pulse(hal_pin_t *pin, uint8_t state, uint32_t timeout_us, uint64_t *out_duration_us);

#endif
