#include "LEDManager.h"

LEDManager led;

LEDManager::LEDManager() 
    : m_currentState(LEDState::BOOT), 
      m_lastBlinkTime(0), 
      m_blinkOn(true) {}

void LEDManager::begin() {
    pinMode(Pins::LED_RED, OUTPUT);
    pinMode(Pins::LED_GREEN, OUTPUT);
    pinMode(Pins::LED_BLUE, OUTPUT);
    
    // Start with LED off
    setColor(0, 0, 0);
}

void LEDManager::setState(LEDState state) {
    if (m_currentState != state) {
        m_currentState = state;
        m_lastBlinkTime = millis();
        m_blinkOn = true;
    }
}

LEDState LEDManager::getState() const {
    return m_currentState;
}

void LEDManager::update() {
    uint32_t now = millis();

    switch (m_currentState) {
        case LEDState::BOOT:
            // Solid White (Indicates system initializing)
            setColor(255, 255, 255);
            break;

        case LEDState::READY:
            // Solid Green (Indicates safe, idle state)
            setColor(0, 255, 0);
            break;

        case LEDState::COOKING:
            // Solid Cyan (Indicates active cooking within normal range)
            setColor(0, 255, 255);
            break;

        case LEDState::WARNING:
            // Blink Yellow (Red + Green) every 500ms
            if (now - m_lastBlinkTime >= 500) {
                m_blinkOn = !m_blinkOn;
                m_lastBlinkTime = now;
            }
            if (m_blinkOn) {
                setColor(255, 255, 0); // Yellow
            } else {
                setColor(0, 0, 0);
            }
            break;

        case LEDState::ERROR:
            // Blink Red every 250ms for critical issues (e.g. sensor disconnect)
            if (now - m_lastBlinkTime >= 250) {
                m_blinkOn = !m_blinkOn;
                m_lastBlinkTime = now;
            }
            if (m_blinkOn) {
                setColor(255, 0, 0); // Red
            } else {
                setColor(0, 0, 0);
            }
            break;
    }
}

void LEDManager::setColor(uint8_t red, uint8_t green, uint8_t blue) {
    // Write digital states (or PWM if hardware supports and needed).
    // Using simple digital outputs for robustness in standard simulation.
    digitalWrite(Pins::LED_RED, red > 0 ? HIGH : LOW);
    digitalWrite(Pins::LED_GREEN, green > 0 ? HIGH : LOW);
    digitalWrite(Pins::LED_BLUE, blue > 0 ? HIGH : LOW);
}
