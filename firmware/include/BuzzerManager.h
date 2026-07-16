#pragma once

#include "pins.h"
#include "config.h"

/**
 * @brief Represents the active buzzer patterns.
 */
enum class BuzzerPattern {
    NONE,
    STARTUP,
    SUCCESS,
    WARNING,
    ERROR
};

/**
 * @brief Non-blocking manager for the Active Buzzer.
 * Plays distinct sound cues using a step-based duration scheduler.
 */
class BuzzerManager {
public:
    /**
     * @brief Construct a new BuzzerManager object.
     */
    BuzzerManager();

    /**
     * @brief Initializes the buzzer GPIO pin.
     */
    void begin();

    /**
     * @brief Plays the startup sound cue (rapid triple chirp, non-blocking).
     */
    void startup();

    /**
     * @brief Plays the warning alarm pattern (repeating intermediate beep).
     */
    void warning();

    /**
     * @brief Plays the error alarm pattern (rapid repeating beep).
     */
    void error();

    /**
     * @brief Plays the success sound cue (double beep, non-blocking).
     */
    void success();

    /**
     * @brief Stops any active sound pattern and silences the buzzer.
     */
    void stop();

    /**
     * @brief Non-blocking updates. Processes the active beep sequence.
     */
    void update();

private:
    BuzzerPattern m_currentPattern; ///< The currently active buzzer pattern
    uint8_t m_currentStep;          ///< The current index in the active pattern steps
    uint32_t m_stepStartTime;       ///< Uptime when the current beep step started
    bool m_loop;                    ///< Whether the current pattern should repeat indefinitely

    static constexpr uint8_t MAX_STEPS = 12; ///< Maximum steps per pattern
    uint16_t m_steps[MAX_STEPS];             ///< Array storing duration in ms for each step (alternating ON/OFF)
    uint8_t m_totalSteps;                   ///< Total steps in the loaded pattern

    /**
     * @brief Internal helper to configure and initiate a pattern.
     * @param steps Pointer to array of step durations (in ms).
     * @param count Number of steps in the pattern.
     * @param loop True if the pattern should repeat from step 0.
     * @param pattern Type of pattern being loaded.
     */
    void playPattern(const uint16_t* steps, uint8_t count, bool loop, BuzzerPattern pattern);
};

// Extern declaration for global access
extern BuzzerManager buzzer;
