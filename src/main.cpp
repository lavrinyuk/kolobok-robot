#include <Arduino.h>
#include "hardware/Actuators.h"
#include "config.h"

Actuators actuators;

void setup() {
  Serial.begin(115200);
  Serial.print("ESP32: OK");
  actuators.begin();
}

void loop() {
  if (Serial.available() > 0) {
    int angle = Serial.parseInt();
    actuators.setServoAngle(angle);
    
    while (Serial.available() > 0) {
      Serial.read();
    }
  }
}