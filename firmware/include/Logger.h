#pragma once

#include "pins.h"
#include "config.h"

/**
 * @brief Handles Serial communication and logging.
 * Structures logs into categorized categories ([SYS], [TEMP], [WARN], [ERR]).
 */
class Logger {
public:
    /**
     * @brief Construct a new Logger object.
     */
    Logger();

    /**
     * @brief Initializes Serial communication at 115200 baud.
     */
    void begin();

    /**
     * @brief Logs the boot success sequence completion.
     */
    void logBootComplete();

    /**
     * @brief Logs the temperature readings to Serial.
     * @param left Temperature of the Left Grill.
     * @param right Temperature of the Right Grill.
     * @param avg Computed average temperature.
     */
    void logTemperatures(float left, float right, float avg);

    /**
     * @brief Logs a warning message.
     * @param msg The warning description.
     */
    void logWarning(const char* msg);

    /**
     * @brief Logs a critical error message.
     * @param msg The error description.
     */
    void logError(const char* msg);

    /**
     * @brief Non-blocking updates. Periodically prints temperature logs.
     */
    void update();

private:
    uint32_t m_lastLogTime; ///< Timestamp of the last periodic status log
};

// Extern declaration for global access
extern Logger logger;
