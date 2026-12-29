#ifndef ONBOARD_SENSORS_TASK
#define ONBOARD_SENSORS_TASK
#include "driver/pulse_cnt.h"

#include <cstdint>

void onboard_sensors_task(void *pvParameters);

// pcnt_unit_handle_t init_pcnt(uint8_t gpio_pin); UNUSED

#endif