#pragma once
#include <Arduino.h>
#include <ESP32Servo.h>
#include "pins.h"
#include "config.h"

/**
 * @brief Simulates the grill lift mechanism using a Servo motor.
 * Controls position (0 = Bottom, 50 = Cooking Height, 90 = Top)
 * and sweeps the angle in a non-blocking manner.
 */
class LiftController {
public:
    /**
     * @brief Construct a new LiftController object.
     */
    LiftController();

    /**
     * @brief Attaches the servo to its GPIO pin and sets initial position.
     */
    void begin();

    /**
     * @brief Non-blocking updater. Sweeps the servo angle at Config::SERVO_SWEEP_SPEED.
     */
    void update();

    /**
     * @brief Commands the lift to move to the top position (90 degrees).
     */
    void lift();

    /**
     * @brief Commands the lift to move to the cooking height.
     * @param angle The target angle (defaults to 50.0).
     */
    void lower(float angle = 50.0f);

    /**
     * @brief Commands the lift to move to the bottom/home position (0 degrees).
     */
    void home();

    /**
     * @brief Instantly stops movement by setting the target angle to the current angle.
     */
    void stop();

    /**
     * @brief Gets the current simulated angle of the lift servo.
     * @return Angle in degrees (0.0 to 90.0).
     */
    float getCurrentAngle() const;

    /**
     * @brief Gets the target angle the servo is moving toward.
     * @return Target angle in degrees.
     */
    float getTargetAngle() const;

    /**
     * @brief Checks if the lift mechanism is currently in motion.
     * @return true if moving.
     */
    bool isMoving() const;

    /**
     * @brief Gets the timestamp when the current movement was initiated.
     * @return Uptime in milliseconds.
     */
    uint32_t getMovementStartTime() const;

private:
    Servo m_servo;                  ///< ESP32Servo instance
    float m_currentAngle;           ///< Current simulated angle of the lift
    float m_targetAngle;            ///< Target angle commanded
    uint32_t m_lastStepTime;        ///< Timestamp of the last sweep increment
    uint32_t m_movementStartTime;   ///< Timestamp when movement began (for timeout checking)
    bool m_isMoving;                ///< True if currently sweeping
};

extern LiftController liftController;
