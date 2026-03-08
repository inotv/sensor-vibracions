#pragma once
#include <EEPROM.h>

#define ADDR_WIFI 0

struct WiFiData {
    char ssid[100];
    char password[100];

    WiFiData(const String& SSID, const String& pass) {
        strcpy(ssid, SSID.c_str());
        strcpy(password, pass.c_str());
    }

    WiFiData() {}

};

class Memory {
public:
    Memory();
    void saveWifi(const String& SSID, const String& password);
    String getSSID();
    String getWiFiPassword();
private:
    WiFiData wifi_data;
};