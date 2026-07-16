#include "OfflineQueue.h"
#include "Logger.h"
#include "WiFiManager.h"
#include "MQTTManager.h"
#include "SessionManager.h"
#include <SPIFFS.h>
#include <vector>

OfflineQueue offlineQueue;

// Helper callback wrappers for queue processing
bool uploadSessionWrapper(const String& json) {
    return sessionManager.uploadSessionRaw(json);
}

bool uploadEventWrapper(const String& json) {
    return mqttManager.publishEventRaw(json);
}

bool uploadTelemetryWrapper(const String& json) {
    return mqttManager.publishTelemetryRaw(json);
}

OfflineQueue::OfflineQueue() : m_spiffsActive(false) {}

void OfflineQueue::begin() {
    if (SPIFFS.begin(true)) {
        m_spiffsActive = true;
        logger.logWarning("OfflineQueue initialized (SPIFFS mounted)");
    } else {
        logger.logError("OfflineQueue: SPIFFS mount failed!");
    }
}

void OfflineQueue::enqueueTelemetry(const String& json) {
    appendToFile("/telemetry_cache.txt", json);
}

void OfflineQueue::enqueueEvent(const String& json) {
    appendToFile("/events_cache.txt", json);
}

void OfflineQueue::enqueueSession(const String& json) {
    appendToFile("/sessions_cache.txt", json);
}

void OfflineQueue::appendToFile(const char* path, const String& line) {
    if (!m_spiffsActive) return;

    File file = SPIFFS.open(path, FILE_APPEND);
    if (!file) {
        logger.logError("OfflineQueue: Failed to open cache file for appending");
        return;
    }
    file.println(line);
    file.close();
}

void OfflineQueue::processQueue() {
    if (!m_spiffsActive) return;

    // Process cooking sessions first (highest business priority)
    flushFile("/sessions_cache.txt", uploadSessionWrapper);
    
    // Process notification events
    flushFile("/events_cache.txt", uploadEventWrapper);
    
    // Process telemetry logs
    flushFile("/telemetry_cache.txt", uploadTelemetryWrapper);
}

void OfflineQueue::flushFile(const char* path, bool (*uploadCallback)(const String&)) {
    if (!m_spiffsActive) return;
    if (!SPIFFS.exists(path)) return;

    File file = SPIFFS.open(path, FILE_READ);
    if (!file) return;

    std::vector<String> failedLines;
    bool processingSuccessful = true;

    while (file.available()) {
        String line = file.readStringUntil('\n');
        line.trim();
        if (line.length() == 0) continue;

        if (processingSuccessful) {
            // Attempt upload
            if (!uploadCallback(line)) {
                processingSuccessful = false;
                failedLines.push_back(line);
            }
        } else {
            // If previous line failed, keep all remaining lines cached
            failedLines.push_back(line);
        }
    }
    file.close();

    // Re-write cache file with failed items, or delete if empty
    if (failedLines.size() > 0) {
        File outFile = SPIFFS.open(path, FILE_WRITE);
        if (outFile) {
            for (const String& l : failedLines) {
                outFile.println(l);
            }
            outFile.close();
        }
    } else {
        SPIFFS.remove(path);
    }
}

bool OfflineQueue::hasQueuedItems() const {
    if (!m_spiffsActive) return false;
    return SPIFFS.exists("/sessions_cache.txt") || 
           SPIFFS.exists("/events_cache.txt") || 
           SPIFFS.exists("/telemetry_cache.txt");
}

void OfflineQueue::clearAllQueues() {
    if (!m_spiffsActive) return;
    SPIFFS.remove("/sessions_cache.txt");
    SPIFFS.remove("/events_cache.txt");
    SPIFFS.remove("/telemetry_cache.txt");
    logger.logWarning("OfflineQueue: All cached files cleared");
}
