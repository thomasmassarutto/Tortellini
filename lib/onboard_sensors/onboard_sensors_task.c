#include "onboard_sensors_task.h"
#include "projdefs.h"
#include "freertos/idf_additions.h"
#include "messages.h"


void onboard_sensors_task(void *pvParameters) {

    while (true){
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}