#include "OTAUpdater.h"
#include "AuthenticationManager.h"
#include "WiFiManager.h"
#include "Logger.h"
#include "config.h"
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <Update.h>
#include <ArduinoJson.h>

OTAUpdater otaUpdater;

OTAUpdater::OTAUpdater() : m_lastCheckTime(0) {}

void OTAUpdater::begin() {
    m_lastCheckTime = millis();
}

void OTAUpdater::update() {
    if (!wifiManager.isConnected() || !authenticationManager.isAuthenticated()) {
        return;
    }

    uint32_t now = millis();
    if (now - m_lastCheckTime >= Config::OTA_CHECK_INTERVAL) {
        m_lastCheckTime = now;
        checkForUpdates();
    }
}

void OTAUpdater::checkForUpdates() {
    logger.logWarning("Checking for OTA updates...");

    WiFiClientSecure client;
    client.setInsecure(); // Disable cert validation for staging/simulation

    HTTPClient http;
    String url = String(Config::BACKEND_API_URL) + "/api/ota/check?version=1.0.0&device=OpenGrill";

    if (!http.begin(client, url)) {
        return;
    }

    http.addHeader("Authorization", "Bearer " + authenticationManager.getAccessToken());

    int httpCode = http.GET();
    if (httpCode == 200) {
        String response = http.getString();
        JsonDocument doc;
        DeserializationError err = deserializeJson(doc, response);
        
        if (!err && doc.containsKey("update_available") && doc["update_available"].as<bool>()) {
            String downloadUrl = doc["url"].as<String>();
            logger.logWarning("OTA: New update detected! Commencing secure download...");
            downloadAndInstall(downloadUrl);
        } else {
            logger.logWarning("Firmware is up-to-date (Version: 1.0.0)");
        }
    }
    
    http.end();
}

bool OTAUpdater::downloadAndInstall(const String& url) {
    logger.logWarning("OTA Started");

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient http;
    if (!http.begin(client, url)) {
        logger.logError("OTA Failed: HTTPS initialization failed");
        return false;
    }

    int httpCode = http.GET();
    if (httpCode != 200) {
        logger.logError("OTA Failed: Binary download request failed");
        http.end();
        return false;
    }

    int contentLength = http.getSize();
    if (contentLength <= 0) {
        logger.logError("OTA Failed: Invalid content size");
        http.end();
        return false;
    }

    WiFiClient* stream = http.getStreamPtr();

    // Start partition flashing
    if (!Update.begin(contentLength)) {
        logger.logError("OTA Failed: Partition setup error");
        http.end();
        return false;
    }

    size_t written = Update.writeStream(*stream);
    if (written != contentLength) {
        char sizeLog[64];
        snprintf(sizeLog, sizeof(sizeLog), "OTA Failed: Flushed only %u/%u bytes", written, contentLength);
        logger.logError(sizeLog);
        Update.abort();
        http.end();
        return false;
    }

    if (!Update.end()) {
        logger.logError("OTA Failed: Failed to lock/finalize partition");
        http.end();
        return false;
    }

    if (!Update.isFinished()) {
        logger.logError("OTA Failed: Partition write incomplete!");
        http.end();
        return false;
    }

    logger.logWarning("OTA Finished: Firmware updated successfully! Rebooting...");
    http.end();

    delay(1000);
    ESP.restart();
    return true;
}
