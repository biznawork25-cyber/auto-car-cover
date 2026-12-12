#ifndef CONFIG_H
#define CONFIG_H

// Sensors
#define RAIN_SENSOR_PIN     A0
#define UV_SENSOR_PIN       A1

#define RAIN_THRESHOLD      600
#define SUN_THRESHOLD       700

// Limit switches
#define LIMIT_OPEN_PIN      2
#define LIMIT_CLOSED_PIN    3

// Motor driver (L298N)
#define MOTOR_A_IN1         4
#define MOTOR_A_IN2         5
#define MOTOR_B_IN3         6
#define MOTOR_B_IN4         7
#define ENABLE_A_PIN        8
#define ENABLE_B_PIN        9

// LEDs
#define LED_RED_PIN         10
#define LED_GREEN_PIN       11
#define LED_YELLOW_PIN      12

// Bluetooth (SoftwareSerial)
#define BT_RX_PIN           14   // A0
#define BT_TX_PIN           15   // A1

// Timing
#define AUTO_CHECK_DELAY    2000
#define RETRACT_DELAY       60000
#define MOTOR_SPEED         200
#define MOTOR_TIMEOUT       15000

#endif
