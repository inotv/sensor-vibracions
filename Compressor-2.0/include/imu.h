#pragma once
#include <stdint.h>
#include "MPU9250.h"
#include "vector.h"

typedef unsigned int size_t;

class IMU {
public:
    IMU(uint8_t selectPin);
    void begin(MPU9250::AccelRange accelRange);
    void calibrate();
    Vector read();
    Vector calibratedRead();


    ~IMU() = default;
private:
    SPIClass spi;
    uint8_t selectPin;
    MPU9250FIFO MPU;
  
    double factor = 1;  
    Vector gravity;
};