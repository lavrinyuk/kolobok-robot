#pragma once
#include <cstdint>

// Пины ESP32-S3
constexpr int MOTOR_IN1_PIN = 4;
constexpr int MOTOR_IN2_PIN = 5;
constexpr int SERVO_PIN = 14;
constexpr int LED_RGB_PIN = 48;
constexpr int I2C_SDA = 8;
constexpr int I2C_SCL = 9;

// Wi-Fi
constexpr const char* WIFI_SSID = "Kolobok";
constexpr const char* WIFI_PASS = "12345678";

// Управление
constexpr int SERVO_CENTER_ANGLE = 95;
constexpr int SERVO_MIN_ANGLE = 60;
constexpr int SERVO_MAX_ANGLE = 130;

constexpr float PID_X_KP = 0.3;
constexpr float PID_X_KI = 0.05;
constexpr float PID_X_KD = 0.03;

constexpr float PID_Y_KP = 1.2;
constexpr float PID_Y_KI = 0;
constexpr float PID_Y_KD = 0.2;

constexpr unsigned long LOOP_FREQ_HZ = 100;
constexpr unsigned long LOOP_PERIOD_US = 1000000 / LOOP_FREQ_HZ; // 10мс

// ШИМ
constexpr uint32_t MOTOR_PWM_FREQ = 1000;
constexpr uint8_t  MOTOR_PWM_RES  = 8;

constexpr uint32_t SERVO_PWM_FREQ = 50;
constexpr uint8_t  SERVO_PWM_RES  = 14;

constexpr uint32_t SERVO_MIN_US   = 500;
constexpr uint32_t SERVO_MAX_US   = 2400;

