#include "config.h"
#include "sensors.h"
#include "motors.h"
#include "remote.h"
#include <EEPROM.h>

bool autoMode = true;
unsigned long lastAutoCheck = 0;
unsigned long rainSunStopTime = 0;
unsigned long lastBatteryCheck = 0;
unsigned long lastLedBlink = 0;
bool ledRedState = false;
bool ledGreenState = false;

void setup() {
  Serial.begin(9600);
  initSensors();
  initMotors();
  initRemote();

  pinMode(LED_RED_PIN, OUTPUT);
  pinMode(LED_GREEN_PIN, OUTPUT);
  pinMode(LED_YELLOW_PIN, OUTPUT);

  // Load auto mode from EEPROM
  autoMode = EEPROM.read(EEPROM_AUTO_MODE);
  digitalWrite(LED_GREEN_PIN, autoMode ? HIGH : LOW);

  // Initial battery check
  checkBattery();
  sendStatusToRemote();
}

void loop() {
  handleRemoteCommands();
  updateStatusLEDs();
  checkBattery();

  if (autoMode) {
    unsigned long now = millis();
    if (now - lastAutoCheck >= AUTO_CHECK_DELAY) {
      lastAutoCheck = now;

      bool raining = isRaining();
      bool strongSun = isStrongSun();
      bool needCover = raining || strongSun;

      if (needCover && !isCoverDeployed()) {
        deployCover();
        rainSunStopTime = 0;
        sendStatusToRemote();
      }
      else if (!needCover && isCoverDeployed()) {
        if (rainSunStopTime == 0) {
          rainSunStopTime = now;
          bt.println("Rain/sun stopped - retracting soon");
        }
        else if (now - rainSunStopTime >= RETRACT_DELAY) {
          retractCover();
          rainSunStopTime = 0;
          sendStatusToRemote();
        }
      }
      else if (!needCover && !isCoverDeployed()) {
        rainSunStopTime = 0;
      }
      else if (needCover && isCoverDeployed()) {
        rainSunStopTime = 0;
      }
    }
  }

  delay(50);
}

void updateStatusLEDs() {
  unsigned long now = millis();

  // Red LED: Error/overcurrent - solid on error, blink on low battery
  if (digitalRead(LED_RED_PIN) == HIGH) {
    // Keep solid if motor error
  } else if (isBatteryCritical()) {
    if (now - lastLedBlink >= LED_BLINK_DELAY) {
      lastLedBlink = now;
      ledRedState = !ledRedState;
      digitalWrite(LED_RED_PIN, ledRedState);
    }
  } else {
    digitalWrite(LED_RED_PIN, LOW);
  }

  // Green LED: Auto mode status - solid on, blink if battery low
  if (isBatteryLow() && !isBatteryCritical()) {
    if (now - lastLedBlink >= LED_BLINK_DELAY) {
      ledGreenState = !ledGreenState;
      digitalWrite(LED_GREEN_PIN, autoMode ? ledGreenState : LOW);
    }
  } else {
    digitalWrite(LED_GREEN_PIN, autoMode ? HIGH : LOW);
  }

  // Yellow LED: Cover state (handled in motors.cpp)
}

void checkBattery() {
  unsigned long now = millis();
  if (now - lastBatteryCheck >= BATTERY_CHECK_DELAY) {
    lastBatteryCheck = now;

    if (isBatteryCritical()) {
      // Critical battery - stop everything, retract if deployed
      if (isCoverDeployed()) {
        bt.println("CRITICAL BATTERY - Emergency retract");
        retractCover();
      }
      stopMotors();
      autoMode = false;
      EEPROM.write(EEPROM_AUTO_MODE, 0);
    }
  }
}
