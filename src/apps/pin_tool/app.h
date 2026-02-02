#ifndef APP_H
#define APP_H

#include <stdint.h>

typedef struct {
    uint8_t first_pin;
    uint8_t last_pin;
} pin_tool_config_t;

void app_init(pin_tool_config_t *config);
void app_loop(void);

#endif
