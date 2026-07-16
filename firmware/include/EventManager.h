#pragma once
#include <Arduino.h>

/**
 * @brief Manages routing of critical events to the cloud via MQTT for user push notifications.
 * Automatically saves events to the offline disk cache if the network link is down.
 */
class EventManager {
public:
    /**
     * @brief Construct a new EventManager object.
     */
    EventManager();

    /**
     * @brief Initializes event logging systems.
     */
    void begin();

    /**
     * @brief Formats and publishes an alert event to the cloud.
     * @param eventName Name of the event (e.g. "Cooking Started", "Motor Jam").
     * @param details Optional context or error logs.
     */
    void triggerEvent(const char* eventName, const char* details = "");
};

extern EventManager eventManager;
