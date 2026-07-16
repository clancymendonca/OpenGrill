#include "FlipController.h"
#include "Logger.h"

FlipController flipController;

FlipController::FlipController()
    : m_state(FlipState::IDLE),
      m_currentAngle(0.0f),
      m_targetAngle(0.0f),
      m_lastStepTime(0),
      m_waitStartTime(0),
      m_movementStartTime(0) {}

void FlipController::begin() {
    m_servo.attach(Pins::SERVO_FLIP, 500, 2400);
    m_currentAngle = 0.0f;
    m_targetAngle = 0.0f;
    m_servo.write(0);
    m_state = FlipState::IDLE;
}

void FlipController::update() {
    uint32_t now = millis();

    switch (m_state) {
        case FlipState::IDLE:
            break;

        case FlipState::ROTATING_TO_FLIP:
            if (now - m_lastStepTime >= Config::SERVO_SWEEP_SPEED) {
                m_lastStepTime = now;
                // Increment angle (using 2-degree increments to move 180 degrees in a reasonable ~1.3s)
                m_currentAngle += 2.0f;
                if (m_currentAngle >= 180.0f) {
                    m_currentAngle = 180.0f;
                    m_state = FlipState::WAITING;
                    m_waitStartTime = now;
                    logger.logWarning("[FLIP] Servo reached 180 degrees. Holding...");
                }
                m_servo.write(static_cast<int>(m_currentAngle));
            }
            break;

        case FlipState::WAITING:
            if (now - m_waitStartTime >= Config::FLIP_HOLD_DURATION) {
                m_state = FlipState::ROTATING_TO_RESET;
                m_targetAngle = 0.0f;
                m_lastStepTime = now;
                logger.logWarning("[FLIP] Hold duration complete. Returning to 0 degrees...");
            }
            break;

        case FlipState::ROTATING_TO_RESET:
            if (now - m_lastStepTime >= Config::SERVO_SWEEP_SPEED) {
                m_lastStepTime = now;
                m_currentAngle -= 2.0f;
                if (m_currentAngle <= 0.0f) {
                    m_currentAngle = 0.0f;
                    m_state = FlipState::IDLE;
                    logger.logWarning("[FLIP] Flip sequence complete. Back to 0 degrees.");
                }
                m_servo.write(static_cast<int>(m_currentAngle));
            }
            break;
    }
}

void FlipController::flip() {
    if (m_state == FlipState::IDLE) {
        m_state = FlipState::ROTATING_TO_FLIP;
        m_targetAngle = 180.0f;
        m_movementStartTime = millis();
        m_lastStepTime = millis();
        logger.logWarning("[FLIP] Command: START FLIP");
    }
}

void FlipController::reset() {
    if (m_state != FlipState::IDLE) {
        m_state = FlipState::ROTATING_TO_RESET;
        m_targetAngle = 0.0f;
        m_lastStepTime = millis();
        logger.logWarning("[FLIP] Resetting flip servo to 0 degrees.");
    }
}

void FlipController::stop() {
    if (m_state != FlipState::IDLE) {
        m_targetAngle = m_currentAngle;
        m_state = FlipState::IDLE;
        logger.logError("[FLIP] Movement STOPPED immediately!");
    }
}

bool FlipController::verifyPosition() const {
    // Verified safe (at 0 degrees) if state is IDLE and current angle is 0
    return m_state == FlipState::IDLE && m_currentAngle == 0.0f;
}

float FlipController::getCurrentAngle() const {
    return m_currentAngle;
}

bool FlipController::isFlipping() const {
    return m_state != FlipState::IDLE;
}

uint32_t FlipController::getMovementStartTime() const {
    return m_movementStartTime;
}
