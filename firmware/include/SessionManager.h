#pragma once
#include <Arduino.h>

/**
 * @brief Gathers statistics during active cooking phases and uploads session logs to FastAPI.
 * Tracks session duration, min/max/average temperatures, flip count, and warnings/errors.
 */
class SessionManager {
public:
    /**
     * @brief Construct a new SessionManager object.
     */
    SessionManager();

    /**
     * @brief Initializes variables.
     */
    void begin();

    /**
     * @brief Non-blocking updates. Aggregates temperature metrics if session is active.
     */
    void update();

    /**
     * @brief Starts a new cooking session.
     * @param profileName Name of the active cooking profile.
     */
    void startSession(const char* profileName);

    /**
     * @brief Ends the current cooking session and triggers the upload sequence.
     * @param completed True if cook completed successfully, false if aborted.
     */
    void endSession(bool completed);

    /**
     * @brief Increments the flip count for the active session.
     */
    void incrementFlipCount();

    /**
     * @brief Increments the error count for the active session.
     */
    void incrementErrorCount();

    /**
     * @brief Increments the warning count for the active session.
     */
    void incrementWarningCount();

    /**
     * @brief Performs HTTPS POST to upload a raw session JSON payload.
     * Accessible by OfflineQueue to flush cached sessions.
     * @param json Session JSON payload.
     * @return true if upload succeeded.
     */
    bool uploadSessionRaw(const String& json);

    /**
     * @brief Checks if a session is currently active.
     * @return true if active.
     */
    bool isSessionActive() const;

private:
    String m_sessionId;                 ///< Unique ID of the session
    uint32_t m_startTime;               ///< Milliseconds uptime when session started
    uint32_t m_endTime;                 ///< Milliseconds uptime when session ended
    String m_profileName;               ///< Active profile name
    float m_maxTemp;                    ///< Maximum average temperature recorded
    float m_minTemp;                    ///< Minimum average temperature recorded
    float m_tempSum;                    ///< Sum of average temperature reads (for mean)
    uint32_t m_tempCount;               ///< Number of temperature reads recorded
    uint32_t m_flipCount;               ///< Count of flips performed
    uint32_t m_errorsCount;             ///< Count of safety errors occurred
    uint32_t m_warningsCount;           ///< Count of temperature warnings occurred
    bool m_active;                      ///< True if cooking session is active
    uint32_t m_lastSampleTime;          ///< Uptime of last sample to throttle reading
};

extern SessionManager sessionManager;
