#pragma once
#include <AdafruitIO_WiFi.h>
#include "Memory.h"

//#define IO_USERNAME "t_ventura"
//#define IO_KEY "aio_XKnI40iNKOOSvkblcV1WhuCKXexq"

#define IO_USERNAME "sunlock"
#define IO_KEY "aio_VMEt90awqfYjm16xgC5Ff9emhhBf"
#define FEED_OWNER "sunlock"

#define WIFI_SSID "your_ssid"
#define WIFI_PASS "your_pass"

class AdafruitManager {
public:
    AdafruitManager(Memory* memory);

    void updateAcceleration(double acc);
    void loop();
private:
    Memory* mem;
    AdafruitIO_WiFi io;
    AdafruitIO_Feed* feed;
};


