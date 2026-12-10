#pragma once

class Actuators {
public:
    void begin();
    void setMotorSpeed(int speed);
    void setServoAngle(int angle);
    void stop();
    void setLed(bool state);
};