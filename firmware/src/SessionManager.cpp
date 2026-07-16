#include "SessionManager.h"
#include "TemperatureManager.h"
#include "AuthenticationManager.h"
#include "OfflineQueue.h"
#include "Logger.h"
#include "WiFiManager.h"
#include "config.h"
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>

SessionManager sessionManager;

SessionManager::SessionManager()
    : m_startTime(0),
      m_endTime(0),
      m_maxTemp(-999.0f),
      m_minTemp(999.0f),
      m_tempSum(0.0f),
      m_tempCount(0),
      m_flipCount(0),
      m_errorsCount(0),
      m_warningsCount(0),
      m_active(false),
      m_lastSampleTime(0) {}

void SessionManager::begin() {
    logger.logWarning("SessionManager initialized");
}

void SessionManager::startSession(const char* profileName) {
    m_sessionId = "sess_" + String(millis());
    m_startTime = millis();
    m_profileName = String(profileName);
    m_maxTemp = -999.0f;
    m_minTemp = 999.0f;
    m_tempSum = 0.0f;
    m_tempCount = 0;
    m_flipCount = 0;
    m_errorsCount = 0;
    m_warningsCount = 0;
    m_active = true;
    m_lastSampleTime = millis();

    char logMsg[64];
    snprintf(logMsg, sizeof(logMsg), "Cooking Session Started: %s (ID: %s)", 
             profileName, m_sessionId.c_str());
    logger.logWarning(logMsg);
}

void SessionManager::update() {
    if (!m_active) return;

    uint32_t now = millis();
    if (now - m_lastSampleTime >= 1000) {
        m_lastSampleTime = now;

        float avgTemp = temperature.getAverageTemp();
        if (avgTemp != Config::TEMP_ERROR_VAL) {
            if (avgTemp > m_maxTemp) m_maxTemp = avgTemp;
            if (avgTemp < m_minTemp) m_minTemp = avgTemp;
            m_tempSum += avgTemp;
            m_tempCount++;
        }
    }
}

void SessionManager::incrementFlipCount() {
    if (m_active) {
        m_flipCount++;
    }
}

void SessionManager::incrementErrorCount() {
    if (m_active) {
        m_errorsCount++;
    }
}

void SessionManager::incrementWarningCount() {
    if (m_active) {
        m_warningsCount++;
    }
}

void SessionManager::endSession(bool completed) {
    if (!m_active) return;
    
    m_endTime = millis();
    m_active = false;

    float avgTemp = (m_tempCount > 0) ? (m_tempSum / m_tempCount) : 0.0f;
    if (m_maxTemp == -999.0f) m_maxTemp = 0.0f;
    if (m_minTemp == 999.0f) m_minTemp = 0.0f;

    JsonDocument doc;
    doc["sessionId"] = m_sessionId;
    doc["startTime"] = m_startTime / 1000;
    doc["endTime"] = m_endTime / 1000;
    doc["profile"] = m_profileName;
    doc["maxTemp"] = m_maxTemp;
    doc["minTemp"] = m_minTemp;
    doc["avgTemp"] = avgTemp;
    doc["flipCount"] = m_flipCount;
    doc["errors"] = m_errorsCount;
    doc["warnings"] = m_warningsCount;
    doc["completed"] = completed;

    String jsonPayload;
    serializeJson(doc, jsonPayload);

    char logMsg[64];
    snprintf(logMsg, sizeof(logMsg), "Cooking Session Ended. Flips: %d", m_flipCount);
    logger.logWarning(logMsg);

    // Attempt direct upload
    if (uploadSessionRaw(jsonPayload)) {
        logger.logWarning("Session Uploaded directly to cloud");
    } else {
        logger.logError("Session upload failed: Cloud unreachable. Saving offline...");
        offlineQueue.enqueueSession(jsonPayload);
    }
}

bool SessionManager::uploadSessionRaw(const String& json) {
    if (!wifiManager.isConnected() || !authenticationManager.isAuthenticated()) {
        return false;
    }

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient http;
    String url = String(Config::BACKEND_API_URL) + "/api/sessions/upload";

    if (!http.begin(client, url)) {
        return false;
    }

    http.addHeader("Content-Type", "application/json");
    http.addHeader("Authorization", "Bearer " + authenticationManager.getAccessToken());

    int httpCode = http.POST(json);
    http.end();

    return httpCode == 200;
}

bool SessionManager::isSessionActive() const {
    return m_active;
}
