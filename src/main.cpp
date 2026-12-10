#include <Arduino.h>
#include "hardware/Actuators.h"
#include "network/WebControl.h"
#include "config.h"

Actuators actuators;
WebControl webControl(actuators);

void setup() {
  Serial.begin(115200);
  Serial.print("ESP32: OK");
  actuators.begin();
  webControl.begin();
}

void loop() {
  webControl.update();
}