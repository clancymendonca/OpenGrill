#include "LiftController.h"
#include "Logger.h"

LiftController liftController;

LiftController::LiftController()
    : m_currentAngle(0.0f),
      m_targetAngle(0.0f),
      m_lastStepTime(0),
      m_movementStartTime(0),
      m_isMoving(false) {}

void LiftController::begin() {
    // Standard ESP32Servo attach (min pulse width 500us, max pulse width 2400us is standard for hobby servos)
    m_servo.attach(Pins::SERVO_LIFT, 500, 2400);
    
    // Default to Home (0 degrees)
    m_currentAngle = 0.0f;
    m_targetAngle = 0.0f;
    m_servo.write(0);
    m_isMoving = false;
}

void LiftController::update() {
    if (!m_isMoving) {
        return;
    }

    uint32_t now = millis();

    // Move the servo in 1-degree steps for smooth speed control
    if (now - m_lastStepTime >= Config::SERVO_SWEEP_SPEED) {
        m_lastStepTime = now;

        if (m_currentAngle < m_targetAngle) {
            m_currentAngle += 1.0f;
            if (m_currentAngle >= m_targetAngle) {
                m_currentAngle = m_targetAngle;
                m_isMoving = false;
            }
        } else if (m_currentAngle > m_targetAngle) {
            m_currentAngle -= 1.0f;
            if (m_currentAngle <= m_targetAngle) {
                m_currentAngle = m_targetAngle;
                m_isMoving = false;
            }
        }

        m_servo.write(static_cast<int>(m_currentAngle));

        if (!m_isMoving) {
            logger.logWarning("[LIFT] Servo arrived at target position.");
        }
    }
}

void LiftController::lift() {
    if (m_targetAngle != 90.0f) {
        m_targetAngle = 90.0f;
        m_isMoving = true;
        m_movementStartTime = millis();
        m_lastStepTime = millis();
        logger.logWarning("[LIFT] Command: LIFT (Target 90 degrees)");
    }
}

void LiftController::lower(float angle) {
    if (m_targetAngle != angle) {
        m_targetAngle = angle;
        m_isMoving = true;
        m_movementStartTime = millis();
        m_lastStepTime = millis();
        char logMsg[64];
        snprintf(logMsg, sizeof(logMsg), "[LIFT] Command: LOWER (Target %.1f degrees)", angle);
        logger.logWarning(logMsg);
    }
}

void LiftController::home() {
    if (m_targetAngle != 0.0f) {
        m_targetAngle = 0.0f;
        m_isMoving = true;
        m_movementStartTime = millis();
        m_lastStepTime = millis();
        logger.logWarning("[LIFT] Command: HOME (Target 0 degrees)");
    }
}

void LiftController::stop() {
    if (m_isMoving) {
        m_targetAngle = m_currentAngle;
        m_isMoving = false;
        logger.logError("[LIFT] Movement STOPPED immediately!");
    }
}

float LiftController::getCurrentAngle() const {
    return m_currentAngle;
}

float LiftController::getTargetAngle() const {
    return m_targetAngle;
}

bool LiftController::isMoving() const {
    return m_isMoving;
}

uint32_t LiftController::getMovementStartTime() const {
    return m_movementStartTime;
}
