#include <Arduino.h>
#include "sd_logger_task.h"
#include "esp32-hal.h"
#include "freertos/idf_additions.h"
#include "messages.h"
#include "projdefs.h"

#include "sd_logger_helping_functions.h"

#include <SPI.h>
#include <SD.h>
#include <sys/_types.h>

const char* folderPath = "/tortellini_logger";
const char* gpsFile    = "/tortellini_logger/gps.csv";
const char* gyroFile   = "/tortellini_logger/gyro.csv";

void logger_task(void *pvParameters) {

    bool is_sd_ready= false;
    unsigned long sd_last_retry=0;
    unsigned long last_flush = 0;

    File gpsLog;
    File gyroLog;

    LoggerTaskConfig *cfg = (LoggerTaskConfig *)pvParameters;
    Serial.printf("Logger task started! check_interval = %d ms\n", cfg->check_interval);


    GpsData gpsdata;
    GyroData gyrodata;

    while (true) {

    if (!is_sd_ready && (millis() - sd_last_retry >=2000 || sd_last_retry == 0) ){
        Serial.println("Trying to connect to missing SD ...");
        sd_last_retry = millis();
        //SD.end();

        if (SD.begin(cfg->sd_pin_cs, SPI, 4000000) && SD.cardType() != CARD_NONE && SD.totalBytes() > 0) {
                ensureDirectory(folderPath);
                gpsLog  = SD.open(gpsFile, FILE_APPEND);
                gyroLog = SD.open(gyroFile, FILE_APPEND);

                if (gpsLog && gyroLog) {
                    is_sd_ready = true;
                    Serial.println("SD Card mounted and CSV files open!");
                } else {
                    Serial.println("SD mounted, but failed to open CSV files (check FAT32)!");
                    if (gpsLog) gpsLog.close();
                    if (gyroLog) gyroLog.close();
                    //SD.end();
                }
            }
    }

    vTaskDelay(pdMS_TO_TICKS(cfg->check_interval));
    
    

    while (xQueueReceive(cfg->gps_queue, &gpsdata, 10) == pdTRUE) {
        if (is_sd_ready){

            char gps_entry[128];
            snprintf(
                gps_entry, sizeof(gps_entry), "%llu,%.2f,%.2f,%.8f,%.8f",
                (unsigned long long)gpsdata.unixtime,
                gpsdata.course,
                gpsdata.ground_speed,
                gpsdata.latitude,
                gpsdata.longitude
                );
        
            if (gpsLog.println(gps_entry) == 0) {
                Serial.println("Write error on gps.csv! Closing SD.");
                gpsLog.close();
                gyroLog.close();
                //SD.end();
                is_sd_ready = false;
            }
            
        }
    }

    while (xQueueReceive(cfg->gyro_queue, &gyrodata, 10) == pdTRUE) {
        if (is_sd_ready) {
        
            char gyro_entry[128];
            snprintf(
                gyro_entry, sizeof(gyro_entry), "%llu,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f",
                (unsigned long long)gyrodata.unixtime,
                gyrodata.x_acceleration,
                gyrodata.y_acceleration,
                gyrodata.z_acceleration,
                gyrodata.x_angle,
                gyrodata.y_angle,
                gyrodata.z_angle
                );
        
            if (gyroLog.println(gyro_entry) == 0) {
                Serial.println("Write error on gps.csv! Closing SD.");
                gpsLog.close();
                gyroLog.close();
                //SD.end();
                is_sd_ready = false;
            }
        }
    }

    if (is_sd_ready && (millis() - last_flush >= 1000)) {
        last_flush = millis();

        // 1. Close both files to commit FAT32 file size & data to flash
        gpsLog.close();
        gyroLog.close();

        // 2. Re-open immediately: if the SD card was removed or failed, SD.open returns false!
        gpsLog  = SD.open(gpsFile, FILE_APPEND);
        gyroLog = SD.open(gyroFile, FILE_APPEND);
        Serial.println("Flushing SD...");
        gpsLog.flush();
        gyroLog.flush();
        Serial.println("Flush done!");
    }
    
}
  
}
