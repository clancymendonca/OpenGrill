#include "SafetyManager.h"
#include "ButtonManager.h"
#include "TemperatureManager.h"
#include "LiftController.h"
#include "FlipController.h"
#include "HallSensorManager.h"
#include "Logger.h"
#include "EventManager.h"
#include "SessionManager.h"

SafetyManager safetyManager;

SafetyManager::SafetyManager() : m_hasFault(false), m_faultMessage("OK") {}

void SafetyManager::begin() {
    m_hasFault = false;
    m_faultMessage = "OK";
}

void SafetyManager::update() {
    // 1. Monitor Emergency Stop Button (Primary Safety Check)
    if (buttonManager.isEstopActive()) {
        if (!m_hasFault || strcmp(m_faultMessage, "E-STOP ACTIVE") != 0) {
            m_hasFault = true;
            m_faultMessage = "E-STOP ACTIVE";
            liftController.stop();
            flipController.stop();
            logger.logError("[SAFETY] Emergency Stop Button active! Disabling mechanisms.");
        }
        return; // E-Stop takes absolute priority
    }

    // 2. Monitor Temperature Sensor failure (if both fail, shut down)
    if (millis() >= Config::SYSTEM_BOOT_DURATION) {
        if (!temperature.isLeftConnected() && !temperature.isRightConnected()) {
            if (!m_hasFault) {
                m_hasFault = true;
                m_faultMessage = "TEMP SENSOR FAIL";
                liftController.stop();
                flipController.stop();
                logger.logError("[SAFETY] Both temperature sensors failed! Safety shutdown triggered.");
            }
            return;
        }
    }

    // 3. Monitor Lift Movement and Hall Sensor Timeouts
    if (liftController.isMoving()) {
        uint32_t elapsed = millis() - liftController.getMovementStartTime();
        if (elapsed > Config::SERVO_TIMEOUT) {
            float target = liftController.getTargetAngle();
            bool failed = false;

            // Verify if the target Hall sensor has failed to trigger in time
            if (target == 90.0f && !hallSensorManager.isAtTop()) {
                failed = true;
            } else if (target == 50.0f && !hallSensorManager.isAtCookingHeight()) {
                failed = true;
            } else if (target == 0.0f && !hallSensorManager.isAtBottom()) {
                failed = true;
            }

            if (failed) {
                m_hasFault = true;
                m_faultMessage = "LIFT TIMEOUT";
                liftController.stop();
                logger.logError("[SAFETY] Lift mechanism timed out! Target sensor did not trigger.");
                return;
            }
        }
    }

    // 4. Monitor Flip Mechanism Timeouts
    if (flipController.isFlipping()) {
        uint32_t elapsed = millis() - flipController.getMovementStartTime();
        // Timeout includes transit time + the hold wait duration
        if (elapsed > (Config::SERVO_TIMEOUT + Config::FLIP_HOLD_DURATION)) {
            m_hasFault = true;
            m_faultMessage = "FLIP TIMEOUT";
            flipController.stop();
            logger.logError("[SAFETY] Flip mechanism timed out! Did not return to home.");
            return;
        }
    }

    // 5. Monitor Single Sensor Failures & Temperature Warnings
    if (millis() >= Config::SYSTEM_BOOT_DURATION) {
        static bool leftFailLatch = false;
        static bool rightFailLatch = false;
        static bool tempWarningLatch = false;

        // Check Left Sensor Disconnection
        if (!temperature.isLeftConnected()) {
            if (!leftFailLatch) {
                leftFailLatch = true;
                eventManager.triggerEvent("Sensor Failure", "Left temperature sensor disconnected");
                sessionManager.incrementWarningCount();
            }
        } else {
            leftFailLatch = false;
        }

        // Check Right Sensor Disconnection
        if (!temperature.isRightConnected()) {
            if (!rightFailLatch) {
                rightFailLatch = true;
                eventManager.triggerEvent("Sensor Failure", "Right temperature sensor disconnected");
                sessionManager.incrementWarningCount();
            }
        } else {
            rightFailLatch = false;
        }

        // Check Warning Temp Threshold Exceeded
        float avgTemp = temperature.getAverageTemp();
        if (avgTemp != Config::TEMP_ERROR_VAL && avgTemp >= Config::TEMP_WARNING_MAX) {
            if (!tempWarningLatch) {
                tempWarningLatch = true;
                eventManager.triggerEvent("Temperature Warning", "Grill exceeded safety warning threshold");
                sessionManager.incrementWarningCount();
            }
        } else {
            tempWarningLatch = false;
        }
    }
}

bool SafetyManager::hasSafetyFault() const {
    return m_hasFault;
}

const char* SafetyManager::getFaultMessage() const {
    return m_faultMessage;
}

void SafetyManager::clearFault() {
    if (m_hasFault) {
        // Only allow clearing if the Estop is actually released
        if (buttonManager.isEstopActive()) {
            logger.logError("[SAFETY] Cannot clear fault: Emergency Stop is still active!");
            return;
        }

        // Only allow clearing if temperature sensors are functional
        if (!temperature.isLeftConnected() && !temperature.isRightConnected()) {
            logger.logError("[SAFETY] Cannot clear fault: Temperature sensors still failing!");
            return;
        }

        m_hasFault = false;
        m_faultMessage = "OK";
        logger.logWarning("[SAFETY] Safety fault cleared. System restoring.");
    }
}
