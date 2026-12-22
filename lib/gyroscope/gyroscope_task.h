#ifndef GYROSCOPE_TASK
#define GYROSCOPE_TASK

#include "freertos/idf_additions.h"

struct GyroscopeTaskConfig {
    QueueHandle_t queue;
};

void gyroscope_task(void *pvParameters);

#endif