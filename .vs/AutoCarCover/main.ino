#include "config.h"
#include "sensors.h"
#include "motors.h"
#include "remote.h"

bool autoMode = true;
unsigned long lastAutoCheck = 0;
unsigned long rainSunStopTime = 0;

void setup() {
  Serial.begin(9600);
  initSensors();
  initMotors();
  initRemote();
  
  pinMode(LED_RED_PIN, OUTPUT);
  pinMode(LED_GREEN_PIN, OUTPUT);
  pinMode(LED_YELLOW_PIN, OUTPUT);
  
  digitalWrite(LED_GREEN_PIN, autoMode ? HIGH : LOW);
  sendStatusToRemote();
}

void loop() {
  handleRemoteCommands();
  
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
