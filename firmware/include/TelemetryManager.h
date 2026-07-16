#pragma once
#include <Arduino.h>

/**
 * @brief Handles periodic aggregation and publication of JSON telemetry and heartbeats.
 * Operates at a configured interval (10 seconds) when the cloud connection is active.
 */
class TelemetryManager {
public:
    /**
     * @brief Construct a new TelemetryManager object.
     */
    TelemetryManager();

    /**
     * @brief Initializes the telemetry scheduler.
     */
    void begin();

    /**
     * @brief Non-blocking updates. Evaluates rate limits and triggers publishes.
     */
    void update();

    /**
     * @brief Compiles status values into JSON format and publishes via MQTT.
     * Caches telemetry locally if broker is unavailable.
     */
    void sendTelemetry();

    /**
     * @brief Publishes a heartbeat ping (device status and uptime).
     */
    void sendHeartbeat();

private:
    uint32_t m_lastTelemetryTime;       ///< Uptime when telemetry was last published
    uint32_t m_lastHeartbeatTime;       ///< Uptime when heartbeat was last published
};

extern TelemetryManager telemetryManager;
