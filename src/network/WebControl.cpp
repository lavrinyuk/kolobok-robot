#include <Arduino.h>
#include <ArduinoJson.h>
#include <LittleFS.h>
#include <WiFi.h>
#include "config.h"
#include "WebControl.h"

WebControl::WebControl(Actuators& actuators)
    : _actuators(actuators), _server(80), _ws("/ws") {}

void WebControl::begin() {
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    LittleFS.begin(true);

    WiFi.softAP(WIFI_SSID, WIFI_PASS);
    WiFi.setTxPower(WIFI_POWER_11dBm);

    _ws.onEvent([this](AsyncWebSocket* server, AsyncWebSocketClient* client,
                       AwsEventType type, void* arg, uint8_t* data, size_t len) {
        onWsEvent(server, client, type, arg, data, len);
    });

    _server.addHandler(&_ws);
    _server.serveStatic("/", LittleFS, "/web").setDefaultFile("index.html");
    _server.begin();
}

void WebControl::update() {
    _ws.cleanupClients();
}

void WebControl::onWsEvent(AsyncWebSocket* server, AsyncWebSocketClient* client,
                           AwsEventType type, void* arg, uint8_t* data, size_t len) {
    if (type == WS_EVT_DISCONNECT) {
        _actuators.stop();
        return;
    }

    if (type == WS_EVT_DATA) {
        AwsFrameInfo* info = (AwsFrameInfo*)arg;
        if (!info->final || info->index != 0 || info->len != len || info->opcode != WS_TEXT) {
            return;
        }

        JsonDocument doc;
        if (deserializeJson(doc, data, len)) return;

        const char* cmd = doc["cmd"];
        if (!cmd) return;

        if (strcmp(cmd, "drive") == 0) {
            if (doc["m"].is<int>()) _actuators.setMotorSpeed(doc["m"]);
            if (doc["s"].is<int>()) _actuators.setServoAngle(doc["s"]);
        } else if (strcmp(cmd, "led") == 0) {
            bool state = doc["state"] | false;
            digitalWrite(LED_PIN, state ? HIGH : LOW);
        } else if (strcmp(cmd, "stop") == 0) {
            _actuators.stop();
        }
    }
}