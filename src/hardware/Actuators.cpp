#include <Arduino.h>
#include "config.h"
#include "Actuators.h"

void Actuators::begin() {
    ledcAttach(MOTOR_IN1_PIN, MOTOR_PWM_FREQ, MOTOR_PWM_RES);
    ledcAttach(MOTOR_IN2_PIN, MOTOR_PWM_FREQ, MOTOR_PWM_RES);
    ledcAttach(SERVO_PIN, SERVO_PWM_FREQ, SERVO_PWM_RES);
    stop();
    
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, HIGH);
}

void Actuators::setMotorSpeed(int speed) {
    speed = constrain(speed, -255, 255);
    if (speed > 0) {
        ledcWrite(MOTOR_IN1_PIN, abs(speed));
        ledcWrite(MOTOR_IN2_PIN, 0);
    } else if (speed < 0) {
        ledcWrite(MOTOR_IN1_PIN, 0);
        ledcWrite(MOTOR_IN2_PIN, abs(speed));
    } else {
        ledcWrite(MOTOR_IN1_PIN, 0);
        ledcWrite(MOTOR_IN2_PIN, 0);
    }
}

void Actuators::setServoAngle(int angle) {
    angle = constrain(angle, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);
    int us = map(angle, 0, 180,  SERVO_MIN_US, SERVO_MAX_US);
    uint32_t duty = (us * (1UL << SERVO_PWM_RES)) / 20000;
    ledcWrite(SERVO_PIN, duty);
}

void Actuators::stop() {
    setMotorSpeed(0);
    setServoAngle(SERVO_CENTER_ANGLE);
}

void Actuators::setLed(bool state) {
    if (state == true) {
        digitalWrite(LED_PIN, HIGH);
    } else {
        digitalWrite(LED_PIN, LOW);
    }
}