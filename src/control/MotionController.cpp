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

void MotionController::update(float currentAngleX, float currentAngleY, float dt, Pid &pidX, Pid &pidY, Actuators &actuators) {
    _pidX = &pidX;
    _pidY = &pidY;
    _actuators = &actuators;

    if (_isStopped) {
        _actuators->setMotorSpeed(0);
        float correctionMotor = _pidY->compute(0.0f, currentAngleY, dt);
        int motorPower = (int)correctionMotor;
        actuators.setMotorSpeed(motorPower);
        // Serial.printf("Stopped=%d | AngleY=%.2f | CorrMotor=%.2f\n", _isStopped, currentAngleX, correctionMotor);

        float correctionAngle = _pidX->compute(0.0f, currentAngleX, dt);
        int servoAngle = SERVO_CENTER_ANGLE - (int)correctionAngle;
        actuators.setServoAngle(servoAngle);
        Serial.printf("AngleX=%.2f | Corr=%.2f | ServoCmd=%d\n", currentAngleX, correctionAngle, servoAngle);

    } else {
        _actuators->setMotorSpeed(_targetSpeed);
        _actuators->setServoAngle(_targetTurn);
    }
}