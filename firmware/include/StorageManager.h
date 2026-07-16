#pragma once
#include <Arduino.h>
#include <Preferences.h>

/**
 * @brief System settings structure stored in JSON/NVS.
 */
struct SystemSettings {
    char wifiSSID[33];          ///< SSID of the target WiFi network (max 32 chars + null)
    char wifiPass[65];          ///< Password of the target WiFi network (max 64 chars + null)
    char deviceName[33];        ///< Name of this OpenGrill device (max 32 chars + null)
    uint32_t tempInterval;      ///< Interval between temperature reads in ms
    uint32_t servoSpeed;        ///< Sweep speed (ms/deg) of the servos
    uint32_t updateInterval;    ///< Interval between status updates/draws in ms
    float calLeft;              ///< Calibration offset for left temperature sensor in C
    float calRight;             ///< Calibration offset for right temperature sensor in C
};

/**
 * @brief Structure representing a cooking profile.
 */
struct CookingProfile {
    char name[16];              ///< Name of the profile (e.g. Chicken, Custom)
    uint32_t cookingTime;       ///< Total cooking duration in seconds
    uint32_t flipInterval;      ///< Flip interval in seconds
    float targetTemp;           ///< Target warning/cooking temperature in Celsius
    float cookingHeight;        ///< Angle target for lift servo (50 degrees typically)
};

/**
 * @brief Handles persistent storage of WiFi credentials, system settings, calibration, and profiles.
 * Wrapper around the ESP32 Preferences library (NVS).
 */
class StorageManager {
public:
    /**
     * @brief Construct a new StorageManager object.
     */
    StorageManager();

    /**
     * @brief Opens the NVS storage namespace.
     */
    void begin();

    /**
     * @brief Saves WiFi credentials to NVS.
     * @param ssid WiFi network SSID.
     * @param pass WiFi network password.
     */
    void saveWiFi(const char* ssid, const char* pass);

    /**
     * @brief Loads WiFi credentials from NVS.
     * @param ssid Buffer to store SSID.
     * @param ssidMax Size of the SSID buffer.
     * @param pass Buffer to store password.
     * @param passMax Size of the password buffer.
     */
    void loadWiFi(char* ssid, size_t ssidMax, char* pass, size_t passMax);

    /**
     * @brief Saves system configuration settings to NVS.
     * @param settings The SystemSettings struct to save.
     */
    void saveSettings(const SystemSettings& settings);

    /**
     * @brief Loads system configuration settings from NVS.
     * @return SystemSettings struct containing configuration.
     */
    SystemSettings loadSettings();

    /**
     * @brief Saves a cooking profile to NVS.
     * @param key NVS storage key prefix (e.g. "prof_cust").
     * @param profile The CookingProfile struct to save.
     */
    void saveProfile(const char* key, const CookingProfile& profile);

    /**
     * @brief Loads a cooking profile from NVS.
     * @param key NVS storage key prefix.
     * @param profile Reference to store the loaded profile.
     * @return true if successfully loaded, false if not found.
     */
    bool loadProfile(const char* key, CookingProfile& profile);

    /**
     * @brief Saves sensor calibrations.
     * @param leftOffset Calibration offset for Left sensor.
     * @param rightOffset Calibration offset for Right sensor.
     */
    void saveCalibration(float leftOffset, float rightOffset);

    /**
     * @brief Loads sensor calibrations.
     * @param leftOffset Reference to store Left offset.
     * @param rightOffset Reference to store Right offset.
     */
    void loadCalibration(float& leftOffset, float& rightOffset);

    /**
     * @brief Clears all keys in the storage namespace (factory reset).
     */
    void clearAll();

    // Maintenance Diagnostics Persistent Metrics
    uint32_t getMotorRuntime();
    void addMotorRuntime(uint32_t ms);
    
    uint32_t getFanRuntime();
    void addFanRuntime(uint32_t ms);
    
    uint32_t getCooksCount();
    void incrementCooksCount();
    
    uint32_t getLastCleaning();
    void setLastCleaning(uint32_t timestamp);
    
    uint32_t getLastCalibration();
    void setLastCalibration(uint32_t timestamp);

private:
    Preferences m_prefs;
};

extern StorageManager storageManager;
