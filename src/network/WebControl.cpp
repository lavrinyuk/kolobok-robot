#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <LittleFS.h>
#include <ElegantOTA.h>
#include "config.h"
#include "hardware/actuators/Actuators.h"
#include "hardware/sensors/Imu.h"
#include "control/Pid.h"
#include "control/MotionController.h"
#include "WebControl.h"

AsyncWebServer server(80);

void WebControl::begin(Actuators &actuators, MotionController &motionController, Imu &imu, Pid &pid)
{
    _actuators = &actuators;
    _motionController = &motionController;
    _imu = &imu;
    _pid = &pid;

    WiFi.softAP(WIFI_SSID, WIFI_PASS);
    WiFi.setSleep(false);
    LittleFS.begin(true);

    server.on("/getAllData", HTTP_GET, [this](AsyncWebServerRequest *request) {
        char buf[48];
        snprintf(buf, sizeof(buf), "%.1f,%.1f,%.1f", _imu->getAngleX(), _imu->getAngleY(), _imu->getTemp());
        request->send(200, "text/plain", buf);
    });

    // Управление мотором и серво
    server.on("/action", HTTP_GET, [this](AsyncWebServerRequest *request) {
        Serial.print("UpAction: ");
        if (request->hasParam("speed") && request->hasParam("turn")) {
            String speedValue = request->getParam("speed")->value();
            String turnValue = request->getParam("turn")->value();
            Serial.println("speed - " + speedValue + ", turn - " + turnValue);
            _motionController->setMove(speedValue.toInt(), turnValue.toInt());
            request->send(200, "text/plain", "OK");
        } else if (request->hasParam("sos")) {
            String sosState = request->getParam("sos")->value();
            Serial.println("SOS - " + sosState);
            if (sosState == "1") _actuators->setRgbLed(255, 0, 0);
            else _actuators->setRgbLed(0, 255, 0);
            request->send(200, "text/plain", "OK");
        } else request->send(400, "text/plain", "No state");
    });

    // Запись PID
    server.on("/setPid", HTTP_GET, [this](AsyncWebServerRequest *request) {
        Serial.print("UpSetPid: ");
        if (request->hasParam("kp") && request->hasParam("ki") && request->hasParam("kd") ) {
            String Kp = request->getParam("kp")->value();
            String Ki = request->getParam("ki")->value();
            String Kd =  request->getParam("kd")->value();

            Serial.println("Kp - " + Kp + ", Ki - " + Ki + ", Kd - " + Kd);
            _pid->setGains(Kp.toFloat(), Ki.toFloat(), Kd.toFloat());
            request->send(200, "text/plain", "OK");
        } else request->send(400, "text/plain", "No state");
    });

    server.serveStatic("/", LittleFS, "/").setDefaultFile("index.html");
    ElegantOTA.begin(&server);
    server.begin();
}