#pragma once
#include <Arduino.h>

/**
 * @brief Coordinates safety monitors in the OpenGrill controller.
 * Checks for Emergency Stop buttons, sensor failures, and mechanism timeouts.
 */
class SafetyManager {
public:
    /**
     * @brief Construct a new SafetyManager object.
     */
    SafetyManager();

    /**
     * @brief Initializes variables.
     */
    void begin();

    /**
     * @brief Polls and monitors safety conditions (Estop, timeouts, sensor failures).
     */
    void update();

    /**
     * @brief Checks if a safety fault is currently active.
     * @return true if fault is active.
     */
    bool hasSafetyFault() const;

    /**
     * @brief Gets the active fault description string.
     * @return Fault message string.
     */
    const char* getFaultMessage() const;

    /**
     * @brief Resets the safety fault flag (if the root cause is resolved).
     */
    void clearFault();

private:
    bool m_hasFault;                ///< True if a safety violation was detected
    const char* m_faultMessage;     ///< Description of the active fault
};

extern SafetyManager safetyManager;
