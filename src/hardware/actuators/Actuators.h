#pragma once

class Actuators {
public:
    void begin();
    void setMotorSpeed(int speed);
    void setServoAngle(int angle);
    void setRgbLed(int r, int g, int b);
    void stop();
};