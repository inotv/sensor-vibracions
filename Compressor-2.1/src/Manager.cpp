#include "Manager.h"

void taskOne( void * parameter )
{
    TaskData* task_data = (TaskData*)parameter;

    task_data->imuData->m1s.print_and_reset(task_data->adafruitManager);

    Serial.println("Ending task 1");
    vTaskDelete( NULL );
}

void taskSixty( void * parameter )
{
    TaskData* task_data = (TaskData*)parameter;

    task_data->imuData->m60s.print_and_reset(task_data->adafruitManager);

    Serial.println("Ending task 60");
    vTaskDelete( NULL );
}

Manager::Manager(AdafruitManager* adafruitManager) : 
    size_imus(4),
    adafruitManager(adafruitManager)
{
    imus = (IMUData**) malloc(sizeof(IMUData*) * 4);
    webSocketBegin();
}

Manager::Manager(size_t size, AdafruitManager* adafruitManager) : 
    size_imus(size),
    adafruitManager(adafruitManager)
{
    imus = (IMUData**) malloc(sizeof(IMUData*) * size);
    webSocketBegin();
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
        
        TaskData* task_data = new TaskData(imus[i], adafruitManager);
        xTaskCreate(taskOne, buff, 10000, (void*)task_data, 1, NULL);       

        //sprintf(buff, "TaskSixty%u", i);
        //xTaskCreate(taskSixty, buff, 10000, (void*)task_data, 1, NULL);
    }
}

void Manager::read()
{
    for (int i=0; i < n_imus; i++) {
        imus[i]->read();
    }
    webSocketLoop();
}

void Manager::attachAdafruit(AdafruitManager* adafruitManager) {
    this->adafruitManager = adafruitManager;
}