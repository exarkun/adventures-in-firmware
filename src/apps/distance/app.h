#ifndef APP_H
#define APP_H

typedef struct {
  hal_pin_t *led;
  hal_pin_t *trigger;
  hal_pin_t *echo;
} distance_config_t;

void app_init(distance_config_t *app_config);
void app_loop(void);

#endif
