#include "TemperatureManager.h"

TemperatureManager temperature;

TemperatureManager::TemperatureManager()
    : m_oneWireL(Pins::TEMP_SENSOR_L),
      m_sensorsL(&m_oneWireL),
      m_oneWireR(Pins::TEMP_SENSOR_R),
      m_sensorsR(&m_oneWireR),
      m_leftTemp(Config::TEMP_ERROR_VAL),
      m_rightTemp(Config::TEMP_ERROR_VAL),
      m_state(ReadState::IDLE),
      m_lastRequestTime(0),
      m_lastUpdateTime(0) {}

void TemperatureManager::begin() {
    m_sensorsL.begin();
    m_sensorsR.begin();

    // Disable blocking wait in DallasTemperature. 
    // This allows the main thread to run smoothly while sensors do conversion.
    m_sensorsL.setWaitForConversion(false);
    m_sensorsR.setWaitForConversion(false);

    m_leftTemp = Config::TEMP_ERROR_VAL;
    m_rightTemp = Config::TEMP_ERROR_VAL;
    m_state = ReadState::IDLE;
}

void TemperatureManager::update() {
    uint32_t now = millis();

    switch (m_state) {
        case ReadState::IDLE:
            // Check if it's time to request a new temperature sample
            if (now - m_lastUpdateTime >= Config::TEMP_UPDATE_INTERVAL || m_lastUpdateTime == 0) {
                requestConversions();
            }
            break;

        case ReadState::CONVERSION_PENDING:
            // DS18B20 12-bit conversion takes up to 750ms. Wait 800ms to be safe.
            if (now - m_lastRequestTime >= 800) {
                readSensors();
            }
            break;
    }
}

void TemperatureManager::requestConversions() {
    m_sensorsL.requestTemperatures();
    m_sensorsR.requestTemperatures();
    
    m_lastRequestTime = millis();
    m_state = ReadState::CONVERSION_PENDING;
}

void TemperatureManager::readSensors() {
    float tempL = m_sensorsL.getTempCByIndex(0);
    float tempR = m_sensorsR.getTempCByIndex(0);

    // DallasTemperature returns DEVICE_DISCONNECTED_C (-127.0) if sensor is not connected.
    if (tempL == DEVICE_DISCONNECTED_C || tempL < -55.0f || tempL > 150.0f) {
        m_leftTemp = Config::TEMP_ERROR_VAL;
    } else {
        m_leftTemp = tempL;
    }

    if (tempR == DEVICE_DISCONNECTED_C || tempR < -55.0f || tempR > 150.0f) {
        m_rightTemp = Config::TEMP_ERROR_VAL;
    } else {
        m_rightTemp = tempR;
    }

    m_lastUpdateTime = millis();
    m_state = ReadState::IDLE;
}

float TemperatureManager::getLeftTemp() const {
    return m_leftTemp;
}

float TemperatureManager::getRightTemp() const {
    return m_rightTemp;
}

float TemperatureManager::getAverageTemp() const {
    bool leftOk = isLeftConnected();
    bool rightOk = isRightConnected();

    if (leftOk && rightOk) {
        return (m_leftTemp + m_rightTemp) / 2.0f;
    } else if (leftOk) {
        return m_leftTemp;
    } else if (rightOk) {
        return m_rightTemp;
    } else {
        return Config::TEMP_ERROR_VAL;
    }
}

bool TemperatureManager::isLeftConnected() const {
    return m_leftTemp != Config::TEMP_ERROR_VAL;
}

bool TemperatureManager::isRightConnected() const {
    return m_rightTemp != Config::TEMP_ERROR_VAL;
}
