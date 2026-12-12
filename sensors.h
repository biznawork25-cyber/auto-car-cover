#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>

void initSensors();
bool isRaining();
bool isStrongSun();
void printSensorValues();

#endif
