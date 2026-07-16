#pragma once
#include <Arduino.h>
#include "pins.h"
#include "config.h"

/**
 * @brief Manages button debouncing for 4 push buttons.
 * Detects edge changes (presses) in a non-blocking way using millis().
 */
class ButtonManager {
public:
    /**
     * @brief Construct a new ButtonManager object.
     */
    ButtonManager();

    /**
     * @brief Initializes GPIO pins for the buttons as pull-ups or standard inputs.
     */
    void begin();

    /**
     * @brief Reads all buttons and debounces them.
     */
    void update();

    /**
     * @brief Checks if the Start button has been pressed (rising edge/latch).
     * Clears the press flag after reading.
     * @return true if pressed, false otherwise.
     */
    bool isStartPressed();

    /**
     * @brief Checks if the Lift button has been pressed.
     * Clears the press flag after reading.
     * @return true if pressed, false otherwise.
     */
    bool isLiftPressed();

    /**
     * @brief Checks if the Flip button has been pressed.
     * Clears the press flag after reading.
     * @return true if pressed, false otherwise.
     */
    bool isFlipPressed();

    /**
     * @brief Checks if the Emergency Stop button has been pressed.
     * Clears the press flag after reading.
     * @return true if pressed, false otherwise.
     */
    bool isEstopPressed();

    /**
     * @brief Checks the current debounced state of the Emergency Stop button.
     * @return true if the Emergency Stop button is currently held down, false otherwise.
     */
    bool isEstopActive() const;

private:
    struct Button {
        uint8_t pin;             ///< GPIO pin number
        bool pullUp;             ///< Whether to use internal pull-up
        bool lastRawState;       ///< Last raw pin reading
        bool debouncedState;     ///< Current debounced state
        uint32_t lastDebounceTime; ///< Time of last state change
        bool wasPressed;         ///< Latched press indicator
    };

    Button m_startBtn;
    Button m_liftBtn;
    Button m_flipBtn;
    Button m_estopBtn;

    /**
     * @brief Debounces a single button.
     * @param btn Reference to the Button struct.
     */
    void debounceButton(Button& btn);
};

extern ButtonManager buttonManager;
