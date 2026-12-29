#include <Arduino.h>
#include <cstddef>
#include <Wire.h>
#include "HardwareSerial.h"
#include "freertos/idf_additions.h"
#include "messages.h"

#include "gps_task.h"
#include "gyroscope_task.h"
#include "sd_logger_task.h"
#include "onboard_sensors_task.h"

#include <SPI.h>


#define GPS_RX 16
#define GPS_TX 17

#define SDA_PIN 3
#define SCL_PIN 46

#define SD_PIN_CS   10

#define PIN_MOSI 11
#define PIN_CLK  12
#define PIN_MISO 13

GpsTaskConfig gps_task_config;
GyroscopeTaskConfig gyroscope_task_config;
LoggerTaskConfig logger_task_config;

void setup() {
  //serial
  Serial.begin(115200);
  delay(2000);
  Serial.println("Setup avviato!");
  //i2c
  Wire.begin(SDA_PIN, SCL_PIN);
  //spi
  pinMode(SD_PIN_CS, OUTPUT); 
  digitalWrite(SD_PIN_CS, HIGH);
  SPI.begin(PIN_CLK, PIN_MISO, PIN_MOSI);

  QueueHandle_t gps_data_queue = xQueueCreate(20, sizeof(GpsData));

  gps_task_config= {
    gps_data_queue,
    GPS_RX,
    GPS_TX,
  };
  
  xTaskCreate(
    gps_task, 
    "gps task", 
    4096,
    &gps_task_config, 
    1, 
    NULL
  );

  QueueHandle_t gyro_data_queue = xQueueCreate(50, sizeof(GyroData));

  gyroscope_task_config= {
    gyro_data_queue,
  };

  xTaskCreate(
    gyroscope_task, 
    "gy521 task", 
    4096,
    &gyroscope_task_config, 
    1, 
    NULL
  );

  logger_task_config={
    SD_PIN_CS,
    500,
    gps_data_queue,
    gyro_data_queue,
  };

  xTaskCreate(
    logger_task, 
    "logger task", 
    8192,
    &logger_task_config, 
    1, 
    NULL
  );

  xTaskCreate(
    onboard_sensors_task, 
    "onboard sensors task", 
    4096,
    NULL, 
    1, 
    NULL
  );


  Serial.println("End Of setup");
}

void loop() {

  vTaskDelay(pdMS_TO_TICKS(10));
}
