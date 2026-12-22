#ifndef GPS_TASK
#define GPS_TASK

#include "freertos/idf_additions.h"
#include <cstdint>

struct GpsTaskConfig {
  QueueHandle_t queue;
  uint8_t esp_tx_pin; // connect to gps rx pin
  uint8_t esp_rx_pin; // connect to gps tx pin
};

void gps_task(void *pvParameters);

void syncSystemTimeFromGPS();

#endif