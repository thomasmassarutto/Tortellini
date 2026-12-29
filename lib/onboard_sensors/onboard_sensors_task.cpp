#include "onboard_sensors_task.h"
#include "Arduino.h"
#include "HardwareSerial.h"
#include "esp32-hal.h"
#include "projdefs.h"
#include "freertos/idf_additions.h"
#include "messages.h"
#include <sys/_types.h>

#define RPM_HALL_PIN 4  // changeme
#define TPS_HALL_PIN 34 // 
#define EEV_FEEDBAK_PIN 40


volatile uint32_t lastPulse = 0;
volatile uint32_t pulseInterval = 0;

void IRAM_ATTR pulseISR() {
    uint32_t now = millis();

    if (lastPulse != 0) {
        uint32_t dt = now - lastPulse;

        // filtro segnali spuri
        if (dt < 2) return;
        pulseInterval = dt;
    }

    lastPulse = now;
}

void onboard_sensors_task(void *pvParameters) {

    unsigned long fast_t1= millis();
    unsigned long fast_dt=100;

    pinMode(RPM_HALL_PIN, INPUT);
    attachInterrupt(digitalPinToInterrupt(RPM_HALL_PIN), pulseISR, RISING);

    analogReadResolution(12);

    float rpm=0;
    int tps=0;
    int eev=0;
    
    while (true){
            // EngineDynamicsData
            if (millis() - fast_t1 >= fast_dt){
            
            uint32_t interval;
            uint32_t last;
        
            noInterrupts();
            interval = pulseInterval;
            last = lastPulse;
            interrupts();

            if (interval > 0) {
                rpm = 60000.0f / interval;
            }

            if (last == 0 || millis() - last > 200) {
                rpm = 0;
            }
            Serial.printf("rpm: %f\n", rpm);

            // tps
            int raw_tps_value = analogRead(TPS_HALL_PIN);
            tps= raw_tps_value; // #mapme

            // eev
            int raw_eev= analogRead(EEV_FEEDBAK_PIN);
            eev= raw_eev; // #mapmetoo

            fast_t1= millis();
        }



        vTaskDelay(pdMS_TO_TICKS(10));
    }
}