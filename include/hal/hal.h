#ifndef HAL_H
#define HAL_H

#include <stdint.h>

void hal_init(void);
void hal_delay_ms(uint32_t ms);
void hal_gpio_set(uint8_t state);  // 1 = LED on, 0 = LED off

#endif
