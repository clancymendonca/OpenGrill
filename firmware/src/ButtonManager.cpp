#include "ButtonManager.h"
#include "Logger.h"

ButtonManager buttonManager;

ButtonManager::ButtonManager()
    : m_startBtn { Pins::BTN_START, true, HIGH, HIGH, 0, false },
      m_liftBtn  { Pins::BTN_LIFT,  true, HIGH, HIGH, 0, false },
      m_flipBtn  { Pins::BTN_FLIP,  false, HIGH, HIGH, 0, false },
      m_estopBtn { Pins::BTN_ESTOP, false, HIGH, HIGH, 0, false } {}

void ButtonManager::begin() {
    // Configure buttons with internal pull-up if supported, otherwise standard input
    pinMode(m_startBtn.pin, m_startBtn.pullUp ? INPUT_PULLUP : INPUT);
    pinMode(m_liftBtn.pin, m_liftBtn.pullUp ? INPUT_PULLUP : INPUT);
    pinMode(m_flipBtn.pin, m_flipBtn.pullUp ? INPUT_PULLUP : INPUT);
    pinMode(m_estopBtn.pin, m_estopBtn.pullUp ? INPUT_PULLUP : INPUT);
}

void ButtonManager::update() {
    debounceButton(m_startBtn);
    debounceButton(m_liftBtn);
    debounceButton(m_flipBtn);
    debounceButton(m_estopBtn);
}

void ButtonManager::debounceButton(Button& btn) {
    bool rawState = digitalRead(btn.pin);
    uint32_t now = millis();

    // If state changed (noise or actual press), reset debounce timer
    if (rawState != btn.lastRawState) {
        btn.lastDebounceTime = now;
    }

    if ((now - btn.lastDebounceTime) >= Config::DEBOUNCE_DELAY) {
        // If the state has stabilized long enough, check if it's a new state
        if (rawState != btn.debouncedState) {
            btn.debouncedState = rawState;

            // Falling edge (HIGH to LOW) indicates a button press (active-low setup)
            if (btn.debouncedState == LOW) {
                btn.wasPressed = true;
                
                // Log button presses immediately
                if (btn.pin == Pins::BTN_START) {
                    logger.logWarning("Start Button Pressed"); // Logs as warning or system message
                } else if (btn.pin == Pins::BTN_LIFT) {
                    logger.logWarning("Lift Button Pressed");
                } else if (btn.pin == Pins::BTN_FLIP) {
                    logger.logWarning("Flip Button Pressed");
                } else if (btn.pin == Pins::BTN_ESTOP) {
                    logger.logError("Emergency Stop Button Pressed!");
                }
            }
        }
    }

    btn.lastRawState = rawState;
}

bool ButtonManager::isStartPressed() {
    bool pressed = m_startBtn.wasPressed;
    m_startBtn.wasPressed = false; // Reset latch
    return pressed;
}

bool ButtonManager::isLiftPressed() {
    bool pressed = m_liftBtn.wasPressed;
    m_liftBtn.wasPressed = false; // Reset latch
    return pressed;
}

bool ButtonManager::isFlipPressed() {
    bool pressed = m_flipBtn.wasPressed;
    m_flipBtn.wasPressed = false; // Reset latch
    return pressed;
}

bool ButtonManager::isEstopPressed() {
    bool pressed = m_estopBtn.wasPressed;
    m_estopBtn.wasPressed = false; // Reset latch
    return pressed;
}

bool ButtonManager::isEstopActive() const {
    // Active-low: LOW indicates pressed
    return m_estopBtn.debouncedState == LOW;
}
