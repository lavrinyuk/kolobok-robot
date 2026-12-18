#pragma once
#include "control/MotionController.h"
#include "hardware/actuators/Actuators.h"
#include "hardware/sensors/Imu.h"
#include "control/Pid.h"

class WebControl {
public:
    void begin(Actuators& actuators, MotionController& motionController, Imu& imu, Pid& pid);
    void sendTelemetry(float angleX, float angleY, float temp);
    void update(Imu& imu);
private:
    Actuators* _actuators;
    MotionController* _motionController;
    Imu* _imu;
    Pid* _pid;
};