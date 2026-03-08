#include <rom/ets_sys.h>
#include "Manager.h"
#include "imu.h"

#define ledPin GPIO_NUM_2

Manager manager;
IMU IMU0(33);
IMU IMU1(25);

void setup() {
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, HIGH);

  Serial.begin(115200);
  
  manager.add_imu(&IMU0, MPU9250::AccelRange::ACCEL_RANGE_2G);
  manager.add_imu(&IMU1, MPU9250::AccelRange::ACCEL_RANGE_4G);

  manager.create_tasks();

}

void loop() {
  int64_t initTime = esp_timer_get_time();

  manager.read();

  int64_t endTime = esp_timer_get_time();
  int64_t sleepTime = max(0LL, cicle - (endTime-initTime));
  delayMicroseconds(sleepTime);

}