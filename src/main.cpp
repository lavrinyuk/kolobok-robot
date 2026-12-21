#include <Arduino.h>
#include <ElegantOTA.h>
#include "hardware/actuators/Actuators.h"
#include "network/WebControl.h"
#include "hardware/sensors/Imu.h"
#include "control/Pid.h"
#include "control/MotionController.h"
#include "config.h"

WebControl webControl;
Imu imu;
Actuators actuators;
Pid pidX(PID_X_KP, PID_X_KI, PID_X_KD);
Pid pidY(PID_Y_KP, PID_Y_KI, PID_Y_KD);
MotionController motionContoller;
unsigned long lastControlTime = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32: OK");
  actuators.setRgbLed(0, 0, 255);

  actuators.begin();
  imu.begin();
  webControl.begin(actuators, motionContoller, imu, pidY);

  lastControlTime = micros();
}

void loop() {
  imu.update();
  unsigned long now = micros();

  if (now - lastControlTime >= LOOP_PERIOD_US) {
    float dt = (now - lastControlTime) / 1000000.0f;
    lastControlTime = now;
    motionContoller.update(imu.getAngleX(), imu.getAngleY(), dt, pidX, pidY, actuators);    
  }

  ElegantOTA.loop();
}