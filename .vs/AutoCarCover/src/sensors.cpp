#include "sensors.h"
#include "config.h"

void initSensors() {
  pinMode(RAIN_SENSOR_PIN, INPUT);
  pinMode(UV_SENSOR_PIN, INPUT);
}

bool isRaining() {
  return analogRead(RAIN_SENSOR_PIN) > RAIN_THRESHOLD;
}

bool isStrongSun() {
  return analogRead(UV_SENSOR_PIN) > SUN_THRESHOLD;
}

void printSensorValues() {
  Serial.print("Rain: ");
  Serial.print(analogRead(RAIN_SENSOR_PIN));
  Serial.print(" | UV: ");
  Serial.println(analogRead(UV_SENSOR_PIN));
}
