#include "nrf24.h"

#include <avr/io.h>

nrf24_config_t *config;

void nrf24_init(nrf24_config_t *nrf24_config) {
  config = nrf24_config;
}

void SPI_Initializer(void) {
  hal_gpio_set_input(config->miso_pin);
  hal_gpio_set_output(config->mosi_pin);
  hal_gpio_set_output(config->sck_pin);
  hal_gpio_set_output(config->ss_pin);

  // I dunno.  See example app.
  SPCR = 0X51;
}

void delay_function(uint32_t duration_ms) {
  hal_delay_ms(duration_ms);
}

void pinout_Initializer(void) {
  hal_gpio_set_output(config->csn_pin);
  hal_gpio_set_output(config->ce_pin);

  hal_gpio_set(config->csn_pin, SPI_OFF);
  nrf24_CE(CE_ON); // was `HIGH` ???
}

void nrf24_SPI(uint8_t input) {
  hal_gpio_set(config->csn_pin, input == SPI_ON ? 0 : 1);
}

uint8_t SPI_send_command(uint8_t command) {
  // Eeek.  Maybe this isn't a library at all.
  SPDR = command;
  while ((SPSR & (1 << SPIF)) == 0) {}
  return SPDR;
}

void nrf24_CE(uint8_t input) {
  hal_gpio_set(config->ce_pin, input == CE_ON ? 1 : 0);
}
