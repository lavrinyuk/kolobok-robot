#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include <ArduinoJson.h>
#include <LittleFS.h>
#include <WiFi.h>
#include "config.h"
#include "WebControl.h"
WebControl::WebControl() : _server(80), _ws("/ws") {}

void WebControl::begin() {
    LittleFS.begin(true);
    WiFi.softAP(WIFI_SSID, WIFI_PASS);
    _server.serveStatic("/", LittleFS, "/web").setDefaultFile("index.html");
    _server.begin();
}