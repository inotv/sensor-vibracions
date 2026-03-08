#include "Manager.h"

void taskOne( void * parameter )
{
    IMUData* imuData = (IMUData*)parameter;
    imuData->m1s.print_and_reset();

    Serial.println("Ending task 1");
    vTaskDelete( NULL );
}

void taskSixty( void * parameter )
{
    IMUData* imuData = (IMUData*)parameter;
    imuData->m60s.print_and_reset();

    Serial.println("Ending task 60");
    vTaskDelete( NULL );
}

Manager::Manager() : size_imus(4)
{
    imus = (IMUData**) malloc(sizeof(IMUData*) * 4);
}

Manager::Manager(size_t size) : size_imus(size)
{
    imus = (IMUData**) malloc(sizeof(IMUData*) * size);
}

void Manager::add_imu(IMU* imu, MPU9250::AccelRange accelRange)
{
    if (n_imus < size_imus) {
        imus[n_imus] = new IMUData(imu, accelRange);        
        n_imus++;
    }
}

void Manager::create_tasks()
{
    char buff[16];
    for (int i=0; i < n_imus; i++) {      
        sprintf(buff, "TaskOne%u", i);
        xTaskCreate(taskOne, buff, 10000, (void*)imus[i], 1, NULL);       

        sprintf(buff, "TaskSixty%u", i);
        xTaskCreate(taskSixty, buff, 10000, (void*)imus[i], 1, NULL);
    }
}

void Manager::read()
{
    for (int i=0; i < n_imus; i++) {
        imus[i]->read();
    }
}