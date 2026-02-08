#ifndef NRF24_1601_H
#define NRF24_1601_H

#include <hal/hal.h>

#include "nrf24l01.h"

typedef struct {
  hal_pin_t *mosi_pin;
  hal_pin_t *miso_pin;
  hal_pin_t *sck_pin;
  hal_pin_t *ss_pin;

  hal_pin_t *csn_pin;
  hal_pin_t *ce_pin;
} nrf24_config_t;

void nrf24_init(nrf24_config_t *config);

#endif
