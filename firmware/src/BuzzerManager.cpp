#include "BuzzerManager.h"

BuzzerManager buzzer;

BuzzerManager::BuzzerManager()
    : m_currentPattern(BuzzerPattern::NONE),
      m_currentStep(0),
      m_stepStartTime(0),
      m_loop(false),
      m_totalSteps(0) {
    for (uint8_t i = 0; i < MAX_STEPS; i++) {
        m_steps[i] = 0;
    }
}

void BuzzerManager::begin() {
    pinMode(Pins::BUZZER, OUTPUT);
    digitalWrite(Pins::BUZZER, LOW);
}

void BuzzerManager::startup() {
    // 3 rapid beeps: ON (80ms), OFF (50ms), ON (80ms), OFF (50ms), ON (150ms)
    constexpr uint16_t startupSteps[] = { 80, 50, 80, 50, 150 };
    playPattern(startupSteps, 5, false, BuzzerPattern::STARTUP);
}

void BuzzerManager::warning() {
    // Intermittent beep: ON (150ms), OFF (600ms)
    constexpr uint16_t warningSteps[] = { 150, 600 };
    playPattern(warningSteps, 2, true, BuzzerPattern::WARNING);
}

void BuzzerManager::error() {
    // Rapid alarm beep: ON (250ms), OFF (250ms)
    constexpr uint16_t errorSteps[] = { 250, 250 };
    playPattern(errorSteps, 2, true, BuzzerPattern::ERROR);
}

void BuzzerManager::success() {
    // Double beep: ON (100ms), OFF (50ms), ON (250ms)
    constexpr uint16_t successSteps[] = { 100, 50, 250 };
    playPattern(successSteps, 3, false, BuzzerPattern::SUCCESS);
}

void BuzzerManager::stop() {
    m_currentPattern = BuzzerPattern::NONE;
    m_currentStep = 0;
    m_totalSteps = 0;
    m_loop = false;
    digitalWrite(Pins::BUZZER, LOW);
}

void BuzzerManager::playPattern(const uint16_t* steps, uint8_t count, bool loop, BuzzerPattern pattern) {
    // Prevent restarting the exact same pattern if it's already active
    if (m_currentPattern == pattern) {
        return;
    }

    stop(); // Clear previous state

    m_currentPattern = pattern;
    m_totalSteps = (count > MAX_STEPS) ? MAX_STEPS : count;
    m_loop = loop;
    m_currentStep = 0;
    m_stepStartTime = millis();

    for (uint8_t i = 0; i < m_totalSteps; i++) {
        m_steps[i] = steps[i];
    }

    // Immediately start the first step (which is ON)
    if (m_totalSteps > 0) {
        digitalWrite(Pins::BUZZER, HIGH);
    }
}

void BuzzerManager::update() {
    if (m_currentPattern == BuzzerPattern::NONE) {
        return;
    }

    uint32_t now = millis();
    uint32_t elapsed = now - m_stepStartTime;

    if (elapsed >= m_steps[m_currentStep]) {
        // Move to next step
        m_currentStep++;
        m_stepStartTime = now;

        // Check if pattern completed
        if (m_currentStep >= m_totalSteps) {
            if (m_loop) {
                m_currentStep = 0; // Restart loop
            } else {
                stop(); // Finish non-looping pattern
                return;
            }
        }

        // Apply output: Even steps are ON (HIGH), Odd steps are OFF (LOW)
        digitalWrite(Pins::BUZZER, (m_currentStep % 2 == 0) ? HIGH : LOW);
    }
}
