#include "WiFiManager.h"
#include "StorageManager.h"
#include "Logger.h"
#include "EventManager.h"
#include <WiFi.h>

WiFiManager wifiManager;

WiFiManager::WiFiManager()
    : m_isAPMode(false),
      m_wasConnected(false),
      m_lastReconnectAttempt(0),
      m_connectionTimeoutStart(0),
      m_connecting(false) {
    m_ssid[0] = '\0';
    m_pass[0] = '\0';
}

void WiFiManager::begin() {
    storageManager.loadWiFi(m_ssid, sizeof(m_ssid), m_pass, sizeof(m_pass));

    if (strlen(m_ssid) > 0) {
        connectWiFi();
    } else {
        logger.logWarning("No WiFi credentials stored. Starting local AP...");
        startAP();
    }
}

void WiFiManager::connectWiFi() {
    m_isAPMode = false;
    m_connecting = true;
    m_connectionTimeoutStart = millis();

    WiFi.mode(WIFI_STA);
    WiFi.begin(m_ssid, m_pass);

    char logMsg[64];
    snprintf(logMsg, sizeof(logMsg), "Connecting to WiFi SSID: %s", m_ssid);
    logger.logWarning(logMsg);
}

void WiFiManager::startAP() {
    m_isAPMode = true;
    m_connecting = false;

    WiFi.mode(WIFI_AP);
    
    // Customize AP SSID using device name
    SystemSettings settings = storageManager.loadSettings();
    String apSSID = String(settings.deviceName) + "_AP";
    const char* apPass = "12345678"; // standard default Wokwi/OpenGrill AP pass

    WiFi.softAP(apSSID.c_str(), apPass);

    char logMsg[64];
    snprintf(logMsg, sizeof(logMsg), "WiFi AP Mode active. SSID: %s, IP: %s", 
             apSSID.c_str(), WiFi.softAPIP().toString().c_str());
    logger.logWarning(logMsg);
}

void WiFiManager::update() {
    uint32_t now = millis();

    if (m_connecting) {
        if (WiFi.status() == WL_CONNECTED) {
            m_connecting = false;
            m_wasConnected = true;
            
            char logMsg[64];
            snprintf(logMsg, sizeof(logMsg), "WiFi Connected. IP: %s", WiFi.localIP().toString().c_str());
            logger.logWarning(logMsg);
        } else if (now - m_connectionTimeoutStart >= 12000) {
            // Connection timeout (12s), fallback to AP Mode
            m_connecting = false;
            logger.logError("WiFi connection timed out. Falling back to AP Mode.");
            startAP();
        }
    } else if (!m_isAPMode) {
        // STA Mode monitoring
        bool connected = (WiFi.status() == WL_CONNECTED);

        if (connected && !m_wasConnected) {
            m_wasConnected = true;
            char logMsg[64];
            snprintf(logMsg, sizeof(logMsg), "WiFi Connected. IP: %s", WiFi.localIP().toString().c_str());
            logger.logWarning(logMsg);
        } else if (!connected && m_wasConnected) {
            m_wasConnected = false;
            logger.logError("WiFi Lost");
            eventManager.triggerEvent("WiFi Lost", "Link disconnected from router");
            m_lastReconnectAttempt = now;
        } else if (!connected) {
            // Attempt reconnect every 15 seconds
            if (now - m_lastReconnectAttempt >= 15000) {
                m_lastReconnectAttempt = now;
                logger.logWarning("Attempting to reconnect to WiFi...");
                WiFi.begin(m_ssid, m_pass);
            }
        }
    }
}

bool WiFiManager::isConnected() const {
    return !m_isAPMode && (WiFi.status() == WL_CONNECTED);
}

String WiFiManager::getIPAddress() const {
    if (m_isAPMode) {
        return WiFi.softAPIP().toString();
    } else if (WiFi.status() == WL_CONNECTED) {
        return WiFi.localIP().toString();
    }
    return "0.0.0.0";
}

String WiFiManager::getSSID() const {
    if (m_isAPMode) {
        SystemSettings settings = storageManager.loadSettings();
        return String(settings.deviceName) + "_AP";
    }
    return String(m_ssid);
}

bool WiFiManager::isAPMode() const {
    return m_isAPMode;
}

void WiFiManager::setCredentials(const char* ssid, const char* pass) {
    strncpy(m_ssid, ssid, sizeof(m_ssid) - 1);
    m_ssid[sizeof(m_ssid) - 1] = '\0';
    
    strncpy(m_pass, pass, sizeof(m_pass) - 1);
    m_pass[sizeof(m_pass) - 1] = '\0';

    storageManager.saveWiFi(m_ssid, m_pass);
    connectWiFi();
}
