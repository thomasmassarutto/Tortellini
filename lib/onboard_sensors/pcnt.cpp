// https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/pcnt.html#pcnt-resource-allocation
/*
UNUSED OLD LOGIC!!!
*/

#include "hal/pcnt_types.h"
#include "onboard_sensors_task.h"

#include "driver/pulse_cnt.h"
#include <cstdint>

#define PCNT_HIGH_LIMIT 512 // 20k rpm sono circa 333 rps
#define PCNT_LOW_LIMIT -1


pcnt_unit_handle_t init_pcnt(uint8_t gpio_pin){

    pcnt_unit_config_t unit_config={
        .low_limit = PCNT_LOW_LIMIT,
        .high_limit = PCNT_HIGH_LIMIT,
    };

    pcnt_unit_handle_t pcnt_unit = NULL;
    ESP_ERROR_CHECK(
        pcnt_new_unit(
            &unit_config, 
            &pcnt_unit));

    pcnt_chan_config_t chan_config = {
        .edge_gpio_num = gpio_pin,
    };

    pcnt_channel_handle_t pcnt_chan = NULL;
    ESP_ERROR_CHECK(
        pcnt_new_channel(
        pcnt_unit, 
        &chan_config,
         &pcnt_chan));
    
    pcnt_glitch_filter_config_t filter_config = {
        .max_glitch_ns = 1000, // testme
    };
    ESP_ERROR_CHECK(pcnt_unit_set_glitch_filter(pcnt_unit, &filter_config));

    ESP_ERROR_CHECK(
        pcnt_channel_set_edge_action(pcnt_chan, 
        PCNT_CHANNEL_EDGE_ACTION_INCREASE, // fronte salita aggiunge
         PCNT_CHANNEL_EDGE_ACTION_HOLD)); // fronte discesa non fa nulla
    
    pcnt_unit_enable(pcnt_unit);
    pcnt_unit_clear_count(pcnt_unit);
    pcnt_unit_start(pcnt_unit);

    return pcnt_unit;
}

/*
{ 
...
    pcnt_unit_handle_t rpm_pcnt_handle = NULL;
    rpm_pcnt_handle= init_pcnt(RPM_HALL_PIN); // rpm pcnt
...
    //rpm
    int engine_impulses=-1;
    pcnt_unit_get_count(rpm_pcnt_handle, &engine_impulses);
    pcnt_unit_clear_count(rpm_pcnt_handle);
    rpm = (engine_impulses * 60000.0) / (delta_time * 1); // *1: 1 impulso a giro
    Serial.printf("rpm: %d\n", rpm);
...
}
*/