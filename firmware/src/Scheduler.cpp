#include "Scheduler.h"
#include "Logger.h"

Scheduler scheduler;

Scheduler::Scheduler() {
    m_flipTimer = { 0, 0, nullptr, false, "Automatic Flip" };
    m_liftTimer = { 0, 0, nullptr, false, "Automatic Lift" };
    m_finishTimer = { 0, 0, nullptr, false, "Cooking Finished" };
    m_buzzerTimer = { 0, 0, nullptr, false, "Buzzer" };
}

void Scheduler::begin() {
    logger.logWarning("Scheduler initialized");
}

void Scheduler::update() {
    updateTimer(m_flipTimer);
    updateTimer(m_liftTimer);
    updateTimer(m_finishTimer);
    updateTimer(m_buzzerTimer);
}

void Scheduler::updateTimer(Timer& timer) {
    if (timer.active) {
        uint32_t now = millis();
        if (now - timer.startTime >= timer.duration) {
            timer.active = false;
            
            char logMsg[64];
            snprintf(logMsg, sizeof(logMsg), "Scheduler Event: %s triggered", timer.name);
            logger.logWarning(logMsg);
            
            if (timer.callback != nullptr) {
                timer.callback();
            }
        }
    }
}

void Scheduler::scheduleFlip(uint32_t delayMs, SchedulerCallback cb) {
    m_flipTimer.startTime = millis();
    m_flipTimer.duration = delayMs;
    m_flipTimer.callback = cb;
    m_flipTimer.active = true;
}

void Scheduler::scheduleLift(uint32_t delayMs, SchedulerCallback cb) {
    m_liftTimer.startTime = millis();
    m_liftTimer.duration = delayMs;
    m_liftTimer.callback = cb;
    m_liftTimer.active = true;
}

void Scheduler::scheduleFinish(uint32_t delayMs, SchedulerCallback cb) {
    m_finishTimer.startTime = millis();
    m_finishTimer.duration = delayMs;
    m_finishTimer.callback = cb;
    m_finishTimer.active = true;
}

void Scheduler::scheduleBuzzer(uint32_t delayMs, SchedulerCallback cb) {
    m_buzzerTimer.startTime = millis();
    m_buzzerTimer.duration = delayMs;
    m_buzzerTimer.callback = cb;
    m_buzzerTimer.active = true;
}

void Scheduler::cancelAll() {
    cancelFlip();
    cancelLift();
    cancelFinish();
    cancelBuzzer();
    logger.logWarning("All scheduled timers cancelled");
}

void Scheduler::cancelFlip() {
    m_flipTimer.active = false;
}

void Scheduler::cancelLift() {
    m_liftTimer.active = false;
}

void Scheduler::cancelFinish() {
    m_finishTimer.active = false;
}

void Scheduler::cancelBuzzer() {
    m_buzzerTimer.active = false;
}

bool Scheduler::isFlipTimerActive() const {
    return m_flipTimer.active;
}

bool Scheduler::isLiftTimerActive() const {
    return m_liftTimer.active;
}

bool Scheduler::isFinishTimerActive() const {
    return m_finishTimer.active;
}

bool Scheduler::isBuzzerTimerActive() const {
    return m_buzzerTimer.active;
}

uint32_t Scheduler::getFlipTimeLeft() const {
    if (!m_flipTimer.active) return 0;
    uint32_t elapsed = millis() - m_flipTimer.startTime;
    if (elapsed >= m_flipTimer.duration) return 0;
    return m_flipTimer.duration - elapsed;
}

uint32_t Scheduler::getFinishTimeLeft() const {
    if (!m_finishTimer.active) return 0;
    uint32_t elapsed = millis() - m_finishTimer.startTime;
    if (elapsed >= m_finishTimer.duration) return 0;
    return m_finishTimer.duration - elapsed;
}
