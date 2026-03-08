#include "Measurements.h"
#include <rom/ets_sys.h>
#include "Arduino.h"

Measurements::Measurements()
{}

Measurements::Measurements(unsigned int sampleRate) :
    sampleRate(sampleRate)
{}

void Measurements::print_and_reset(AdafruitManager* adafruitManager) 
{
    for(;;) {
        delay(sampleRate);
        acceleration.print("A");
        acceleration.reset();
        Serial.println();
        
        velocity.print("V");
        velocity.reset();
        Serial.println();

        if (adafruitManager != nullptr) {
            adafruitManager->updateAcceleration(acceleration.mean.module());
        }
    }

}

void Measurements::add(const Vector& accel, const Vector& vel)
{
    acceleration.counter++;
    acceleration.mean = acceleration.mean+accel;
    double accelMod = accel.module();
    if(accelMod < acceleration.min.module()){
        acceleration.min = accel;
    }
    
    if(accelMod > acceleration.max.module()){
        acceleration.max = accel;
    }

    velocity.counter++;
    velocity.mean = velocity.mean+vel;
    double velMod = vel.module();
    if(velMod < velocity.min.module()) {
        velocity.min = vel;
    }
    
    if(velMod > velocity.max.module()) {
        velocity.max = vel;
    }
}