#include "imu.h"
#include "Measurements.h"
#include "vector.h"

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

        m1s.add(acceleration, velocity);
        m60s.add(acceleration, velocity);
    }
};

class Manager{
public:
    Manager();
    Manager(size_t size);
    void add_imu(IMU* imu, MPU9250::AccelRange accelRange);
    void create_tasks();
    void read();

private:
    size_t size_imus = 0;
    size_t n_imus = 0;
    IMUData** imus;
};