#ifndef RCWL_1601_H
#define RCWL_1601_H

#include <stdint.h>
#include "hal/hal.h"

typedef struct {
    hal_pin_t *trigger_pin;
    hal_pin_t *echo_pin;
} rcwl_config_t;

void rcwl_1601_init(rcwl_config_t *config);

hal_pulse_result_t rcwl_1601_sample(rcwl_config_t *config, uint64_t *out_duration_us);

#endif
