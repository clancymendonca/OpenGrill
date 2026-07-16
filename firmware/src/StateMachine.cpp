#include "StateMachine.h"
#include "ButtonManager.h"
#include "HallSensorManager.h"
#include "TemperatureManager.h"
#include "DisplayManager.h"
#include "LEDManager.h"
#include "BuzzerManager.h"
#include "SafetyManager.h"
#include "LiftController.h"
#include "FlipController.h"
#include "Logger.h"
#include "Scheduler.h"
#include "ProfileManager.h"
#include "CommandProcessor.h"
#include "SessionManager.h"
#include "EventManager.h"

StateMachine stateMachine;

StateMachine::StateMachine()
    : m_currentState(State::BOOT),
      m_stateStartTime(0),
      m_cookStartTime(0),
      m_flipNeeded(false),
      m_flipCompleted(false),
      m_postLiftState(State::READY),
      m_postLowerState(State::READY) {}

void StateMachine::begin() {
    m_currentState = State::BOOT;
    m_stateStartTime = millis();
    m_cookStartTime = 0;
    m_flipNeeded = false;
    m_flipCompleted = false;
    m_postLiftState = State::READY;
    m_postLowerState = State::READY;
}

void StateMachine::update() {
    // 1. Primary Safety Check: Redirect immediately on faults
    if (safetyManager.hasSafetyFault()) {
        if (strcmp(safetyManager.getFaultMessage(), "E-STOP ACTIVE") == 0) {
            transitionTo(State::EMERGENCY_STOP);
        } else {
            transitionTo(State::ERROR);
        }
    }

    // 2. Execute active state logic
    handleStateLogic();
}

void StateMachine::transitionTo(State newState) {
    if (m_currentState == newState) {
        return;
    }

    // Log the state transition
    char logMsg[64];
    snprintf(logMsg, sizeof(logMsg), "[STATE] Transition: %s -> %s", getStateString(), 
             (newState == State::BOOT ? "BOOT" : 
              newState == State::READY ? "READY" :
              newState == State::IDLE ? "IDLE" :
              newState == State::PREHEATING ? "PREHEATING" :
              newState == State::LOWERING ? "LOWERING" :
              newState == State::COOKING ? "COOKING" :
              newState == State::LIFTING ? "LIFTING" :
              newState == State::FLIPPING ? "FLIPPING" :
              newState == State::FINISHED ? "FINISHED" :
              newState == State::ERROR ? "ERROR" : "EMERGENCY_STOP"));
    logger.logWarning(logMsg);

    // Clean up scheduler timers when leaving active states
    if (m_currentState == State::COOKING) {
        scheduler.cancelAll();
    }

    m_currentState = newState;
    m_stateStartTime = millis();

    // Trigger state entry actions
    switch (m_currentState) {
        case State::BOOT:
            led.setState(LEDState::BOOT);
            buzzer.startup();
            break;

        case State::READY:
            led.setState(LEDState::READY);
            buzzer.stop();
            m_flipNeeded = false;
            m_flipCompleted = false;
            liftController.home(); // Set lift target to bottom
            break;

        case State::IDLE:
            led.setState(LEDState::READY);
            liftController.stop();
            flipController.stop();
            buzzer.stop();
            break;

        case State::PREHEATING:
            led.setState(LEDState::COOKING); // Breathing/solid Cyan
            buzzer.stop();
            liftController.home(); // Preheating close to fire
            eventManager.triggerEvent("Cooking Started", "Preheating phase initiated");
            sessionManager.startSession(profileManager.getActiveProfile().name);
            storageManager.incrementCooksCount();
            break;

        case State::LOWERING:
            led.setState(LEDState::COOKING);
            liftController.lower(profileManager.getActiveProfile().cookingHeight);
            break;

        case State::COOKING:
            led.setState(LEDState::COOKING);
            m_cookStartTime = millis();
            
            // Schedule non-blocking timers using the active profile values
            {
                CookingProfile activeProfile = profileManager.getActiveProfile();
                if (!m_flipCompleted) {
                    scheduler.scheduleFlip(activeProfile.flipInterval * 1000, []() {
                        commandProcessor.execute(Command::FLIP);
                    });
                    scheduler.scheduleFinish(activeProfile.cookingTime * 1000, []() {
                        stateMachine.handleFinishCooking();
                    });
                } else {
                    uint32_t remainingTimeMs = 0;
                    if (activeProfile.cookingTime > activeProfile.flipInterval) {
                        remainingTimeMs = (activeProfile.cookingTime - activeProfile.flipInterval) * 1000;
                    }
                    scheduler.scheduleFinish(remainingTimeMs, []() {
                        stateMachine.handleFinishCooking();
                    });
                }
            }
            break;

        case State::LIFTING:
            led.setState(LEDState::COOKING);
            liftController.lift(); // Go to 90 degrees
            break;

        case State::FLIPPING:
            led.setState(LEDState::COOKING);
            flipController.flip(); // Start flip sequence
            sessionManager.incrementFlipCount();
            break;

        case State::FINISHED:
            led.setState(LEDState::READY);
            buzzer.success();
            liftController.lift(); // Move grill out of heat when done
            eventManager.triggerEvent("Cooking Finished", "Completed successfully");
            sessionManager.endSession(true);
            break;

        case State::ERROR:
            led.setState(LEDState::ERROR);
            buzzer.error();
            liftController.stop();
            flipController.stop();
            {
                const char* faultMsg = safetyManager.getFaultMessage();
                if (strstr(faultMsg, "TIMEOUT") != nullptr) {
                    eventManager.triggerEvent("Motor Jam", faultMsg);
                } else {
                    eventManager.triggerEvent("Sensor Failure", faultMsg);
                }
                sessionManager.incrementErrorCount();
                sessionManager.endSession(false);
            }
            break;

        case State::EMERGENCY_STOP:
            led.setState(LEDState::ERROR);
            buzzer.error();
            liftController.stop();
            flipController.stop();
            eventManager.triggerEvent("Emergency Stop", "E-Stop button pressed");
            sessionManager.incrementErrorCount();
            sessionManager.endSession(false);
            break;
    }
}

void StateMachine::handleStateLogic() {
    uint32_t now = millis();

    switch (m_currentState) {
        case State::BOOT:
            if (now - m_stateStartTime >= Config::SYSTEM_BOOT_DURATION) {
                transitionTo(State::READY);
            }
            break;

        case State::READY:
        case State::IDLE:
        case State::COOKING:
            // Handled via command triggers (non-polling state logic)
            break;

        case State::PREHEATING:
            // Transition to cooking once preheat temperature target from profile is reached
            if (temperature.getAverageTemp() >= profileManager.getActiveProfile().targetTemp) {
                m_postLowerState = State::COOKING;
                m_flipNeeded = true;
                m_flipCompleted = false;
                transitionTo(State::LOWERING);
            }
            break;

        case State::LOWERING:
            // Once lift servo finishes lowering to profile target cooking height
            if (hallSensorManager.isAtCookingHeight() || 
                liftController.getCurrentAngle() == profileManager.getActiveProfile().cookingHeight) {
                transitionTo(m_postLowerState);
            }
            break;

        case State::LIFTING:
            // Once lift servo reaches top (or hall sensor detects top limit)
            if (hallSensorManager.isAtTop() || liftController.getCurrentAngle() == 90.0f) {
                transitionTo(m_postLiftState);
            }
            break;

        case State::FLIPPING:
            // Wait for flip controller to complete rotate -> wait -> return sequence
            if (!flipController.isFlipping() && flipController.verifyPosition()) {
                m_postLowerState = State::COOKING;
                transitionTo(State::LOWERING);
            }
            break;

        case State::FINISHED:
        case State::ERROR:
        case State::EMERGENCY_STOP:
            break;
    }
}

void StateMachine::handleStartCommand() {
    if (m_currentState == State::READY || m_currentState == State::IDLE) {
        transitionTo(State::PREHEATING);
    }
}

void StateMachine::handleStopCommand() {
    if (m_currentState != State::READY && m_currentState != State::IDLE && 
        m_currentState != State::ERROR && m_currentState != State::EMERGENCY_STOP) {
        transitionTo(State::IDLE);
    }
}

void StateMachine::handleFlipCommand() {
    if (m_currentState == State::COOKING) {
        m_postLiftState = State::FLIPPING;
        m_postLowerState = State::COOKING;
        m_flipCompleted = true;
        transitionTo(State::LIFTING);
    }
}

void StateMachine::handleLiftCommand() {
    if (m_currentState == State::IDLE || m_currentState == State::COOKING) {
        m_postLiftState = State::IDLE;
        transitionTo(State::LIFTING);
    }
}

void StateMachine::handleLowerCommand() {
    if (m_currentState == State::IDLE || m_currentState == State::COOKING) {
        m_postLowerState = State::IDLE;
        transitionTo(State::LOWERING);
    }
}

void StateMachine::handleResetCommand() {
    if (m_currentState == State::ERROR || m_currentState == State::EMERGENCY_STOP || m_currentState == State::FINISHED) {
        safetyManager.clearFault();
        if (!safetyManager.hasSafetyFault()) {
            transitionTo(State::READY);
        }
    }
}

void StateMachine::handleEmergencyStopCommand() {
    transitionTo(State::EMERGENCY_STOP);
}

void StateMachine::handleFinishCooking() {
    if (m_currentState == State::COOKING) {
        m_postLiftState = State::FINISHED;
        transitionTo(State::LIFTING);
    }
}

State StateMachine::getCurrentState() const {
    return m_currentState;
}

const char* StateMachine::getStateString() const {
    switch (m_currentState) {
        case State::BOOT:           return "STARTUP";
        case State::READY:          return "READY";
        case State::IDLE:           return "PAUSED";
        case State::PREHEATING:     return "PREHEAT";
        case State::LOWERING:       return "LOWERING";
        case State::COOKING:        return "COOKING";
        case State::LIFTING:        return "LIFTING";
        case State::FLIPPING:       return "FLIPPING";
        case State::FINISHED:       return "FINISHED";
        case State::ERROR:          return "ERROR";
        case State::EMERGENCY_STOP: return "E-STOP";
        default:                    return "UNKNOWN";
    }
}

