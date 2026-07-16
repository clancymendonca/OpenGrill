#include <Arduino.h>
#include "pins.h"
#include "config.h"
#include "TemperatureManager.h"
#include "DisplayManager.h"
#include "LEDManager.h"
#include "BuzzerManager.h"
#include "Logger.h"
#include "ButtonManager.h"
#include "HallSensorManager.h"
#include "LiftController.h"
#include "FlipController.h"
#include "SafetyManager.h"
#include "StateMachine.h"
#include "StorageManager.h"
#include "ProfileManager.h"
#include "WiFiManager.h"
#include "BLEManager.h"
#include "CommandProcessor.h"
#include "Scheduler.h"
#include "CloudManager.h"

/**
 * @brief Initialize all components and start the startup sequence.
 */
void setup() {
    // 1. Initialize Serial log output
    logger.begin();

    // 2. Initialize persistent storage and profiles
    storageManager.begin();
    profileManager.begin();

    // 3. Initialize inputs
    buttonManager.begin();
    hallSensorManager.begin();
    temperature.begin();

    // 4. Initialize IoT services
    wifiManager.begin();
    bleManager.begin();
    commandProcessor.begin();
    scheduler.begin();
    cloudManager.begin();

    // 5. Initialize safety and state machine controllers
    safetyManager.begin();
    stateMachine.begin();

    // 6. Initialize outputs and actuators
    liftController.begin();
    flipController.begin();

    if (!display.begin()) {
        logger.logError("OLED display failed to initialize!");
    } else {
        display.showSplash();
    }

    led.begin();
    led.setState(LEDState::BOOT);

    buzzer.begin();
    buzzer.startup();

    logger.logBootComplete();
}

/**
 * @brief Main execution loop. Contains no blocking logic.
 * Periodically calls the non-blocking updates for each manager component.
 */
void loop() {
    // 1. Update IoT Services (Non-blocking)
    wifiManager.update();
    bleManager.update();
    commandProcessor.update();
    scheduler.update();
    cloudManager.update();

    // 2. Read all inputs
    buttonManager.update();
    hallSensorManager.update();
    temperature.update();

    // 3. Process safety checks
    safetyManager.update();

    // 4. Update main coordination state machine
    stateMachine.update();

    // 5. Update physical outputs / actuators
    liftController.update();
    flipController.update();
    display.update();
    logger.update();
    led.update();
    buzzer.update();
}

