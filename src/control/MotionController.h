#pragma once
#include "control/Pid.h"
#include "hardware/actuators/Actuators.h"

class MotionController {
public:
    void setMove(int speed, int ange);
    void update(float currentAngleX, float currentAngleY, float dt, Pid &pidX, Pid &pidY, Actuators &actuators);
private:
    int _targetSpeed, _targetTurn;
    bool _isStopped = true;
    Pid* _pidX;
    Pid* _pidY;
    Actuators* _actuators;
};