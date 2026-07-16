#pragma once
#include <Arduino.h>
#include "pins.h"
#include "config.h"

/**
 * @brief Manages the status of simulated Hall effect limit sensors.
 * Reports position state of the lift and flip rotation mechanisms.
 */
class HallSensorManager {
public:
    /**
     * @brief Construct a new HallSensorManager object.
     */
    HallSensorManager();

    /**
     * @brief Initializes GPIO pins for Hall sensors as INPUT_PULLUP.
     */
    void begin();

    /**
     * @brief Polls and prints changes in Hall sensor states for debugging.
     */
    void update();

    /**
     * @brief Checks if the lift mechanism is at the bottom limit.
     * @return true if bottom sensor is active.
     */
    bool isAtBottom() const;

    /**
     * @brief Checks if the lift mechanism is at the cooking height.
     * @return true if cooking height sensor is active.
     */
    bool isAtCookingHeight() const;

    /**
     * @brief Checks if the lift mechanism is at the top limit.
     * @return true if top sensor is active.
     */
    bool isAtTop() const;

    /**
     * @brief Checks if the rotation mechanism is in the home/complete position.
     * @return true if rotation complete sensor is active.
     */
    bool isRotationComplete() const;

private:
    // Helper to read sensors with active-low logic (magnet present = LOW)
    bool readSensor(uint8_t pin) const;

    // Track previous states for logging changes
    bool m_lastBottom;
    bool m_lastCook;
    bool m_lastTop;
    bool m_lastRotation;
};

extern HallSensorManager hallSensorManager;
