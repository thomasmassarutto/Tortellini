// data types definitions for inter-task messages
#include <cstdint>

// GPS

struct GpsData{
    uint64_t unixtime;
    double latitude;
    double longitude;
    double ground_speed;
    double course;
};

// Gyroscope and accelerometer
struct GyroData{
    uint64_t unixtime;
    float x_angle;
    float y_angle;
    float z_angle;
    float x_acceleration;
    float y_acceleration;
    float z_acceleration;
};

// Various analog sensors 
struct EngineDynamicsData {
    uint64_t unixtime;
    float RPM; // Engine rpm
    float TPS; // Throttle Position Sensor
    float EEV; // Electronic Exhaust Valve
    uint8_t validity_mask;
};

/*NOT USED FROM DOWN HERE*/
struct TemperatureData {
    uint64_t unixtime;
    float engine_block_temperature;
    float water_temperature;
    float exhaust_temperature;
    uint8_t validity_mask;
};

struct FrameData {
    uint64_t unixtime;
    float steering_angle;
    float front_suspension;
    float rear_suspension;
    uint8_t validity_mask;
};

struct BrakeSystemData {
    uint64_t unixtime;
    float front_brake_pressure;
    float rear_brake_pressure;
    uint8_t validity_mask;
};