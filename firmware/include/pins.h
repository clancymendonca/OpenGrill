#pragma once
#include <Arduino.h>

/**
 * @brief Pin definitions for the OpenGrill system (Phase 2).
 * Organizes all hardware connections into a namespace using constexpr.
 */
namespace Pins {
    // Temperature Sensors (DS18B20 on independent buses)
    constexpr uint8_t TEMP_SENSOR_L = 4; ///< DS18B20 Left Sensor (Sensor 1)
    constexpr uint8_t TEMP_SENSOR_R = 5; ///< DS18B20 Right Sensor (Sensor 2)

    // RGB Status LED
    constexpr uint8_t LED_RED = 25;      ///< GPIO for Red Channel
    constexpr uint8_t LED_GREEN = 26;    ///< GPIO for Green Channel
    constexpr uint8_t LED_BLUE = 27;     ///< GPIO for Blue Channel

    // Active Buzzer
    constexpr uint8_t BUZZER = 14;       ///< GPIO for Active Buzzer

    // I2C OLED Display
    constexpr uint8_t OLED_SDA = 21;     ///< I2C Data Pin (standard ESP32 DevKit V1)
    constexpr uint8_t OLED_SCL = 22;     ///< I2C Clock Pin (standard ESP32 DevKit V1)

    // Servo Motors (Simulation of lift and flip mechanisms)
    constexpr uint8_t SERVO_LIFT = 18;   ///< Servo 1: Lift Mechanism
    constexpr uint8_t SERVO_FLIP = 19;   ///< Servo 2: Grill Flip Rotation

    // Input Push Buttons (Active-Low)
    constexpr uint8_t BTN_START = 32;    ///< Button 1: Start/Pause Cook (Internal Pull-up)
    constexpr uint8_t BTN_LIFT = 33;     ///< Button 2: Manual Lift (Internal Pull-up)
    constexpr uint8_t BTN_FLIP = 34;     ///< Button 3: Manual Flip (Input only, External Pull-up)
    constexpr uint8_t BTN_ESTOP = 35;    ///< Button 4: Emergency Stop (Input only, External Pull-up)

    // Hall Effect Sensors (Active-Low)
    constexpr uint8_t HALL_BOTTOM = 12;  ///< Hall 1: Lift Bottom position limit (0 degrees)
    constexpr uint8_t HALL_COOK = 13;    ///< Hall 2: Lift Cooking Height position (50 degrees)
    constexpr uint8_t HALL_TOP = 15;     ///< Hall 3: Lift Top position limit (90 degrees)
    constexpr uint8_t HALL_FLIP_OK = 16; ///< Hall 4: Flip Rotation Complete limit (0/180 degrees)
}
