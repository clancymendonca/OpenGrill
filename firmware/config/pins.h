#pragma once

/**
 * @brief ESP32 Hardware Pin Allocation Sheet
 */

// I2C OLED display pins
#define PIN_OLED_SDA 21
#define PIN_OLED_SCL 22

// OneWire temperature probes bus pin
#define PIN_ONE_WIRE_BUS 4

// Servo Motor PWM signals
#define PIN_LIFT_SERVO 13
#define PIN_FLIP_SERVO 14

// Hall Effect Position Sensors
#define PIN_HALL_BOTTOM 25
#define PIN_HALL_MIDDLE 26
#define PIN_HALL_TOP 27

// Manual Control Push Buttons
#define PIN_BUTTON_START 12
#define PIN_BUTTON_FLIP  32
#define PIN_BUTTON_STOP  33

// Safety & Indicators
#define PIN_SAFETY_LIMIT_SWITCH 15
#define PIN_BUZZER_ALARM 5
