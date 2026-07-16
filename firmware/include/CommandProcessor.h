#pragma once
#include <Arduino.h>

/**
 * @brief Available commands in the OpenGrill system.
 */
enum class Command {
    START,
    STOP,
    FLIP,
    LIFT,
    LOWER,
    RESET,
    EMERGENCY_STOP
};

/**
 * @brief Single routing entry point for all system commands (buttons, web, Bluetooth).
 * Logging, validation, and action dispatching are centralized here.
 */
class CommandProcessor {
public:
    /**
     * @brief Construct a new CommandProcessor object.
     */
    CommandProcessor();

    /**
     * @brief Initializes the CommandProcessor.
     */
    void begin();

    /**
     * @brief Central routing entry point to execute system commands.
     * Logs the execution and dispatches actions to the corresponding modules.
     * @param cmd The command to execute.
     */
    void execute(Command cmd);

    /**
     * @brief Polls physical button events and maps them to command execution.
     * Executed inside the main loop.
     */
    void update();
};

extern CommandProcessor commandProcessor;
