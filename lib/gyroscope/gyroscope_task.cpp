#include "gyroscope_task.h"
#include "esp32-hal.h"
#include <Arduino.h>
#include <Wire.h>
#include <MPU6050_light.h>
#include <sys/_types.h>
#include "freertos/idf_additions.h"
#include "messages.h"

static MPU6050 mpu(Wire);

void gyroscope_task(void *pvParameters) {

  GyroscopeTaskConfig *cfg = (GyroscopeTaskConfig *)pvParameters;

  unsigned long t1= millis();
  unsigned long dt=100;

  byte status = mpu.begin();
  while (status != 0) {
    Serial.println("MPU6050 not found ... ");
    vTaskDelay(pdMS_TO_TICKS(1000));
    status = mpu.begin();
  }

  Serial.println("MPU6050 calibration ...");
  vTaskDelay(pdMS_TO_TICKS(5000));
  mpu.calcOffsets();
  Serial.println("Calibration ended");


  while (true) {

    if (millis()- t1 > dt) {
      t1= millis();

      mpu.update();
      struct timeval tv;
      gettimeofday(&tv, nullptr);
      uint64_t unixMs = (uint64_t)tv.tv_sec * 1000ULL + (tv.tv_usec / 1000ULL);

      GyroData gyro_data{
        unixMs,
        mpu.getAngleX(), // roll [deg]
        mpu.getAngleY(), // pitch [deg]
        mpu.getAngleZ(), // yaw [deg]
        mpu.getAccX(), // acc [g]
        mpu.getAccY(), // acc [g]
        mpu.getAccZ(), // acc [g]
      };


      if (xQueueSend(cfg->queue, &gyro_data, 0) != pdPASS) {
        Serial.printf("Warning: Gyro queue full, dropped item!\n");
      }

      // get the values
      //float angleX = mpu.getAngleX(); // Roll [°]
      //float angleY = mpu.getAngleY(); // Pitch [°]
      //float angleZ = mpu.getAngleZ(); // Yaw [°]
      //
      //float accX = mpu.getAccX();     // Accelerazione X [g]
      //float accY = mpu.getAccY();     // Accelerazione Y [g]
      //float accZ = mpu.getAccZ();     // Accelerazione Z [g]
      //
      //Serial.printf("TIME   [ms]-> %llu\n", unixMs);
      //Serial.printf("ANGOLI [°] -> X: %.1f | Y: %.1f | Z: %.1f\n", angleX, angleY, angleZ);
      //Serial.printf("ACCEL  [g] -> X: %.2f | Y: %.2f | Z: %.2f\n", accX, accY, accZ);
      //Serial.println("--------------------------------------------------");
    }

    vTaskDelay(pdMS_TO_TICKS(10));
  }
}
