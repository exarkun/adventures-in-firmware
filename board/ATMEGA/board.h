#ifndef BOARD_ATMEGA644PA_H
#define BOARD_ATMEGA644PA_H

#include <stdint.h>

typedef enum {
    HAL_PORT_A = 0,
    HAL_PORT_B = 1,
    HAL_PORT_C = 2,
    HAL_PORT_D = 3
} hal_port_t;

struct hal_pin_s {
    hal_port_t port;
    uint8_t bit;
};

#endif
