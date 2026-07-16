#pragma once
#include <Arduino.h>

/**
 * @brief Manages WiFi connections.
 * Supports auto-connect on boot, reconnection on disconnect, AP Mode fallback, and provisioning.
 */
class WiFiManager {
public:
    /**
     * @brief Construct a new WiFiManager object.
     */
    WiFiManager();

    /**
     * @brief Initializes WiFi module (loads credentials and starts connection/AP).
     */
    void begin();

    /**
     * @brief Non-blocking updates. Monitors connection status and handles auto-reconnections.
     */
    void update();

    /**
     * @brief Checks if WiFi is currently connected in Station mode.
     * @return true if connected.
     */
    bool isConnected() const;

    /**
     * @brief Gets the current IP Address (STA or AP IP).
     * @return String IP address representation.
     */
    String getIPAddress() const;

    /**
     * @brief Gets the active WiFi SSID.
     * @return String SSID representation.
     */
    String getSSID() const;

    /**
     * @brief Checks if the device is currently running in local Access Point mode.
     * @return true if in AP Mode.
     */
    bool isAPMode() const;

    /**
     * @brief Saves credentials and triggers a non-blocking reconnect sequence.
     * @param ssid WiFi network SSID.
     * @param pass WiFi network password.
     */
    void setCredentials(const char* ssid, const char* pass);

    /**
     * @brief Commences connection sequence to configured STA network (non-blocking).
     */
    void connectWiFi();

    /**
     * @brief Starts the local fallback WiFi Access Point.
     */
    void startAP();

private:
    char m_ssid[33];                    ///< Stored target SSID
    char m_pass[65];                    ///< Stored target Password
    bool m_isAPMode;                    ///< True if active as Access Point
    bool m_wasConnected;                ///< Tracks previous link state for logging state changes
    uint32_t m_lastReconnectAttempt;    ///< Timestamp of last reconnection attempt
    uint32_t m_connectionTimeoutStart;   ///< Timestamp when connection attempt was started
    bool m_connecting;                  ///< True if currently waiting for connection latch
};

extern WiFiManager wifiManager;
