#pragma once

class Pid {
public:
    Pid(float kp, float ki, float kd);
    void setGains(float kp, float ki, float kd);
    float compute(float target, float current, float dt);
    void reset();
private:
    float _kp, _ki, _kd;
    float _integral = 0.0f;
    float _prevError = 0.0f;
};