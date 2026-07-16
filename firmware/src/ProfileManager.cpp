#include "ProfileManager.h"
#include "Logger.h"

ProfileManager profileManager;

ProfileManager::ProfileManager() {}

void ProfileManager::begin() {
    // 1. Initialize default values
    loadDefaultPresets();

    // 2. Load custom profile from storage if it exists, otherwise write default custom profile
    if (!storageManager.loadProfile("prof_custom", m_custom)) {
        storageManager.saveProfile("prof_custom", m_custom);
    }
    
    // Check if other profiles have been overridden in NVS
    storageManager.loadProfile("prof_chicken", m_chicken);
    storageManager.loadProfile("prof_fish", m_fish);
    storageManager.loadProfile("prof_paneer", m_paneer);
    storageManager.loadProfile("prof_vegetables", m_vegetables);

    // Set default active profile
    m_activeProfile = m_chicken;
    logger.logWarning("ProfileManager initialized (Default: Chicken)");
}

void ProfileManager::loadDefaultPresets() {
    // Chicken
    strncpy(m_chicken.name, "Chicken", sizeof(m_chicken.name) - 1);
    m_chicken.name[sizeof(m_chicken.name) - 1] = '\0';
    m_chicken.cookingTime = 24;      // 24s total
    m_chicken.flipInterval = 12;     // flip at 12s
    m_chicken.targetTemp = 75.0f;
    m_chicken.cookingHeight = 50.0f;

    // Fish
    strncpy(m_fish.name, "Fish", sizeof(m_fish.name) - 1);
    m_fish.name[sizeof(m_fish.name) - 1] = '\0';
    m_fish.cookingTime = 16;         // 16s total
    m_fish.flipInterval = 8;         // flip at 8s
    m_fish.targetTemp = 60.0f;
    m_fish.cookingHeight = 45.0f;

    // Paneer
    strncpy(m_paneer.name, "Paneer", sizeof(m_paneer.name) - 1);
    m_paneer.name[sizeof(m_paneer.name) - 1] = '\0';
    m_paneer.cookingTime = 12;       // 12s total
    m_paneer.flipInterval = 6;       // flip at 6s
    m_paneer.targetTemp = 50.0f;
    m_paneer.cookingHeight = 40.0f;

    // Vegetables
    strncpy(m_vegetables.name, "Vegetables", sizeof(m_vegetables.name) - 1);
    m_vegetables.name[sizeof(m_vegetables.name) - 1] = '\0';
    m_vegetables.cookingTime = 10;   // 10s total
    m_vegetables.flipInterval = 5;   // flip at 5s
    m_vegetables.targetTemp = 55.0f;
    m_vegetables.cookingHeight = 55.0f;

    // Custom (Initially clone of Chicken but named Custom)
    strncpy(m_custom.name, "Custom", sizeof(m_custom.name) - 1);
    m_custom.name[sizeof(m_custom.name) - 1] = '\0';
    m_custom.cookingTime = 30;       // 30s total
    m_custom.flipInterval = 15;      // flip at 15s
    m_custom.targetTemp = 70.0f;
    m_custom.cookingHeight = 50.0f;
}

bool ProfileManager::selectProfile(const char* name) {
    if (strcasecmp(name, "Chicken") == 0) {
        m_activeProfile = m_chicken;
    } else if (strcasecmp(name, "Fish") == 0) {
        m_activeProfile = m_fish;
    } else if (strcasecmp(name, "Paneer") == 0) {
        m_activeProfile = m_paneer;
    } else if (strcasecmp(name, "Vegetables") == 0) {
        m_activeProfile = m_vegetables;
    } else if (strcasecmp(name, "Custom") == 0) {
        m_activeProfile = m_custom;
    } else {
        return false;
    }
    
    char logMsg[64];
    snprintf(logMsg, sizeof(logMsg), "Profile Loaded: %s", m_activeProfile.name);
    logger.logWarning(logMsg);
    return true;
}

CookingProfile ProfileManager::getActiveProfile() const {
    return m_activeProfile;
}

CookingProfile ProfileManager::getProfile(const char* name) const {
    if (strcasecmp(name, "Chicken") == 0) return m_chicken;
    if (strcasecmp(name, "Fish") == 0) return m_fish;
    if (strcasecmp(name, "Paneer") == 0) return m_paneer;
    if (strcasecmp(name, "Vegetables") == 0) return m_vegetables;
    return m_custom; // Fallback to Custom
}

bool ProfileManager::updateProfile(const char* name, const CookingProfile& profile) {
    bool found = false;
    if (strcasecmp(name, "Chicken") == 0) {
        m_chicken = profile;
        storageManager.saveProfile("prof_chicken", m_chicken);
        found = true;
    } else if (strcasecmp(name, "Fish") == 0) {
        m_fish = profile;
        storageManager.saveProfile("prof_fish", m_fish);
        found = true;
    } else if (strcasecmp(name, "Paneer") == 0) {
        m_paneer = profile;
        storageManager.saveProfile("prof_paneer", m_paneer);
        found = true;
    } else if (strcasecmp(name, "Vegetables") == 0) {
        m_vegetables = profile;
        storageManager.saveProfile("prof_vegetables", m_vegetables);
        found = true;
    } else if (strcasecmp(name, "Custom") == 0) {
        m_custom = profile;
        storageManager.saveProfile("prof_custom", m_custom);
        found = true;
    }

    if (found) {
        // If we updated the currently active profile, update active profile pointer
        if (strcasecmp(m_activeProfile.name, name) == 0) {
            m_activeProfile = profile;
        }
        logger.logWarning("Settings Changed: Cooking profile updated");
        return true;
    }
    return false;
}
