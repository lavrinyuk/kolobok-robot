#include <Arduino.h>
#include "hardware/actuators/Actuators.h"
#include "network/WebControl.h"
#include "hardware/sensors/Imu.h"
#include "config.h"

WebControl webControl;
Imu imu;
Actuators actuators;

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32: OK");
  actuators.setRgbLed(0, 255, 0);
  actuators.begin();
  imu.begin();
  webControl.begin(actuators, imu);
}

void loop() {
  imu.update();
}