#pragma once
#include <Arduino.h>

/**
 * @brief Central coordinator for the entire cloud integration subsystem.
 * Orchestrates NVS storage, authentication, MQTT connections, telemetry, local queues, and OTA.
 */
class CloudManager {
public:
    /**
     * @brief Construct a new CloudManager object.
     */
    CloudManager();

    /**
     * @brief Initializes all cloud submodules (Auth, MQTT, Session, Telemetry, Offline Queue, OTA).
     */
    void begin();

    /**
     * @brief Processes non-blocking updates for all cloud integration loops.
     * Evaluates WiFi connectivity, triggers authentication, loops MQTT, and flushes cache.
     */
    void update();
};

extern CloudManager cloudManager;
