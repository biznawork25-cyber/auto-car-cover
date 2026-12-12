#include "sensors.h"
#include "config.h"

void initSensors() {
  pinMode(RAIN_SENSOR_PIN, INPUT);
  pinMode(UV_SENSOR_PIN, INPUT);
  pinMode(BATTERY_PIN, INPUT);
}

bool isRaining() {
  return analogRead(RAIN_SENSOR_PIN) > RAIN_THRESHOLD;
}

bool isStrongSun() {
  return analogRead(UV_SENSOR_PIN) > SUN_THRESHOLD;
}

float getRainValue() {
  return analogRead(RAIN_SENSOR_PIN);
}

float getUVValue() {
  return analogRead(UV_SENSOR_PIN);
}

bool isBatteryLow() {
  return getBatteryVoltage() < BATTERY_LOW_THRESHOLD;
}

bool isBatteryCritical() {
  return getBatteryVoltage() < BATTERY_CRITICAL_THRESHOLD;
}

void printSensorValues() {
  Serial.print("Rain: ");
  Serial.print(getRainValue());
  Serial.print(" | UV: ");
  Serial.print(getUVValue());
  Serial.print(" | Battery: ");
  Serial.print(getBatteryVoltage());
  Serial.println("V");
}
