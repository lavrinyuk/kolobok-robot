#pragma once
#include <ESPAsyncWebServer.h>
#include "hardware/Actuators.h"

class WebControl {
private:
    Actuators& _actuators;
    AsyncWebServer _server;
    AsyncWebSocket _ws;
    
    void onWsEvent(AsyncWebSocket* server, AsyncWebSocketClient* client,
                   AwsEventType type, void* arg, uint8_t* data, size_t len);
public:
    WebControl(Actuators& _actuators);
    void begin();
    void update();
};