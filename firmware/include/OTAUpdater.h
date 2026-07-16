#pragma once
#include <Arduino.h>

/**
 * @brief Manages secure HTTPS Over-The-Air (OTA) firmware updates.
 * Periodically checks the FastAPI backend for updates, downloads binaries, flashes partitions, and manages rollbacks.
 */
class OTAUpdater {
public:
    /**
     * @brief Construct a new OTAUpdater object.
     */
    OTAUpdater();

    /**
     * @brief Initializes the updater state.
     */
    void begin();

    /**
     * @brief Non-blocking updates. Evaluates update check rates (e.g. every 60s).
     */
    void update();

    /**
     * @brief Connects to FastAPI endpoint to check for updates.
     */
    void checkForUpdates();

    /**
     * @brief Performs secure HTTPS download and flash writing of the firmware binary.
     * @param url Binary download HTTPS url.
     * @return true if flash write completed successfully.
     */
    bool downloadAndInstall(const String& url);

private:
    uint32_t m_lastCheckTime;           ///< Uptime when OTA update check was last performed
};

extern OTAUpdater otaUpdater;
