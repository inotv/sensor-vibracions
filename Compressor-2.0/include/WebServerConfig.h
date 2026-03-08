#pragma once 
#include "ESPAsyncWebServer.h"
#include "Memory.h"
#include "SPIFFS.h"

class WebServerConfig {
public:
    WebServerConfig(Memory* memory);
private:
    Memory* mem;
    void updateConfig(AsyncWebServerRequest *request);
    void configWebServer();
    AsyncWebServer server;

};