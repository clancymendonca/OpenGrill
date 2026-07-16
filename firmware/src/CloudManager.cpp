#include "CloudManager.h"
#include "AuthenticationManager.h"
#include "MQTTManager.h"
#include "SessionManager.h"
#include "TelemetryManager.h"
#include "EventManager.h"
#include "OfflineQueue.h"
#include "OTAUpdater.h"
#include "WiFiManager.h"
#include "Logger.h"

CloudManager cloudManager;

CloudManager::CloudManager() {}

void CloudManager::begin() {
    logger.logWarning("Initializing Cloud Integration Subsystems...");
    
    offlineQueue.begin();
    authenticationManager.begin();
    mqttManager.begin();
    sessionManager.begin();
    telemetryManager.begin();
    eventManager.begin();
    otaUpdater.begin();
    
    logger.logWarning("Cloud Integration Subsystems initialized.");
}

void CloudManager::update() {
    // 1. Update Authentication loops (MAC identification and JWT checks)
    authenticationManager.update();

    // 2. Update MQTT loops (keepalives, reconnection, incoming commands)
    mqttManager.update();

    // 3. Update session metric trackers
    sessionManager.update();

    // 4. Update telemetry and heartbeat schedules
    telemetryManager.update();

    // 5. Update OTA update checkers
    otaUpdater.update();

    // 6. If online and fully verified, process any locally cached offline data
    if (wifiManager.isConnected() && 
        authenticationManager.isAuthenticated() && 
        mqttManager.isConnected()) {
        
        offlineQueue.processQueue();
    }
}
