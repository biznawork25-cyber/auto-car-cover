#include "remote.h"
#include "config.h"
#include "motors.h"
#include "sensors.h"
#include <SoftwareSerial.h>

SoftwareSerial bt(BT_RX_PIN, BT_TX_PIN);
extern bool autoMode;

void initRemote() {
  bt.begin(9600);
  bt.println("Car Cover System ready");
  bt.println("Commands: OPEN, CLOSE, STOP, AUTO_ON, AUTO_OFF, STATUS, SENSORS, BATTERY, CONFIG, HELP");
}

void handleRemoteCommands() {
  if (!bt.available()) return;

  String cmd = bt.readStringUntil('\n');
  cmd.trim();
  cmd.toUpperCase();

  if (cmd == "OPEN") {
    deployCover();
    bt.println("Cover opened (manual)");
  }
  else if (cmd == "CLOSE") {
    retractCover();
    bt.println("Cover closed (manual)");
  }
  else if (cmd == "STOP") {
    stopMotors();
    bt.println("Motors stopped");
  }
  else if (cmd == "AUTO_ON") {
    autoMode = true;
    EEPROM.write(EEPROM_AUTO_MODE, 1);
    bt.println("Auto mode ON");
  }
  else if (cmd == "AUTO_OFF") {
    autoMode = false;
    EEPROM.write(EEPROM_AUTO_MODE, 0);
    bt.println("Auto mode OFF");
  }
  else if (cmd == "STATUS") {
    sendStatusToRemote();
  }
  else if (cmd == "SENSORS") {
    sendSensorValuesToRemote();
  }
  else if (cmd == "BATTERY") {
    sendBatteryStatusToRemote();
  }
  else if (cmd == "CONFIG") {
    sendConfigToRemote();
  }
  else if (cmd.startsWith("RAIN_THRESH=")) {
    int val = cmd.substring(12).toInt();
    if (val > 0 && val < 1024) {
      RAIN_THRESHOLD = val;
      EEPROM.put(EEPROM_RAIN_THRESH, RAIN_THRESHOLD);
      bt.print("Rain threshold set to: ");
      bt.println(RAIN_THRESHOLD);
    }
  }
  else if (cmd.startsWith("SUN_THRESH=")) {
    int val = cmd.substring(11).toInt();
    if (val > 0 && val < 1024) {
      SUN_THRESHOLD = val;
      EEPROM.put(EEPROM_SUN_THRESH, SUN_THRESHOLD);
      bt.print("Sun threshold set to: ");
      bt.println(SUN_THRESHOLD);
    }
  }
  else if (cmd == "HELP") {
    bt.println("OPEN, CLOSE, STOP, AUTO_ON, AUTO_OFF, STATUS, SENSORS, BATTERY, CONFIG");
    bt.println("RAIN_THRESH=<val>, SUN_THRESH=<val> (0-1023)");
  }
  else if (cmd != "") {
    bt.println("Unknown command");
  }
}

void sendStatusToRemote() {
  bt.print("Cover: ");
  bt.println(isCoverDeployed() ? "DEPLOYED" : "RETRACTED");
  bt.print("Rain: ");
  bt.println(isRaining() ? "YES" : "no");
  bt.print("Strong sun: ");
  bt.println(isStrongSun() ? "YES" : "no");
  bt.print("Auto mode: ");
  bt.println(autoMode ? "ON" : "OFF");
  bt.print("Battery: ");
  bt.print(getBatteryVoltage());
  bt.println("V");
}

void sendSensorValuesToRemote() {
  bt.print("Rain sensor: ");
  bt.print(getRainValue());
  bt.print(" (thresh: ");
  bt.print(RAIN_THRESHOLD);
  bt.println(")");
  bt.print("UV sensor: ");
  bt.print(getUVValue());
  bt.print(" (thresh: ");
  bt.print(SUN_THRESHOLD);
  bt.println(")");
}

void sendBatteryStatusToRemote() {
  float v = getBatteryVoltage();
  bt.print("Battery voltage: ");
  bt.print(v);
  bt.println("V");
  if (isBatteryCritical()) {
    bt.println("WARNING: CRITICAL BATTERY!");
  } else if (isBatteryLow()) {
    bt.println("WARNING: Low battery");
  } else {
    bt.println("Battery OK");
  }
}

void sendConfigToRemote() {
  bt.println("=== Config ===");
  bt.print("Rain threshold: ");
  bt.println(RAIN_THRESHOLD);
  bt.print("Sun threshold: ");
  bt.println(SUN_THRESHOLD);
  bt.print("Motor speed: ");
  bt.println(MOTOR_SPEED);
  bt.print("Motor timeout: ");
  bt.println(MOTOR_TIMEOUT);
  bt.print("Auto check delay: ");
  bt.println(AUTO_CHECK_DELAY);
  bt.print("Retract delay: ");
  bt.println(RETRACT_DELAY);
  bt.print("Current threshold: ");
  bt.println(CURRENT_THRESHOLD);
  bt.print("Battery low: ");
  bt.println(BATTERY_LOW_THRESHOLD);
  bt.print("Battery critical: ");
  bt.println(BATTERY_CRITICAL_THRESHOLD);
}
