#pragma once
#include <Arduino.h>
#include "StorageManager.h" // For CookingProfile struct

/**
 * @brief Manages preset and custom cooking profiles (Chicken, Fish, Paneer, Vegetables, Custom).
 * Keeps track of parameters like Target Temperature, Cooking Time, Flip Interval, and Cooking Height.
 */
class ProfileManager {
public:
    /**
     * @brief Construct a new ProfileManager object.
     */
    ProfileManager();

    /**
     * @brief Initializes profile settings (loads custom profiles from NVS if available).
     */
    void begin();

    /**
     * @brief Selects the active cooking profile by name.
     * @param name Name of the profile to select (case-insensitive).
     * @return true if profile found and selected, false otherwise.
     */
    bool selectProfile(const char* name);

    /**
     * @brief Gets the currently active cooking profile.
     * @return CookingProfile struct.
     */
    CookingProfile getActiveProfile() const;

    /**
     * @brief Retrieves a specific profile definition by name.
     * @param name Name of the profile.
     * @return CookingProfile struct.
     */
    CookingProfile getProfile(const char* name) const;

    /**
     * @brief Updates the properties of a profile (primarily Custom, but can update others).
     * Saves updated profile to NVS if it is the Custom profile.
     * @param name Name of the profile to update.
     * @param profile The new profile parameters.
     * @return true if successful, false otherwise.
     */
    bool updateProfile(const char* name, const CookingProfile& profile);

private:
    CookingProfile m_activeProfile;     ///< The currently active profile settings
    CookingProfile m_chicken;           ///< Preset profile: Chicken
    CookingProfile m_fish;              ///< Preset profile: Fish
    CookingProfile m_paneer;            ///< Preset profile: Paneer
    CookingProfile m_vegetables;        ///< Preset profile: Vegetables
    CookingProfile m_custom;            ///< Custom user-defined profile (persisted)

    /**
     * @brief Loads preset default values.
     */
    void loadDefaultPresets();
};

extern ProfileManager profileManager;
