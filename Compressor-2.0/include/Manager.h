#pragma once

#include "imu.h"
#include "Measurements.h"
#include "vector.h"
#include "AdafruitManager.h"
#include "WebSocketConfig.h"

constexpr long long cicle = 1250;

struct IMUData {
    
    IMU* imu;
    Measurements m1s;
    Measurements m60s;

    Vector acceleration;
    Vector velocity;

    IMUData(IMU* imu, MPU9250::AccelRange accelRange) :
        imu(imu),
        m1s(1000),
        m60s(60000)
    {
        imu->begin(accelRange);
        imu->calibrate();
    }

    void read()
    {
        acceleration = imu->calibratedRead();
        velocity = velocity + (acceleration * cicle)/1000000;

        char buf[100];    
        sprintf(buf, "# 1 \n%lf;%lf;%lf", acceleration.x, acceleration.y, acceleration.z);
        webSocketSend(buf);

        m1s.add(acceleration, velocity);
        m60s.add(acceleration, velocity);
    }
};

struct TaskData{
    IMUData* imuData;
    AdafruitManager* adafruitManager;

    TaskData(IMUData* imuData, AdafruitManager* adafruitManager) :
        imuData(imuData),
        adafruitManager(adafruitManager)
    {}
};

class Manager{
public:
    Manager(AdafruitManager* adafruitManager);
    Manager(size_t size, AdafruitManager* adafruitManager);
    void add_imu(IMU* imu, MPU9250::AccelRange accelRange);
    void create_tasks();
    void read();
    void attachAdafruit(AdafruitManager* adafruitManager);

private:
    size_t size_imus = 0;
    size_t n_imus = 0;
    IMUData** imus;
    AdafruitManager* adafruitManager;
};