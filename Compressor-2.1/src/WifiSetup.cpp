#include "WifiSetup.h"

WifiSetup::WifiSetup(Memory* memory) :
    mem(memory)
{    
}

void WifiSetup::setupWiFiAP() {
    WiFi.mode(WIFI_AP);

    // Do a little work to get a unique-ish name. Append the
    // last two bytes of the MAC (HEX'd) to "Thing-":
    uint8_t mac[WL_MAC_ADDR_LENGTH];
    WiFi.softAPmacAddress(mac);
    String macID = String(mac[WL_MAC_ADDR_LENGTH - 2], HEX) +
                   String(mac[WL_MAC_ADDR_LENGTH - 1], HEX);
    macID.toUpperCase();
    String AP_NameString = "Compresor " + macID;

    char AP_NameChar[AP_NameString.length() + 1];
    memset(AP_NameChar, 0, AP_NameString.length() + 1);

    for (int i = 0; i < AP_NameString.length(); i++)
        AP_NameChar[i] = AP_NameString.charAt(i);

    WiFi.softAP(AP_NameChar, WiFI_Fallback_PSK);

    Serial.printf("Setting up access point with SSID: %s, PSK: %s", AP_NameChar, WiFI_Fallback_PSK);
}

bool WifiSetup::connectWiFi() {
    WiFi.begin(mem->getSSID().c_str(), mem->getWiFiPassword().c_str());
    Serial.print("SSID ");
    Serial.print(mem->getSSID().c_str());
    Serial.print("  PASS");
    Serial.print(mem->getWiFiPassword().c_str());
    // Wait for connection
    uint8_t i = 0;

    while (WiFi.status() != WL_CONNECTED && i < 40) {
        delay(500);
        Serial.print(".");
        i++;
    }

    // If I can't connect to the wifi I become the Access point to allow to change my config.
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("");
        Serial.print("Connected to ");
        Serial.println(mem->getSSID().c_str());
        Serial.print("IP address: ");
        Serial.println(WiFi.localIP());
        return true;
    }else {
        setupWiFiAP();
        _isAccessPoint = true;
        return true;
    }
    return false;
}

bool WifiSetup::isAccessPoint() {
    return _isAccessPoint;
}