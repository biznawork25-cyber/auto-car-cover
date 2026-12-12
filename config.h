#ifndef CONFIG_H
#define CONFIG_H

// Sensors
#define RAIN_SENSOR_PIN     A0
#define UV_SENSOR_PIN       A1
#define BATTERY_PIN         A2
#define MOTOR_CURRENT_PIN   A3

#define RAIN_THRESHOLD      600
#define SUN_THRESHOLD       700
#define BATTERY_LOW_THRESHOLD   11.5  // Volts
#define BATTERY_CRITICAL_THRESHOLD 10.5  // Volts
#define CURRENT_THRESHOLD   2.5  // Amps - obstruction detection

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

// Optional: OLED display (I2C)
// #define OLED_SDA          A4
// #define OLED_SCL          A5

// EEPROM addresses
#define EEPROM_AUTO_MODE    0
#define EEPROM_COVER_STATE  1
#define EEPROM_RAIN_THRESH  2
#define EEPROM_SUN_THRESH   6

// Timing
#define AUTO_CHECK_DELAY    2000
#define RETRACT_DELAY       60000
#define MOTOR_SPEED         200
#define MOTOR_TIMEOUT       15000
#define CURRENT_CHECK_DELAY 100
#define BATTERY_CHECK_DELAY 10000
#define LED_BLINK_DELAY     500

#endif
