#ifndef SD_LOGGER_TASK
#define SD_LOGGER_TASK

#include "freertos/idf_additions.h"

void logger_task(void *pvParameters);

struct LoggerTaskConfig {

    int sd_pin_cs;

    int check_interval;
    QueueHandle_t gps_queue;
    QueueHandle_t gyro_queue;

};



#endif