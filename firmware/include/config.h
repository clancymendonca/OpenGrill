#pragma once
#include <Arduino.h>

/**
 * @brief System configurations and constant values for the OpenGrill system (Phase 2).
 */
namespace Config {
    // OLED Configuration
    constexpr uint8_t OLED_ADDRESS = 0x3C;    ///< I2C address of SSD1306 display
    constexpr uint8_t OLED_WIDTH = 128;       ///< OLED screen width in pixels
    constexpr uint8_t OLED_HEIGHT = 64;       ///< OLED screen height in pixels

    // Update Intervals (in milliseconds)
    constexpr uint32_t TEMP_UPDATE_INTERVAL = 1000;    ///< Read temperature every 1s
    constexpr uint32_t DISPLAY_UPDATE_INTERVAL = 200;   ///< Refresh display every 200ms for responsiveness
    constexpr uint32_t LOG_UPDATE_INTERVAL = 2000;      ///< Log values to Serial every 2s
    constexpr uint32_t SYSTEM_BOOT_DURATION = 2000;     ///< Duration of boot/splash screen

    // Temperature Thresholds (in Celsius)
    constexpr float TEMP_COOKING_MIN = 40.0f;           ///< Min temp to enter Cooking state
    constexpr float TEMP_WARNING_MAX = 80.0f;           ///< Max safe temp before Warning state
    constexpr float TEMP_PREHEAT_TARGET = 50.0f;        ///< Target temperature for preheating state

    // Error and Disconnect Constants
    constexpr float TEMP_ERROR_VAL = -999.0f;           ///< Sentinel value for error/disconnected sensor

    // Button Debounce Config
    constexpr uint32_t DEBOUNCE_DELAY = 50;             ///< Button debounce time in ms

    // Servo Simulation Timing
    constexpr uint32_t SERVO_SWEEP_SPEED = 15;          ///< Time (ms) per 1-degree step of the servo (for smooth simulation)
    constexpr uint32_t SERVO_TIMEOUT = 6000;            ///< Max time (ms) to reach target position before safety fault
    constexpr uint32_t FLIP_HOLD_DURATION = 2000;       ///< Time (ms) the flip servo holds at 180 before returning
    constexpr uint32_t COOKING_STAGE_DURATION = 10000;  ///< Duration (ms) of each cooking stage in automated sequence

    // Cloud & IoT Integration Configuration
    const char BACKEND_API_URL[] = "https://api.opengrill.com"; ///< FastAPI backend base URL
    const char MQTT_BROKER_HOST[] = "broker.hivemq.com";         ///< MQTT broker server address
    constexpr uint16_t MQTT_BROKER_PORT = 1883;                  ///< Standard MQTT port (unencrypted)
    const char MQTT_BROKER_USER[] = "";                          ///< Optional username
    const char MQTT_BROKER_PASS[] = "";                          ///< Optional password
    constexpr uint32_t HEARTBEAT_INTERVAL = 10000;               ///< Heartbeat rate (10 seconds)
    constexpr uint32_t TELEMETRY_INTERVAL = 10000;               ///< Telemetry rate (10 seconds)
    constexpr uint32_t OTA_CHECK_INTERVAL = 60000;               ///< Check for OTA updates every 60s
}

