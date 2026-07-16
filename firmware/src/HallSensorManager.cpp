#include "HallSensorManager.h"
#include "Logger.h"

HallSensorManager hallSensorManager;

HallSensorManager::HallSensorManager()
    : m_lastBottom(false),
      m_lastCook(false),
      m_lastTop(false),
      m_lastRotation(false) {}

void HallSensorManager::begin() {
    pinMode(Pins::HALL_BOTTOM, INPUT_PULLUP);
    pinMode(Pins::HALL_COOK, INPUT_PULLUP);
    pinMode(Pins::HALL_TOP, INPUT_PULLUP);
    pinMode(Pins::HALL_FLIP_OK, INPUT_PULLUP);
}

void HallSensorManager::update() {
    bool currentBottom = isAtBottom();
    bool currentCook = isAtCookingHeight();
    bool currentTop = isAtTop();
    bool currentRotation = isRotationComplete();

    // Log changes in sensor states for diagnostics
    if (currentBottom != m_lastBottom) {
        logger.logWarning(currentBottom ? "[HALL] Lift arrived at BOTTOM limit" : "[HALL] Lift left BOTTOM limit");
        m_lastBottom = currentBottom;
    }
    if (currentCook != m_lastCook) {
        logger.logWarning(currentCook ? "[HALL] Lift arrived at COOKING HEIGHT" : "[HALL] Lift left COOKING HEIGHT");
        m_lastCook = currentCook;
    }
    if (currentTop != m_lastTop) {
        logger.logWarning(currentTop ? "[HALL] Lift arrived at TOP limit" : "[HALL] Lift left TOP limit");
        m_lastTop = currentTop;
    }
    if (currentRotation != m_lastRotation) {
        logger.logWarning(currentRotation ? "[HALL] Rotation alignment COMPLETE" : "[HALL] Rotation alignment INCOMPLETE");
        m_lastRotation = currentRotation;
    }
}

bool HallSensorManager::readSensor(uint8_t pin) const {
    // Active-low: LOW indicates magnet detected
    return digitalRead(pin) == LOW;
}

bool HallSensorManager::isAtBottom() const {
    return readSensor(Pins::HALL_BOTTOM);
}

bool HallSensorManager::isAtCookingHeight() const {
    return readSensor(Pins::HALL_COOK);
}

bool HallSensorManager::isAtTop() const {
    return readSensor(Pins::HALL_TOP);
}

bool HallSensorManager::isRotationComplete() const {
    return readSensor(Pins::HALL_FLIP_OK);
}
