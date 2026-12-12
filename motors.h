#ifndef MOTORS_H
#define MOTORS_H

#include <Arduino.h>

void initMotors();
void deployCover();
void retractCover();
void stopMotors();
bool isCoverDeployed();
void setCoverDeployed(bool state);
bool checkMotorCurrent();  // Returns false if overcurrent (obstruction)
void loadStateFromEEPROM();
void saveStateToEEPROM();
float getBatteryVoltage();

#endif
