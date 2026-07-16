#pragma once
#include <Arduino.h>
#include <ESP32Servo.h>
#include "pins.h"
#include "config.h"

/**
 * @brief Simulates the grill rotation (flip) mechanism using a Servo motor.
 * Positions: 0 degrees (normal) and 180 degrees (flipped).
 * Handles the sequence: Rotate -> Wait -> Return to home.
 */
class FlipController {
public:
    /**
     * @brief Construct a new FlipController object.
     */
    FlipController();

    /**
     * @brief Attaches the flip servo to its GPIO pin and sets it to 0 degrees.
     */
    void begin();

    /**
     * @brief Non-blocking updater. Handles the Rotate -> Wait -> Return sequence.
     */
    void update();

    /**
     * @brief Triggers the flip sequence.
     */
    void flip();

    /**
     * @brief Aborts and immediately commands the flip mechanism to return to 0 degrees.
     */
    void reset();

    /**
     * @brief Stops all movement immediately.
     */
    void stop();

    /**
     * @brief Verifies if the flip mechanism is safely back at its home/0-degree position.
     * @return true if home and stationary, false otherwise.
     */
    bool verifyPosition() const;

    /**
     * @brief Gets the current simulated angle of the flip servo.
     * @return Angle in degrees (0.0 to 180.0).
     */
    float getCurrentAngle() const;

    /**
     * @brief Checks if a flip sequence is currently active.
     * @return true if flipping.
     */
    bool isFlipping() const;

    /**
     * @brief Gets the timestamp when the current movement was initiated.
     * @return Uptime in milliseconds.
     */
    uint32_t getMovementStartTime() const;

private:
    Servo m_servo;                  ///< ESP32Servo instance for flip mechanism

    enum class FlipState {
        IDLE,                       ///< Stationary at 0 degrees
        ROTATING_TO_FLIP,           ///< Sweeping from 0 to 180 degrees
        WAITING,                    ///< Holding at 180 degrees
        ROTATING_TO_RESET           ///< Sweeping from 180 to 0 degrees
    };

    FlipState m_state;              ///< Current state in the flip sequence
    float m_currentAngle;           ///< Current simulated angle of the servo
    float m_targetAngle;            ///< Target angle commanded
    uint32_t m_lastStepTime;        ///< Timestamp of last sweep increment
    uint32_t m_waitStartTime;       ///< Timestamp when hold/wait phase began
    uint32_t m_movementStartTime;   ///< Timestamp when movement began (for safety timeout)
};

extern FlipController flipController;
