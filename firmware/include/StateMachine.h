#pragma once
#include <Arduino.h>

/**
 * @brief System states for the OpenGrill.
 */
enum class State {
    BOOT,             ///< System is starting up and showing splash screen
    READY,            ///< Idle, at bottom position, waiting to start cook
    IDLE,             ///< Cook paused/stopped, mechanism stationary
    PREHEATING,       ///< Preheating grill to target temperature
    LOWERING,         ///< Lowering the grill to cooking height
    COOKING,          ///< Active cooking stage
    LIFTING,          ///< Lifting the grill to top height for flipping or finishing
    FLIPPING,         ///< Flipping the grill (Rotate -> Wait -> Return)
    FINISHED,         ///< Cook completed, sounding alarms
    ERROR,            ///< Safety timeout or sensor error occurred
    EMERGENCY_STOP    ///< Emergency Stop active
};

/**
 * @brief Central Controller state machine for the OpenGrill system.
 * Mediates communication between all modules in a decoupled manner.
 */
class StateMachine {
public:
    /**
     * @brief Construct a new StateMachine object.
     */
    StateMachine();

    /**
     * @brief Initializes the state machine and registers initial state.
     */
    void begin();

    /**
     * @brief Non-blocking updates. Coordinates state transitions and commands other modules.
     */
    void update();

    /**
     * @brief Gets the current operational state.
     * @return State enum value.
     */
    State getCurrentState() const;

    /**
     * @brief Gets a human-readable text representation of the current state.
     * @return Const char pointer to state string.
     */
    const char* getStateString() const;

    // Command Handlers (triggered via CommandProcessor)
    void handleStartCommand();
    void handleStopCommand();
    void handleFlipCommand();
    void handleLiftCommand();
    void handleLowerCommand();
    void handleResetCommand();
    void handleEmergencyStopCommand();
    void handleFinishCooking();

private:
    State m_currentState;           ///< Currently active system state
    uint32_t m_stateStartTime;      ///< Timestamp when the current state was entered

    // Automated cooking sequence state variables
    uint32_t m_cookStartTime;       ///< Uptime when active cooking started
    bool m_flipNeeded;              ///< Flag indicating if a flip is pending
    bool m_flipCompleted;           ///< Flag indicating if flip was performed
    State m_postLiftState;          ///< State to transition to after LIFTING completes
    State m_postLowerState;         ///< State to transition to after LOWERING completes

    /**
     * @brief Performs transition logic and triggers startup hooks for the new state.
     * @param newState The state to transition to.
     */
    void transitionTo(State newState);

    /**
     * @brief Executes logic specific to the current active state.
     */
    void handleStateLogic();
};

extern StateMachine stateMachine;
