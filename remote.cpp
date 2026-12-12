#include "remote.h"
#include "config.h"
#include "motors.h"
#include <SoftwareSerial.h>

SoftwareSerial bt(BT_RX_PIN, BT_TX_PIN);
extern bool autoMode;

void initRemote() {
  bt.begin(9600);
  bt.println("Car Cover System ready");
  bt.println("Commands: OPEN, CLOSE, STOP, AUTO_ON, AUTO_OFF, STATUS");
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
    bt.println("Auto mode ON");
  }
  else if (cmd == "AUTO_OFF") {
    autoMode = false;
    bt.println("Auto mode OFF");
  }
  else if (cmd == "STATUS") {
    sendStatusToRemote();
  }
  else if (cmd == "HELP") {
    bt.println("OPEN, CLOSE, STOP, AUTO_ON, AUTO_OFF, STATUS");
  }
  else if (cmd != "") {
    bt.println("Unknown command");
  }
}

void sendStatusToRemote() {
  bt.print("Cover: ");
  bt.println(isCoverDeployed() ? "DEPLOYED" : "RETRACTED");
  bt.print("Rain: ");
  bt.println(analogRead(RAIN_SENSOR_PIN) > RAIN_THRESHOLD ? "YES" : "no");
  bt.print("Strong sun: ");
  bt.println(analogRead(UV_SENSOR_PIN) > SUN_THRESHOLD ? "YES" : "no");
}
