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