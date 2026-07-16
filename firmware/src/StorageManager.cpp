#include "StorageManager.h"
#include "Logger.h"

StorageManager storageManager;

StorageManager::StorageManager() {}

void StorageManager::begin() {
    m_prefs.begin("opengrill", false);
    logger.logWarning("StorageManager initialized (NVS ready)");
}

void StorageManager::saveWiFi(const char* ssid, const char* pass) {
    m_prefs.putString("wifi_ssid", ssid);
    m_prefs.putString("wifi_pass", pass);
    logger.logWarning("WiFi credentials saved to NVS");
}

void StorageManager::loadWiFi(char* ssid, size_t ssidMax, char* pass, size_t passMax) {
    String storedSSID = m_prefs.getString("wifi_ssid", "");
    String storedPass = m_prefs.getString("wifi_pass", "");
    
    strncpy(ssid, storedSSID.c_str(), ssidMax);
    strncpy(pass, storedPass.c_str(), passMax);
}

void StorageManager::saveSettings(const SystemSettings& settings) {
    m_prefs.putString("dev_name", settings.deviceName);
    m_prefs.putUInt("temp_int", settings.tempInterval);
    m_prefs.putUInt("srv_spd", settings.servoSpeed);
    m_prefs.putUInt("upd_int", settings.updateInterval);
    m_prefs.putFloat("cal_l", settings.calLeft);
    m_prefs.putFloat("cal_r", settings.calRight);
    
    // Also update WiFi if modified through settings
    m_prefs.putString("wifi_ssid", settings.wifiSSID);
    m_prefs.putString("wifi_pass", settings.wifiPass);
    
    logger.logWarning("System settings saved to NVS");
}

SystemSettings StorageManager::loadSettings() {
    SystemSettings settings;
    
    String ssid = m_prefs.getString("wifi_ssid", "");
    String pass = m_prefs.getString("wifi_pass", "");
    String name = m_prefs.getString("dev_name", "OpenGrill");
    
    strncpy(settings.wifiSSID, ssid.c_str(), sizeof(settings.wifiSSID) - 1);
    settings.wifiSSID[sizeof(settings.wifiSSID) - 1] = '\0';
    
    strncpy(settings.wifiPass, pass.c_str(), sizeof(settings.wifiPass) - 1);
    settings.wifiPass[sizeof(settings.wifiPass) - 1] = '\0';
    
    strncpy(settings.deviceName, name.c_str(), sizeof(settings.deviceName) - 1);
    settings.deviceName[sizeof(settings.deviceName) - 1] = '\0';
    
    settings.tempInterval = m_prefs.getUInt("temp_int", 1000);   // default 1s
    settings.servoSpeed = m_prefs.getUInt("srv_spd", 15);        // default 15ms/deg
    settings.updateInterval = m_prefs.getUInt("upd_int", 200);   // default 200ms
    settings.calLeft = m_prefs.getFloat("cal_l", 0.0f);          // default 0.0C offset
    settings.calRight = m_prefs.getFloat("cal_r", 0.0f);         // default 0.0C offset
    
    return settings;
}

void StorageManager::saveProfile(const char* key, const CookingProfile& profile) {
    m_prefs.putBytes(key, &profile, sizeof(CookingProfile));
    char logMsg[64];
    snprintf(logMsg, sizeof(logMsg), "Profile %s saved to NVS under key %s", profile.name, key);
    logger.logWarning(logMsg);
}

bool StorageManager::loadProfile(const char* key, CookingProfile& profile) {
    if (!m_prefs.isKey(key)) {
        return false;
    }
    size_t readBytes = m_prefs.getBytes(key, &profile, sizeof(CookingProfile));
    return readBytes == sizeof(CookingProfile);
}

void StorageManager::saveCalibration(float leftOffset, float rightOffset) {
    m_prefs.putFloat("cal_l", leftOffset);
    m_prefs.putFloat("cal_r", rightOffset);
    logger.logWarning("Calibration offsets saved to NVS");
}

void StorageManager::loadCalibration(float& leftOffset, float& rightOffset) {
    leftOffset = m_prefs.getFloat("cal_l", 0.0f);
    rightOffset = m_prefs.getFloat("cal_r", 0.0f);
}

void StorageManager::clearAll() {
    m_prefs.clear();
    logger.logWarning("All configuration keys cleared from NVS!");
}

uint32_t StorageManager::getMotorRuntime() {
    return m_prefs.getUInt("mot_rt", 0);
}

void StorageManager::addMotorRuntime(uint32_t ms) {
    uint32_t current = getMotorRuntime();
    m_prefs.putUInt("mot_rt", current + ms);
}

uint32_t StorageManager::getFanRuntime() {
    return m_prefs.getUInt("fan_rt", 0);
}

void StorageManager::addFanRuntime(uint32_t ms) {
    uint32_t current = getFanRuntime();
    m_prefs.putUInt("fan_rt", current + ms);
}

uint32_t StorageManager::getCooksCount() {
    return m_prefs.getUInt("cooks", 0);
}

void StorageManager::incrementCooksCount() {
    uint32_t current = getCooksCount();
    m_prefs.putUInt("cooks", current + 1);
}

uint32_t StorageManager::getLastCleaning() {
    return m_prefs.getUInt("last_cl", 0);
}

void StorageManager::setLastCleaning(uint32_t timestamp) {
    m_prefs.putUInt("last_cl", timestamp);
}

uint32_t StorageManager::getLastCalibration() {
    return m_prefs.getUInt("last_cal", 0);
}

void StorageManager::setLastCalibration(uint32_t timestamp) {
    m_prefs.putUInt("last_cal", timestamp);
}
