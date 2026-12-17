#pragma once
#include <MPU6050_light.h>

class Imu {
public:
    Imu();
    void begin();
    void update();
    float getAngleX();
    float getAngleY();
    float getTemp();
private:
    MPU6050 mpu;
};