#include "CommandProcessor.h"
#include "ButtonManager.h"
#include "StateMachine.h"
#include "Logger.h"
#include "LiftController.h"

CommandProcessor commandProcessor;

CommandProcessor::CommandProcessor() {}

void CommandProcessor::begin() {
    logger.logWarning("CommandProcessor initialized");
}

void CommandProcessor::execute(Command cmd) {
    switch (cmd) {
        case Command::START:
            logger.logWarning("REST/Btn Command: START executed");
            stateMachine.handleStartCommand();
            break;
        case Command::STOP:
            logger.logWarning("REST/Btn Command: STOP executed");
            stateMachine.handleStopCommand();
            break;
        case Command::FLIP:
            logger.logWarning("REST/Btn Command: FLIP executed");
            stateMachine.handleFlipCommand();
            break;
        case Command::LIFT:
            logger.logWarning("REST/Btn Command: LIFT executed");
            stateMachine.handleLiftCommand();
            break;
        case Command::LOWER:
            logger.logWarning("REST/Btn Command: LOWER executed");
            stateMachine.handleLowerCommand();
            break;
        case Command::RESET:
            logger.logWarning("REST/Btn Command: RESET executed");
            stateMachine.handleResetCommand();
            break;
        case Command::EMERGENCY_STOP:
            logger.logError("REST/Btn Command: EMERGENCY STOP executed!");
            stateMachine.handleEmergencyStopCommand();
            break;
    }
}

void CommandProcessor::update() {
    // 1. Emergency Stop button check takes absolute priority
    if (buttonManager.isEstopPressed() || buttonManager.isEstopActive()) {
        if (stateMachine.getCurrentState() != State::EMERGENCY_STOP) {
            execute(Command::EMERGENCY_STOP);
            return;
        }
    }

    // 2. Poll Start/Pause button
    if (buttonManager.isStartPressed()) {
        State current = stateMachine.getCurrentState();
        if (current == State::READY || current == State::IDLE) {
            execute(Command::START);
        } else if (current == State::FINISHED || current == State::ERROR || current == State::EMERGENCY_STOP) {
            execute(Command::RESET);
        } else {
            execute(Command::STOP);
        }
    }

    // 3. Poll Lift button
    if (buttonManager.isLiftPressed()) {
        State current = stateMachine.getCurrentState();
        if (current == State::IDLE || current == State::COOKING) {
            if (liftController.getCurrentAngle() < 45.0f) {
                execute(Command::LIFT);
            } else {
                execute(Command::LOWER);
            }
        }
    }

    // 4. Poll Flip button
    if (buttonManager.isFlipPressed()) {
        State current = stateMachine.getCurrentState();
        if (current == State::IDLE || current == State::COOKING) {
            execute(Command::FLIP);
        }
    }
}
