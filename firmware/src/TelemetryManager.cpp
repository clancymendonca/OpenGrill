#include "TelemetryManager.h"
#include "AuthenticationManager.h"
#include "MQTTManager.h"
#include "StateMachine.h"
#include "TemperatureManager.h"
#include "LiftController.h"
#include "FlipController.h"
#include "HallSensorManager.h"
#include "WiFiManager.h"
#include "OfflineQueue.h"
#include "StorageManager.h"
#include "config.h"
#include <WiFi.h>
#include <ArduinoJson.h>

TelemetryManager telemetryManager;

TelemetryManager::TelemetryManager()
    : m_lastTelemetryTime(0),
      m_lastHeartbeatTime(0) {}

void TelemetryManager::begin() {
    m_lastTelemetryTime = millis();
    m_lastHeartbeatTime = millis();
}

void TelemetryManager::update() {
    // Accumulate motor and fan runtimes in background
    static uint32_t lastRuntimeSample = 0;
    uint32_t now = millis();
    if (lastRuntimeSample == 0) lastRuntimeSample = now;
    uint32_t dt = now - lastRuntimeSample;
    lastRuntimeSample = now;

    if (liftController.isMoving()) {
        storageManager.addMotorRuntime(dt);
    }
    if (flipController.isFlipping()) {
        storageManager.addMotorRuntime(dt);
    }
    // Assume cooling/exhaust fan is running during active cooking phases
    State currentState = stateMachine.getCurrentState();
    if (currentState == State::PREHEATING || 
        currentState == State::LOWERING || 
        currentState == State::COOKING || 
        currentState == State::FLIPPING || 
        currentState == State::LIFTING) {
        storageManager.addFanRuntime(dt);
    }

    // Only compile and publish if WiFi is connected and device is authenticated
    if (!wifiManager.isConnected() || !authenticationManager.isAuthenticated()) {
        return;
    }

    // Send Telemetry every Config::TELEMETRY_INTERVAL (10 seconds)
    if (now - m_lastTelemetryTime >= Config::TELEMETRY_INTERVAL) {
        m_lastTelemetryTime = now;
        sendTelemetry();
    }

    // Send Heartbeat every Config::HEARTBEAT_INTERVAL (10 seconds)
    if (now - m_lastHeartbeatTime >= Config::HEARTBEAT_INTERVAL) {
        m_lastHeartbeatTime = now;
        sendHeartbeat();
    }
}

void TelemetryManager::sendTelemetry() {
    JsonDocument doc;
    
    doc["deviceId"] = authenticationManager.getDeviceId();
    doc["firmware"] = "1.0.0";
    doc["state"] = stateMachine.getStateString();
    doc["leftTemp"] = temperature.getLeftTemp();
    doc["rightTemp"] = temperature.getRightTemp();
    doc["average"] = temperature.getAverageTemp();

    // Map lift position strings
    if (hallSensorManager.isAtBottom()) {
        doc["lift"] = "LOW";
    } else if (hallSensorManager.isAtCookingHeight()) {
        doc["lift"] = "MID";
    } else if (hallSensorManager.isAtTop()) {
        doc["lift"] = "HIGH";
    } else {
        doc["lift"] = String(static_cast<int>(liftController.getCurrentAngle())) + " deg";
    }

    doc["flip"] = static_cast<int>(flipController.getCurrentAngle());
    doc["wifi"] = wifiManager.isConnected();
    doc["uptime"] = millis();

    // Advanced Diagnostics Vitals
    doc["freeHeap"] = ESP.getFreeHeap();
    doc["flashSize"] = ESP.getFlashChipSize();
    doc["cpuFreq"] = ESP.getCpuFreqMHz();
    doc["rssi"] = WiFi.RSSI();

    // Dynamic Sensor statuses
    JsonObject sensors = doc["sensors"].to<JsonObject>();
    sensors["leftConnected"] = temperature.isLeftConnected();
    sensors["rightConnected"] = temperature.isRightConnected();

    // Dynamic Hall sensor statuses
    JsonObject hall = doc["hall"].to<JsonObject>();
    hall["top"] = hallSensorManager.isAtTop();
    hall["bottom"] = hallSensorManager.isAtBottom();
    hall["mid"] = hallSensorManager.isAtCookingHeight();

    // Persistent Maintenance usage tracking
    JsonObject maint = doc["maintenance"].to<JsonObject>();
    maint["motorHours"] = (float)storageManager.getMotorRuntime() / 3600000.0f;
    maint["fanHours"] = (float)storageManager.getFanRuntime() / 3600000.0f;
    maint["cooksCount"] = storageManager.getCooksCount();
    
    // Safety cleaning reminders based on usage logs
    maint["cleaningRequired"] = storageManager.getCooksCount() >= 10;
    maint["calibrationRequired"] = storageManager.getCooksCount() >= 30;

    String jsonPayload;
    serializeJson(doc, jsonPayload);

    // Attempt to publish
    if (!mqttManager.publishTelemetry(jsonPayload)) {
        // Queue telemetry when MQTT connection is lost
        offlineQueue.enqueueTelemetry(jsonPayload);
    }
}

void TelemetryManager::sendHeartbeat() {
    JsonDocument doc;
    doc["deviceId"] = authenticationManager.getDeviceId();
    doc["uptime"] = millis();
    
    // Standard WiFi RSSI signal strength
    doc["rssi"] = WiFi.RSSI();

    String jsonPayload;
    serializeJson(doc, jsonPayload);

    mqttManager.publishHeartbeat(jsonPayload);
}
