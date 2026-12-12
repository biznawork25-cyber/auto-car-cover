#ifndef REMOTE_H
#define REMOTE_H

#include <Arduino.h>

void initRemote();
void handleRemoteCommands();
void sendStatusToRemote();
void sendSensorValuesToRemote();
void sendBatteryStatusToRemote();
void sendConfigToRemote();

#endif
