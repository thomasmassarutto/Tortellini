#include <TinyGPS++.h>
#include <ctime>
#include "gps_task.h"
#include "HardwareSerial.h"
#include "messages.h"

TinyGPSPlus gps;

// gps date and time sync
void syncSystemTimeFromGPS(){

  struct tm t = {0, 0,0,0,0,0, 0,0,0};

  t.tm_year = gps.date.year() - 1900;
  t.tm_mon  = gps.date.month() - 1;
  t.tm_mday = gps.date.day();
  t.tm_hour = gps.time.hour();
  t.tm_min  = gps.time.minute();
  t.tm_sec  = gps.time.second();

  time_t epochSec = mktime(&t);

  // data must be after 1-1-2026  
  if (epochSec > 1767225600) {
    struct timeval tv;
    tv.tv_sec  = epochSec;
    tv.tv_usec = gps.time.centisecond() * 10000; // cent -> millis
    settimeofday(&tv, nullptr);
  }

}

void gps_task(void *pvParameters){

  // Forza UTC per calcolare lo Unix epoch corretto
  setenv("TZ", "UTC0", 1);
  tzset();

  GpsTaskConfig *cfg = (GpsTaskConfig *)pvParameters;

  // baud rate di default (9600)
  Serial.println("Avvio seriale 2...\n");
  Serial2.begin(9600, SERIAL_8N1, cfg->esp_rx_pin, cfg->esp_tx_pin);
  delay(500);

  // GPS a 115200 
  Serial.println("gps 115200 baud...\n");
  Serial2.print("$PCAS01,5*19\r\n");
  Serial2.flush();
  delay(200);
  Serial.println("Seriale a 115200 bps\n");
  Serial2.updateBaudRate(115200);
  delay(200);

  // Solo RMC 
  Serial.println("Solo rmc\n");
  Serial2.print("$PCAS03,0,0,0,0,1,0,0,0,0,0,,,0,0*03\r\n");
  Serial2.flush();
  delay(200);

  // 5 hz di aggiornamento
  Serial.println("5 hz\n");
  Serial2.print("$PCAS02,200*1D\r\n");
  Serial2.flush();
  delay(200);

  Serial.println("ATGM336H CONFIG END");

  uint32_t lastTimeSyncMs = 0;
  bool timeSynced = false;

  while (true){
    while (Serial2.available() > 0) {
    char c = Serial2.read();
    gps.encode(c);
  }

  // internal clock syncs with gps
  if (gps.location.isValid() && gps.date.isValid() && gps.time.isValid()) {
    if (!timeSynced || (millis() - lastTimeSyncMs >= 60000)) { // sync every 60 sec
      syncSystemTimeFromGPS();
      lastTimeSyncMs = millis();
      timeSynced = true;
    }
  }

  struct timeval tv;
  gettimeofday(&tv, nullptr);
  uint64_t unixMs = (uint64_t)tv.tv_sec * 1000ULL + (tv.tv_usec / 1000ULL);

  if (gps.location.isUpdated()) {

    GpsData gps_data{
      unixMs, 
      gps.location.lat(), 
      gps.location.lng(), 
      gps.speed.kmph(), 
      gps.course.deg()
    };

    if (xQueueSend(cfg->queue, &gps_data, 0) != pdPASS) {
      Serial.printf("Warning: GPS queue full, dropped item!\n");
    }
    
    //Serial.print("Lat: ");
    //Serial.print(gps.location.lat(), 6);
    //Serial.print(" | Lon: ");
    //Serial.print(gps.location.lng(), 6);
    //Serial.print(" | Velocita (km/h): ");
    //Serial.print(gps.speed.kmph());
    //Serial.print(" | Rotta (gradi): ");
    //Serial.print(gps.course.deg());
    //Serial.print(" | Orario unixtime ");
    //Serial.println(unixMs);
  }

  vTaskDelay(pdMS_TO_TICKS(10));
  }
}
