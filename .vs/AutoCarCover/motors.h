#ifndef MOTORS_H
#define MOTORS_H

#include <Arduino.h>

void initMotors();
void deployCover();
void retractCover();
void stopMotors();
bool isCoverDeployed();
void setCoverDeployed(bool state);

#endif
