#pragma once

#include "pins.h"
#include "config.h"
#include <OneWire.h>
#include <DallasTemperature.h>

/**
 * @brief Non-blocking temperature sensor manager for two independent DS18B20 sensors.
 * Uses DallasTemperature in non-blocking mode to avoid stalling the main thread.
 */
class TemperatureManager {
public:
    /**
     * @brief Construct a new TemperatureManager object.
     */
    TemperatureManager();

    /**
     * @brief Initializes the DS18B20 sensors and configures non-blocking read mode.
     */
    void begin();

    /**
     * @brief Non-blocking update routine. Schedules sensor conversions and reads values.
     */
    void update();

    /**
     * @brief Gets the temperature from the left sensor (Sensor 1).
     * @return Temperature in Celsius, or Config::TEMP_ERROR_VAL if disconnected.
     */
    float getLeftTemp() const;

    /**
     * @brief Gets the temperature from the right sensor (Sensor 2).
     * @return Temperature in Celsius, or Config::TEMP_ERROR_VAL if disconnected.
     */
    float getRightTemp() const;

    /**
     * @brief Gets the average temperature.
     * @return Average temperature in Celsius. If one sensor is disconnected, returns the 
     *         other sensor's reading. If both are disconnected, returns Config::TEMP_ERROR_VAL.
     */
    float getAverageTemp() const;

    /**
     * @brief Checks if the left sensor (Sensor 1) is connected and readable.
     * @return true if connected, false if disconnected/error.
     */
    bool isLeftConnected() const;

    /**
     * @brief Checks if the right sensor (Sensor 2) is connected and readable.
     * @return true if connected, false if disconnected/error.
     */
    bool isRightConnected() const;

private:
    OneWire m_oneWireL;             ///< OneWire instance for Left Sensor
    DallasTemperature m_sensorsL;   ///< DallasTemperature instance for Left Sensor
    
    OneWire m_oneWireR;             ///< OneWire instance for Right Sensor
    DallasTemperature m_sensorsR;   ///< DallasTemperature instance for Right Sensor

    float m_leftTemp;               ///< Last read temperature of Left Sensor
    float m_rightTemp;              ///< Last read temperature of Right Sensor

    enum class ReadState {
        IDLE,                       ///< Waiting for the next update interval
        CONVERSION_PENDING          ///< DallasTemperature is performing temperature conversion
    };

    ReadState m_state;              ///< Current state of the non-blocking reader state machine
    uint32_t m_lastRequestTime;     ///< Timestamp when the last conversion was requested
    uint32_t m_lastUpdateTime;      ///< Timestamp when the last read was completed

    /**
     * @brief Requests temperature conversions on both sensors (non-blocking).
     */
    void requestConversions();

    /**
     * @brief Reads converted temperatures from the sensors and updates local state.
     */
    void readSensors();
};

// Extern declaration for global access
extern TemperatureManager temperature;
