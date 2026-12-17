#pragma onca
#include "hardware/actuators/Actuators.h"
#include "hardware/sensors/Imu.h"

class WebControl {
public:
    void begin(Actuators& actuators, Imu& imu);
    void sendTelemetry(float angleX, float angleY, float temp);
    void update(Imu& imu);
private:
    Actuators* _actuators;
    Imu* _imu;
};