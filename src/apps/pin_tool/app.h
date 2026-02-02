#ifndef APP_H
#define APP_H

#include <stdint.h>

#include "hal/hal.h"

typedef struct {
    uint8_t num_probe_pins;
    hal_pin_t **probe_pins;
} pin_tool_config_t;

void app_init(pin_tool_config_t *config);
void app_loop(void);

#endif
