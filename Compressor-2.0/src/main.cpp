#include <rom/ets_sys.h>
#include "Manager.h"
#include "imu.h"
#include "WifiSetup.h"
#include "WebServerConfig.h"
#include "AdafruitManager.h"

#define WiFI_Fallback_PSK "qwerty123456"
#define ledPin GPIO_NUM_2
#define WL_MAC_ADDR_LENGTH 6
#define WEBSOCKET_PORT 8765

Memory* mem;
Manager* manager;
IMU IMU0(33);
IMU IMU1(25);
WifiSetup* wifiSetup;
WebServerConfig* webServerConfig;
AdafruitManager* adafruitManager;

void setup() {
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, HIGH);

  Serial.begin(115200);
  mem = new Memory();

  wifiSetup = new WifiSetup(mem);
  if (wifiSetup->connectWiFi()){
    adafruitManager = new AdafruitManager(mem);
    webServerConfig = new WebServerConfig(mem);
    Serial.println("Adafruit and webserver created");
  }

  manager = new Manager(adafruitManager);
  manager->attachAdafruit(adafruitManager);

  manager->add_imu(&IMU0, MPU9250::AccelRange::ACCEL_RANGE_2G);
  manager->add_imu(&IMU1, MPU9250::AccelRange::ACCEL_RANGE_2G);

  manager->create_tasks();
  
}

void loop() {
  int64_t initTime = esp_timer_get_time();

  manager->read();

  int64_t endTime = esp_timer_get_time();
  int64_t sleepTime = max(0LL, cicle - (endTime-initTime));
  delayMicroseconds(sleepTime);
}
