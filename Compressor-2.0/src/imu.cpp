#include "imu.h"

IMU::IMU(uint8_t selectPin) : 
  spi(HSPI),
  selectPin(selectPin),
  MPU(spi, selectPin)
{
  Serial.printf("Constructed IMU %d\n", selectPin);
}

void IMU::begin(MPU9250::AccelRange accelRange)
{

  int status = MPU.begin();
  Serial.printf("Status: %d\n", status);
  if (status < 0) {
    Serial.println("IMU1 initialization unsuccessful");
    Serial.println("Check IMU wiring or try cycling power");
    Serial.print("Status: ");
    Serial.println(status);
  }

  //MPU.enableFifo(true, false, false, false);
  MPU.disableDataReadyInterrupt();
  MPU.setDlpfBandwidth(MPU9250::DLPF_BANDWIDTH_5HZ);
  MPU.setAccelRange(accelRange);
  MPU.setSrd(0);
}


void IMU::calibrate()
{
  Vector estimatedGravity;
  for (int i = 0; i < 1024; i++) {
    estimatedGravity = estimatedGravity + read();
    delayMicroseconds(1000);
  }
  estimatedGravity = estimatedGravity/1024;
    
  //estimatedGravity.print("Estimated graivty");

  double modEstimatedGravity = estimatedGravity.module();  
  

  Serial.print("ModEstimatedGravity: ");
  Serial.println(modEstimatedGravity);

  factor = modEstimatedGravity/10.0;

  gravity = estimatedGravity/factor;
  gravity.print("Estimated graivty");

  Serial.print("EstimatedGravity: ");
  Serial.println(gravity.module());
}


Vector IMU::calibratedRead()
{
  MPU.readSensor();
  Vector v(MPU.getAccelX_mss(), MPU.getAccelY_mss(), MPU.getAccelZ_mss());
  return v/factor - gravity;

}

Vector IMU::read()
{
  MPU.readSensor();
  Vector v(MPU.getAccelX_mss(), MPU.getAccelY_mss(), MPU.getAccelZ_mss());
 
  return v;
}