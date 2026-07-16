#pragma once
#include <Arduino.h>
#include "StorageManager.h" // For structures: SystemSettings and CookingProfile

/**
 * @brief Manages JSON serialization and deserialization for API responses and configurations.
 */
class JSONManager {
public:
    /**
     * @brief Construct a new JSONManager object.
     */
    JSONManager();

    /**
     * @brief Formats the current system status into a JSON string.
     * @param deviceName Name of the BBQ controller.
     * @param stateStr Current state string representation.
     * @param leftTemp Temperature of left sensor in C.
     * @param rightTemp Temperature of right sensor in C.
     * @param avgTemp Calculated average temperature in C.
     * @param liftStr State of the lift mechanism ("LOW", "MID", "HIGH", or moving angle).
     * @param flipAngle Current angle of flip servo.
     * @param wifiStatus Current WiFi status string ("CONNECTED", "AP_MODE", or "DISCONNECTED").
     * @return String JSON representation.
     */
    String serializeStatus(const char* deviceName, const char* stateStr, 
                           float leftTemp, float rightTemp, float avgTemp, 
                           const char* liftStr, float flipAngle, const char* wifiStatus);

    /**
     * @brief Converts SystemSettings configuration to a JSON string.
     * @param settings The SystemSettings struct to serialize.
     * @return String JSON representation of settings.
     */
    String serializeSettings(const SystemSettings& settings);

    /**
     * @brief Parses a JSON string to populate a SystemSettings structure.
     * @param json JSON input string.
     * @param settings Reference to target SystemSettings struct.
     * @return true if deserialization succeeded, false otherwise.
     */
    bool deserializeSettings(const String& json, SystemSettings& settings);

    /**
     * @brief Converts a CookingProfile to a JSON string.
     * @param profile The CookingProfile to serialize.
     * @return String JSON representation of the profile.
     */
    String serializeProfile(const CookingProfile& profile);

    /**
     * @brief Parses a JSON string to populate a CookingProfile structure.
     * @param json JSON input string.
     * @param profile Reference to target CookingProfile struct.
     * @return true if deserialization succeeded, false otherwise.
     */
    bool deserializeProfile(const String& json, CookingProfile& profile);
};

extern JSONManager jsonManager;
