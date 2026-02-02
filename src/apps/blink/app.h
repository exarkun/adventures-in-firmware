#ifndef APP_H
#define APP_H

#include <stdint.h>

typedef struct {
    hal_pin_t *led_pin;
} blink_config_t;

void app_init(blink_config_t *config);
void app_loop(void);

#endif
