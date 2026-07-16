#include "MQTTManager.h"
#include "AuthenticationManager.h"
#include "CommandProcessor.h"
#include "Logger.h"
#include "config.h"

MQTTManager mqttManager;

MQTTManager::MQTTManager()
    : m_mqttClient(m_wifiClient),
      m_lastReconnectAttempt(0) {}

void MQTTManager::begin() {
    configureTopics();
    m_mqttClient.setServer(Config::MQTT_BROKER_HOST, Config::MQTT_BROKER_PORT);
    m_mqttClient.setCallback(MQTTManager::callback);
}

void MQTTManager::configureTopics() {
    String deviceId = authenticationManager.getDeviceId();
    m_statusTopic = "opengrill/device/" + deviceId + "/status";
    m_telemetryTopic = "opengrill/device/" + deviceId + "/telemetry";
    m_commandTopic = "opengrill/device/" + deviceId + "/command";
    m_eventTopic = "opengrill/device/" + deviceId + "/events";
    m_heartbeatTopic = "opengrill/device/" + deviceId + "/heartbeat";
}

bool MQTTManager::connectBroker() {
    String clientId = "OpenGrill_" + authenticationManager.getDeviceId();
    String jwtToken = authenticationManager.getAccessToken();

    logger.logWarning("Connecting to MQTT Broker...");

    // Connect using JWT as MQTT Password
    bool connected = false;
    if (jwtToken.length() > 0) {
        connected = m_mqttClient.connect(clientId.c_str(), "device", jwtToken.c_str());
    } else {
        connected = m_mqttClient.connect(clientId.c_str());
    }

    if (connected) {
        logger.logWarning("MQTT Connected");
        // Subscribe to command topic
        m_mqttClient.subscribe(m_commandTopic.c_str());
        
        // Publish online status
        m_mqttClient.publish(m_statusTopic.c_str(), "ONLINE");
        return true;
    } else {
        char errLog[64];
        snprintf(errLog, sizeof(errLog), "MQTT Connection failed, rc=%d", m_mqttClient.state());
        logger.logError(errLog);
        return false;
    }
}

void MQTTManager::update() {
    if (!authenticationManager.isAuthenticated()) {
        if (m_mqttClient.connected()) {
            m_mqttClient.disconnect();
            logger.logError("MQTT Lost: Device unauthenticated");
        }
        return;
    }

    if (!m_mqttClient.connected()) {
        uint32_t now = millis();
        if (now - m_lastReconnectAttempt >= 10000 || m_lastReconnectAttempt == 0) {
            m_lastReconnectAttempt = now;
            if (connectBroker()) {
                m_lastReconnectAttempt = 0;
            }
        }
    } else {
        m_mqttClient.loop();
    }
}

void MQTTManager::callback(char* topic, byte* payload, unsigned int length) {
    char payloadStr[length + 1];
    memcpy(payloadStr, payload, length);
    payloadStr[length] = '\0';

    char logMsg[128];
    snprintf(logMsg, sizeof(logMsg), "MQTT Command Received on [%s]: %s", topic, payloadStr);
    logger.logWarning(logMsg);

    String cmd = String(payloadStr);
    cmd.trim();

    // Map command payload strings to processor enums
    if (cmd.equalsIgnoreCase("START")) {
        commandProcessor.execute(Command::START);
    } else if (cmd.equalsIgnoreCase("STOP")) {
        commandProcessor.execute(Command::STOP);
    } else if (cmd.equalsIgnoreCase("FLIP")) {
        commandProcessor.execute(Command::FLIP);
    } else if (cmd.equalsIgnoreCase("LIFT")) {
        commandProcessor.execute(Command::LIFT);
    } else if (cmd.equalsIgnoreCase("LOWER")) {
        commandProcessor.execute(Command::LOWER);
    } else if (cmd.equalsIgnoreCase("RESET")) {
        commandProcessor.execute(Command::RESET);
    } else if (cmd.equalsIgnoreCase("EMERGENCY")) {
        commandProcessor.execute(Command::EMERGENCY_STOP);
    } else {
        logger.logError("MQTT Error: Invalid Command Payload Rejected");
    }
}

bool MQTTManager::isConnected() {
    return m_mqttClient.connected();
}

bool MQTTManager::publishStatus(const String& payload) {
    if (!isConnected()) return false;
    return m_mqttClient.publish(m_statusTopic.c_str(), payload.c_str());
}

bool MQTTManager::publishTelemetry(const String& payload) {
    if (!isConnected()) return false;
    return m_mqttClient.publish(m_telemetryTopic.c_str(), payload.c_str());
}

bool MQTTManager::publishHeartbeat(const String& payload) {
    if (!isConnected()) return false;
    return m_mqttClient.publish(m_heartbeatTopic.c_str(), payload.c_str());
}

bool MQTTManager::publishEvent(const String& payload) {
    if (!isConnected()) return false;
    return m_mqttClient.publish(m_eventTopic.c_str(), payload.c_str());
}

bool MQTTManager::publishTelemetryRaw(const String& payload) {
    return publishTelemetry(payload);
}

bool MQTTManager::publishEventRaw(const String& payload) {
    return publishEvent(payload);
}
