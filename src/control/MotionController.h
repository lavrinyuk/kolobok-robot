#pragma once
#include "control/Pid.h"
#include "hardware/actuators/Actuators.h"

class MotionController {
public:
    void setMove(int speed, int ange);
    void update(float currentAngleX, float dt, Pid &pidX, Actuators &actuators);
private:
    int _targetSpeed, _targetTurn;
    bool _isStopped = true;
    Pid* _pidX;
    Actuators* _actuators;
};