#pragma once
#include <Arduino.h>

/**
 * @brief Handles local flash caching of telemetry, events, and session data when offline.
 * Uses SPIFFS to store data line-by-line and flushes it when connection is restored.
 */
class OfflineQueue {
public:
    /**
     * @brief Construct a new OfflineQueue object.
     */
    OfflineQueue();

    /**
     * @brief Initializes SPIFFS and mounts the file system.
     */
    void begin();

    /**
     * @brief Enqueues a telemetry payload to the offline file cache.
     * @param json The telemetry payload.
     */
    void enqueueTelemetry(const String& json);

    /**
     * @brief Enqueues a notification event payload to the offline file cache.
     * @param json The event JSON payload.
     */
    void enqueueEvent(const String& json);

    /**
     * @brief Enqueues a completed cooking session payload to the offline file cache.
     * @param json The cooking session payload.
     */
    void enqueueSession(const String& json);

    /**
     * @brief Automatically flushes cached telemetry, events, and sessions to the cloud.
     * Executed when connection is active.
     */
    void processQueue();

    /**
     * @brief Checks if any files contain offline queued items.
     * @return true if there are queued items.
     */
    bool hasQueuedItems() const;

    /**
     * @brief Clears all cached queue files.
     */
    void clearAllQueues();

private:
    bool m_spiffsActive;                ///< True if filesystem is mounted successfully

    /**
     * @brief Appends a line of text to a file.
     */
    void appendToFile(const char* path, const String& line);

    /**
     * @brief Processes and flushes a specific cache file.
     * @param path The SPIFFS path.
     * @param uploadCallback Callback function attempting the upload/publish.
     */
    void flushFile(const char* path, bool (*uploadCallback)(const String&));
};

extern OfflineQueue offlineQueue;
