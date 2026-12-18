#include "control/Pid.h"
#include "hardware/sensors/Imu.h"
#include "config.h"

Pid::Pid(float kp, float ki, float kd) {
    setGains(kp, ki, kd);
};

void Pid::setGains(float kp, float ki, float kd) {
    if (kp < 0) kp = 0; if (ki < 0) ki = 0; if (kd < 0) kd = 0;
    _kp = kp; _ki = ki; _kd = kd;
    reset();
};

float Pid::compute(float target, float current, float dt) {
    if (dt <= 0.0f) return 0.0f;
    float error = target - current;
    float derivative = (error - _prevError) / dt;
    _prevError = error;
    _integral += error * dt;
    return error * _kp + _integral * _ki + derivative * _kd;
};

void Pid::reset() {
    _integral = 0.0f;
    _prevError = 0.0f;
};