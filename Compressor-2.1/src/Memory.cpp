#include "Memory.h"

Memory::Memory()
{
    EEPROM.begin(512);
    EEPROM.get(ADDR_WIFI, wifi_data);
    Serial.print("SSID ");
    Serial.print(wifi_data.ssid);
    Serial.print("  PASS ");
    Serial.print(wifi_data.password);
    
}

void Memory::saveWifi(const String& SSID,const String& pass){
    wifi_data = WiFiData(SSID, pass);
    
    Serial.print("SSID ");
    Serial.print(wifi_data.ssid);
    Serial.print("  PASS ");
    Serial.print(wifi_data.password);

    EEPROM.put(ADDR_WIFI, wifi_data);
    EEPROM.commit();
}

String Memory::getSSID(){
    return wifi_data.ssid;
}

String Memory::getWiFiPassword() {    
    return wifi_data.password;
}





