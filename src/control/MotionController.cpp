#include "control/MotionController.h"
#include "control/Pid.h"
#include "hardware/actuators/Actuators.h"
#include "config.h"
#include <Arduino.h>

void MotionController::setMove(int speed, int angle) {
    _targetSpeed = speed;
    _targetTurn = angle;
    bool shouldStop = (speed == 0 && angle == 90);
    if (shouldStop && !_isStopped) {
        if (_pidX) _pidX->reset();
    }
    _isStopped = shouldStop;
}

void MotionController::update(float currentAngleX, float dt, Pid &pidX, Actuators &actuators) {
    _pidX = &pidX;
    _actuators = &actuators;

    if (_isStopped) {
        _actuators->setMotorSpeed(0);
        float correction = _pidX->compute(0.0f, currentAngleX, dt);
        int servoAngle = SERVO_CENTER_ANGLE + (int)correction;
        actuators.setServoAngle(servoAngle);
        Serial.printf("Stopped=%d | AngleX=%.2f | Corr=%.2f\n", _isStopped, currentAngleX, correction);
    } else {
        _actuators->setMotorSpeed(_targetSpeed);
        _actuators->setServoAngle(_targetTurn);
    }
}