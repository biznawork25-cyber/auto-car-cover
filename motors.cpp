#include "motors.h"
#include "config.h"

static bool coverDeployed = false;

void initMotors() {
  pinMode(LIMIT_OPEN_PIN, INPUT_PULLUP);
  pinMode(LIMIT_CLOSED_PIN, INPUT_PULLUP);
  pinMode(MOTOR_A_IN1, OUTPUT);
  pinMode(MOTOR_A_IN2, OUTPUT);
  pinMode(MOTOR_B_IN3, OUTPUT);
  pinMode(MOTOR_B_IN4, OUTPUT);
  pinMode(ENABLE_A_PIN, OUTPUT);
  pinMode(ENABLE_B_PIN, OUTPUT);
  stopMotors();
  
  if (digitalRead(LIMIT_OPEN_PIN) == LOW) coverDeployed = true;
  else if (digitalRead(LIMIT_CLOSED_PIN) == LOW) coverDeployed = false;
  else coverDeployed = false;
  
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

void deployCover() {
  if (coverDeployed) return;
  if (digitalRead(LIMIT_OPEN_PIN) == LOW) {
    coverDeployed = true;
    digitalWrite(LED_YELLOW_PIN, HIGH);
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
  
  while (digitalRead(LIMIT_OPEN_PIN) == HIGH && (millis() - start < MOTOR_TIMEOUT))
    delay(50);
  
  stopMotors();
  
  if (digitalRead(LIMIT_OPEN_PIN) == LOW) {
    coverDeployed = true;
    digitalWrite(LED_YELLOW_PIN, HIGH);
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
  
  while (digitalRead(LIMIT_CLOSED_PIN) == HIGH && (millis() - start < MOTOR_TIMEOUT))
    delay(50);
  
  stopMotors();
  
  if (digitalRead(LIMIT_CLOSED_PIN) == LOW) {
    coverDeployed = false;
    digitalWrite(LED_YELLOW_PIN, LOW);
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
}
