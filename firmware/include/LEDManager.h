#pragma once

#include "pins.h"
#include "config.h"

/**
 * @brief Represents the operational states of the OpenGrill system.
 * Maps directly to LED indicators and behaviors.
 */
enum class LEDState {
    BOOT,      ///< Startup sequence active
    READY,     ///< Idle, within safe range, not cooking
    COOKING,   ///< Active cooking, normal range
    WARNING,   ///< Warning threshold exceeded or one sensor failed
    ERROR      ///< Critical error (e.g., both sensors failed)
};

/**
 * @brief Non-blocking manager for the RGB Status LED.
 * Handles state transitions and blink patterns using millis() timers.
 */
class LEDManager {
public:
    /**
     * @brief Construct a new LEDManager object.
     */
    LEDManager();

    /**
     * @brief Initializes GPIO pins for the Red, Green, and Blue channels.
     */
    void begin();

    /**
     * @brief Transitions the LED manager to a new state.
     * @param state The target state.
     */
    void setState(LEDState state);

    /**
     * @brief Gets the current LED state.
     * @return The current state.
     */
    LEDState getState() const;

    /**
     * @brief Non-blocking updates. Toggles blinking patterns based on millis() timers.
     */
    void update();

private:
    LEDState m_currentState;        ///< Current operational state of the LED
    uint32_t m_lastBlinkTime;       ///< Last timestamp when the LED state was toggled
    bool m_blinkOn;                 ///< Toggle state for blinking patterns

    /**
     * @brief Sets raw duty cycle or state for the RGB channels (Common Cathode assumed).
     * @param red Intensity of Red channel (0-255)
     * @param green Intensity of Green channel (0-255)
     * @param blue Intensity of Blue channel (0-255)
     */
    void setColor(uint8_t red, uint8_t green, uint8_t blue);
};

// Extern declaration for global access
extern LEDManager led;
