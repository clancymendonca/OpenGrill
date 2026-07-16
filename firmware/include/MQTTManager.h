#pragma once
#include <Arduino.h>
#include <WiFiClient.h>
#include <PubSubClient.h>

/**
 * @brief Manages the MQTT client connection, automatic reconnection, subscriptions, and publication.
 * Receives remote state commands and publishes status, telemetry, events, and heartbeats.
 */
class MQTTManager {
public:
    /**
     * @brief Construct a new MQTTManager object.
     */
    MQTTManager();

    /**
     * @brief Configures broker connection details and hooks callbacks.
     */
    void begin();

    /**
     * @brief Non-blocking updates. Processes the MQTT client event loop and handles auto-reconnects.
     */
    void update();

    /**
     * @brief Checks if MQTT is connected.
     * @return true if connected.
     */
    bool isConnected();

    /**
     * @brief Publishes state status messages.
     * @param payload The status JSON string.
     * @return true if publish succeeded.
     */
    bool publishStatus(const String& payload);

    /**
     * @brief Publishes telemetry metrics.
     * @param payload The telemetry JSON string.
     * @return true if publish succeeded.
     */
    bool publishTelemetry(const String& payload);

    /**
     * @brief Publishes a heartbeat ping.
     * @param payload The heartbeat JSON string.
     * @return true if publish succeeded.
     */
    bool publishHeartbeat(const String& payload);

    /**
     * @brief Publishes alert notification events.
     * @param payload The event JSON string.
     * @return true if publish succeeded.
     */
    bool publishEvent(const String& payload);

    /**
     * @brief Raw hook exposed to OfflineQueue for publishing cached telemetry.
     */
    bool publishTelemetryRaw(const String& payload);

    /**
     * @brief Raw hook exposed to OfflineQueue for publishing cached events.
     */
    bool publishEventRaw(const String& payload);

private:
    WiFiClient m_wifiClient;             ///< WiFi connection client
    PubSubClient m_mqttClient;           ///< Nick O'Leary's PubSubClient instance
    uint32_t m_lastReconnectAttempt;    ///< Throttling timestamp for reconnection

    // Configured device-specific topics
    String m_statusTopic;
    String m_telemetryTopic;
    String m_commandTopic;
    String m_eventTopic;
    String m_heartbeatTopic;

    /**
     * @brief Builds template string routes using unique device ID.
     */
    void configureTopics();

    /**
     * @brief Dispatches connection attempts.
     */
    bool connectBroker();

    /**
     * @brief Static incoming command subscriber dispatcher.
     */
    static void callback(char* topic, byte* payload, unsigned int length);
};

extern MQTTManager mqttManager;
