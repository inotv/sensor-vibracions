#pragma once

#include "vector.h"
#include <stdio.h>
#include "AdafruitManager.h"

struct Data {
    Vector min;
    Vector max;
    Vector mean;
    uint32_t counter = 0;

    void print(const char* name) {
        char buff[32];

        sprintf(buff, "Min %s", name);
        min.print(buff);

        sprintf(buff, "Max %s", name);
        max.print(buff);

        sprintf(buff, "Mean %s", name);
        (mean/counter).print(buff);
    }

    void reset() {
        min = Vector(10000,10000,10000);
        max = Vector();
        mean = Vector();
        counter = 0;
    }

    Data() {
        min = Vector(10000,10000,10000);
        max = Vector();
        mean = Vector();
    }
};


class Measurements
{
public:
    Measurements();
    // sampleRate in miliseconds.
    Measurements(unsigned int sampleRate);
    void add(const Vector& acc, const Vector& vel);
    void print_and_reset(AdafruitManager* adafruitManager);

private:
    unsigned int sampleRate;

    Data acceleration;
    Data velocity;
};