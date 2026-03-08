#include "WebServerConfig.h"

WebServerConfig::WebServerConfig(Memory* memory) : 
    mem(memory),
    server(80)
{
    SPIFFS.begin();
    configWebServer();
}


void WebServerConfig::updateConfig(AsyncWebServerRequest *request) {
    String newSSID, newPSK;
    Serial.print("Hemos llegado");

    newSSID = request->getParam("SSID", true)->value();
    newPSK = request->getParam("PSK", true)->value();

    Serial.print("New SSID: ");
    Serial.print(newSSID);
    Serial.print(" New PSK: ");
    Serial.println(newPSK);

    mem->saveWifi(newSSID, newPSK);
}

void WebServerConfig::configWebServer() {
    server.serveStatic("/config", SPIFFS, "/").setDefaultFile("config.html");

    server.serveStatic("/", SPIFFS, "/").setDefaultFile("index.htm");

    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
        request->send(200, "text/plain", "Hello, World");
    });

    
    server.on("/wifi", HTTP_POST, [this](AsyncWebServerRequest *request) {
        if (request->hasParam("SSID", true) && request->hasParam("PSK", true)) {
            updateConfig(request);
            request->send(200, "text/plain", "OK");
        }
        request->send(401, "text/plain", "Bad Request o F o l'has liat maquina/mastodonte/tiburon");
    });
    
    /*
    server.on("/config", HTTP_GET,[](AsyncWebServerRequest *request) { 
        request->send(200, "text/html", "config"); 
    });
    */
    server.begin();
}