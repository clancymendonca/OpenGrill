#include "JSONManager.h"
#include <ArduinoJson.h>

JSONManager jsonManager;

JSONManager::JSONManager() {}

String JSONManager::serializeStatus(const char* deviceName, const char* stateStr, 
                                   float leftTemp, float rightTemp, float avgTemp, 
                                   const char* liftStr, float flipAngle, const char* wifiStatus) {
    JsonDocument doc;
    doc["device"] = deviceName;
    doc["state"] = stateStr;
    doc["leftTemp"] = leftTemp;
    doc["rightTemp"] = rightTemp;
    doc["average"] = avgTemp;
    doc["lift"] = liftStr;
    doc["flip"] = static_cast<int>(flipAngle);
    doc["wifi"] = wifiStatus;
    
    String output;
    serializeJson(doc, output);
    return output;
}

String JSONManager::serializeSettings(const SystemSettings& settings) {
    JsonDocument doc;
    doc["wifiSSID"] = settings.wifiSSID;
    doc["wifiPass"] = settings.wifiPass;
    doc["deviceName"] = settings.deviceName;
    doc["tempInterval"] = settings.tempInterval;
    doc["servoSpeed"] = settings.servoSpeed;
    doc["updateInterval"] = settings.updateInterval;
    doc["calLeft"] = settings.calLeft;
    doc["calRight"] = settings.calRight;
    
    String output;
    serializeJson(doc, output);
    return output;
}

bool JSONManager::deserializeSettings(const String& json, SystemSettings& settings) {
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, json);
    if (error) {
        return false;
    }
    
    if (doc.containsKey("wifiSSID")) {
        strncpy(settings.wifiSSID, doc["wifiSSID"].as<const char*>(), sizeof(settings.wifiSSID) - 1);
        settings.wifiSSID[sizeof(settings.wifiSSID) - 1] = '\0';
    }
    if (doc.containsKey("wifiPass")) {
        strncpy(settings.wifiPass, doc["wifiPass"].as<const char*>(), sizeof(settings.wifiPass) - 1);
        settings.wifiPass[sizeof(settings.wifiPass) - 1] = '\0';
    }
    if (doc.containsKey("deviceName")) {
        strncpy(settings.deviceName, doc["deviceName"].as<const char*>(), sizeof(settings.deviceName) - 1);
        settings.deviceName[sizeof(settings.deviceName) - 1] = '\0';
    }
    if (doc.containsKey("tempInterval")) {
        settings.tempInterval = doc["tempInterval"].as<uint32_t>();
    }
    if (doc.containsKey("servoSpeed")) {
        settings.servoSpeed = doc["servoSpeed"].as<uint32_t>();
    }
    if (doc.containsKey("updateInterval")) {
        settings.updateInterval = doc["updateInterval"].as<uint32_t>();
    }
    if (doc.containsKey("calLeft")) {
        settings.calLeft = doc["calLeft"].as<float>();
    }
    if (doc.containsKey("calRight")) {
        settings.calRight = doc["calRight"].as<float>();
    }
    
    return true;
}

String JSONManager::serializeProfile(const CookingProfile& profile) {
    JsonDocument doc;
    doc["name"] = profile.name;
    doc["cookingTime"] = profile.cookingTime;
    doc["flipInterval"] = profile.flipInterval;
    doc["targetTemp"] = profile.targetTemp;
    doc["cookingHeight"] = profile.cookingHeight;
    
    String output;
    serializeJson(doc, output);
    return output;
}

bool JSONManager::deserializeProfile(const String& json, CookingProfile& profile) {
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, json);
    if (error) {
        return false;
    }
    
    if (doc.containsKey("name")) {
        strncpy(profile.name, doc["name"].as<const char*>(), sizeof(profile.name) - 1);
        profile.name[sizeof(profile.name) - 1] = '\0';
    }
    if (doc.containsKey("cookingTime")) {
        profile.cookingTime = doc["cookingTime"].as<uint32_t>();
    }
    if (doc.containsKey("flipInterval")) {
        profile.flipInterval = doc["flipInterval"].as<uint32_t>();
    }
    if (doc.containsKey("targetTemp")) {
        profile.targetTemp = doc["targetTemp"].as<float>();
    }
    if (doc.containsKey("cookingHeight")) {
        profile.cookingHeight = doc["cookingHeight"].as<float>();
    }
    
    return true;
}
