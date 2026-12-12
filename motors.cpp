#include "motors.h"
#include "config.h"
#include <EEPROM.h>

static bool coverDeployed = false;
static unsigned long lastCurrentCheck = 0;

void initMotors() {
  pinMode(LIMIT_OPEN_PIN, INPUT_PULLUP);
  pinMode(LIMIT_CLOSED_PIN, INPUT_PULLUP);
  pinMode(MOTOR_A_IN1, OUTPUT);
  pinMode(MOTOR_A_IN2, OUTPUT);
  pinMode(MOTOR_B_IN3, OUTPUT);
  pinMode(MOTOR_B_IN4, OUTPUT);
  pinMode(ENABLE_A_PIN, OUTPUT);
  pinMode(ENABLE_B_PIN, OUTPUT);
  pinMode(MOTOR_CURRENT_PIN, INPUT);
  stopMotors();

  loadStateFromEEPROM();

  digitalWrite(LED_YELLOW_PIN, coverDeployed ? HIGH : LOW);
}

void stopMotors() {
  digitalWrite(MOTOR_A_IN1, LOW);
  digitalWrite(MOTOR_A_IN2, LOW);
  digitalWrite(MOTOR_B_IN3, LOW);
  digitalWrite(MOTOR_B_IN4, LOW);
  analogWrite(ENABLE_A_PIN, 0);
  analogWrite(ENABLE_B_PIN, 0);
  digitalWrite(LED_RED_PIN, LOW);
}

bool checkMotorCurrent() {
  unsigned long now = millis();
  if (now - lastCurrentCheck < CURRENT_CHECK_DELAY) return true;
  lastCurrentCheck = now;

  // ACS712 5A sensor: 185mV/A, 2.5V offset at 0A
  // Arduino 10-bit ADC: 0-1023 = 0-5V
  int reading = analogRead(MOTOR_CURRENT_PIN);
  float voltage = reading * (5.0 / 1023.0);
  float current = abs((voltage - 2.5) / 0.185);

  if (current > CURRENT_THRESHOLD) {
    Serial.print("Overcurrent detected: ");
    Serial.print(current);
    Serial.println("A");
    return false;  // Obstruction detected
  }
  return true;
}

void deployCover() {
  if (coverDeployed) return;
  if (digitalRead(LIMIT_OPEN_PIN) == LOW) {
    coverDeployed = true;
    digitalWrite(LED_YELLOW_PIN, HIGH);
    saveStateToEEPROM();
    return;
  }

  Serial.println("Deploying cover...");
  unsigned long start = millis();

  analogWrite(ENABLE_A_PIN, MOTOR_SPEED);
  analogWrite(ENABLE_B_PIN, MOTOR_SPEED);
  digitalWrite(MOTOR_A_IN1, HIGH);
  digitalWrite(MOTOR_A_IN2, LOW);
  digitalWrite(MOTOR_B_IN3, HIGH);
  digitalWrite(MOTOR_B_IN4, LOW);

  while (digitalRead(LIMIT_OPEN_PIN) == HIGH && (millis() - start < MOTOR_TIMEOUT)) {
    if (!checkMotorCurrent()) {
      stopMotors();
      Serial.println("Obstruction detected - stopping");
      digitalWrite(LED_RED_PIN, HIGH);
      return;
    }
    delay(50);
  }

  stopMotors();

  if (digitalRead(LIMIT_OPEN_PIN) == LOW) {
    coverDeployed = true;
    digitalWrite(LED_YELLOW_PIN, HIGH);
    saveStateToEEPROM();
    Serial.println("Cover deployed");
  } else {
    Serial.println("Deploy timeout");
    digitalWrite(LED_RED_PIN, HIGH);
  }
}

void retractCover() {
  if (!coverDeployed) return;
  if (digitalRead(LIMIT_CLOSED_PIN) == LOW) {
    coverDeployed = false;
    digitalWrite(LED_YELLOW_PIN, LOW);
    saveStateToEEPROM();
    return;
  }

  Serial.println("Retracting cover...");
  unsigned long start = millis();

  analogWrite(ENABLE_A_PIN, MOTOR_SPEED);
  analogWrite(ENABLE_B_PIN, MOTOR_SPEED);
  digitalWrite(MOTOR_A_IN1, LOW);
  digitalWrite(MOTOR_A_IN2, HIGH);
  digitalWrite(MOTOR_B_IN3, LOW);
  digitalWrite(MOTOR_B_IN4, HIGH);

  while (digitalRead(LIMIT_CLOSED_PIN) == HIGH && (millis() - start < MOTOR_TIMEOUT)) {
    if (!checkMotorCurrent()) {
      stopMotors();
      Serial.println("Obstruction detected - stopping");
      digitalWrite(LED_RED_PIN, HIGH);
      return;
    }
    delay(50);
  }

  stopMotors();

  if (digitalRead(LIMIT_CLOSED_PIN) == LOW) {
    coverDeployed = false;
    digitalWrite(LED_YELLOW_PIN, LOW);
    saveStateToEEPROM();
    Serial.println("Cover retracted");
  } else {
    Serial.println("Retract timeout");
    digitalWrite(LED_RED_PIN, HIGH);
  }
}

bool isCoverDeployed() { return coverDeployed; }

void setCoverDeployed(bool state) {
  coverDeployed = state;
  digitalWrite(LED_YELLOW_PIN, state ? HIGH : LOW);
  saveStateToEEPROM();
}

void loadStateFromEEPROM() {
  coverDeployed = EEPROM.read(EEPROM_COVER_STATE);
  // Validate against limit switches
  if (coverDeployed && digitalRead(LIMIT_OPEN_PIN) != LOW) {
    coverDeployed = false;
  }
  if (!coverDeployed && digitalRead(LIMIT_CLOSED_PIN) != LOW) {
    coverDeployed = false;
  }
  // Load thresholds
  EEPROM.get(EEPROM_RAIN_THRESH, RAIN_THRESHOLD);
  EEPROM.get(EEPROM_SUN_THRESH, SUN_THRESHOLD);
}

void saveStateToEEPROM() {
  EEPROM.write(EEPROM_COVER_STATE, coverDeployed ? 1 : 0);
  EEPROM.put(EEPROM_RAIN_THRESH, RAIN_THRESHOLD);
  EEPROM.put(EEPROM_SUN_THRESH, SUN_THRESHOLD);
}

float getBatteryVoltage() {
  // Voltage divider: R1=100k, R2=10k -> ratio 11:1
  // Arduino reads 0-5V = 0-1023
  int reading = analogRead(BATTERY_PIN);
  float voltage = reading * (5.0 / 1023.0) * 11.0;
  return voltage;
}
