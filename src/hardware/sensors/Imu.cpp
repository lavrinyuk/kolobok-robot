#include <MPU6050_light.h>
#include "Imu.h"
#include "config.h"

Imu::Imu() : mpu(Wire) {}

void Imu::begin() {
    Wire.begin(I2C_SDA, I2C_SCL);
    byte status = mpu.begin();
    Serial.print(F("IMU Status: ")); Serial.println(status);
    mpu.calcOffsets(true, false);
    MPU6050 mpu(Wire);
    
    if (status == 0) {
        delay(1000);
        mpu.calcOffsets(true, false);
    }
}

void Imu::update() {
    return mpu.update();
}

float Imu::getAngleX() {
    return mpu.getAngleX();
}

float Imu::getAngleY() {
    return mpu.getAngleY();
}

float Imu::getTemp() {
    return mpu.getTemp();
}