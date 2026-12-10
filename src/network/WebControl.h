#pragma once
#include <ESPAsyncWebServer.h>

class WebControl {
private:
    AsyncWebServer _server;
    AsyncWebSocket _ws;
public:
    WebControl();
    void begin();
};