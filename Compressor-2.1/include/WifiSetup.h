#pragma once
#include <WiFi.h>
#include "Memory.h"

#define WiFI_Fallback_PSK "qwerty123456"
#define WL_MAC_ADDR_LENGTH 6

class WifiSetup {
public:
    WifiSetup(Memory* memory);
    bool connectWiFi();
    void setupWiFiAP();
    bool isAccessPoint();
private:
    bool _isAccessPoint = false;
    Memory* mem;
};