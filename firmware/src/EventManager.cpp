#include "EventManager.h"
#include "AuthenticationManager.h"
#include "MQTTManager.h"
#include "OfflineQueue.h"
#include "Logger.h"
#include <ArduinoJson.h>

EventManager eventManager;

EventManager::EventManager() {}

void EventManager::begin() {
    logger.logWarning("EventManager initialized");
}

void EventManager::triggerEvent(const char* eventName, const char* details) {
    JsonDocument doc;
    doc["deviceId"] = authenticationManager.getDeviceId();
    doc["event"] = eventName;
    doc["details"] = details;
    doc["timestamp"] = millis() / 1000; // Uptime stamp in seconds

    String jsonPayload;
    serializeJson(doc, jsonPayload);

    char logMsg[128];
    snprintf(logMsg, sizeof(logMsg), "System Event: [%s] (%s)", eventName, details);
    logger.logWarning(logMsg);

    // Attempt to publish event via MQTT
    if (!mqttManager.publishEvent(jsonPayload)) {
        // Queue event if MQTT link is offline
        offlineQueue.enqueueEvent(jsonPayload);
        logger.logWarning("Event cached offline (MQTT link inactive)");
    }
}
