#pragma once

#include "pins.h"
#include "config.h"
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

/**
 * @brief Manages the SSD1306 OLED display using Adafruit SSD1306.
 * Decouples the rendering/UI logic from sensors and system state.
 */
class DisplayManager {
public:
    /**
     * @brief Construct a new DisplayManager object.
     */
    DisplayManager();

    /**
     * @brief Initializes the OLED display over I2C.
     * @return true if initialization was successful, false otherwise.
     */
    bool begin();

    /**
     * @brief Puts the display in splash screen mode.
     */
    void showSplash();

    /**
     * @brief Configures display to show temperature values and system status.
     * @param leftTemp Temperature of the Left Grill.
     * @param rightTemp Temperature of the Right Grill.
     * @param status Current system status string (e.g. "READY", "COOKING").
     */
    void showTemperatures(float leftTemp, float rightTemp, const char* status);

    /**
     * @brief Puts the display in error display mode.
     * @param errorMessage The error message to show.
     */
    void showError(const char* errorMessage);

    /**
     * @brief Non-blocking screen update. Refreshes the OLED at Config::DISPLAY_UPDATE_INTERVAL.
     */
    void update();

private:
    Adafruit_SSD1306 m_display;      ///< OLED driver instance

    float m_leftTemp;                ///< Last received left temperature
    float m_rightTemp;               ///< Last received right temperature
    const char* m_status;            ///< Last received status string
    const char* m_errorMsg;          ///< Last received error message

    enum class ScreenType {
        SPLASH,                      ///< Displaying OpenGrill splash screen
        TEMPERATURE,                 ///< Displaying temperature readings and status
        ERROR                        ///< Displaying system errors
    };

    ScreenType m_currentScreen;      ///< Active screen type
    uint32_t m_splashStartTime;      ///< Timestamp when splash screen started
    uint32_t m_lastRenderTime;       ///< Timestamp of the last physical display refresh

    /**
     * @brief Renders the splash screen onto the OLED buffer.
     */
    void drawSplash();

    /**
     * @brief Renders the grill temperatures grid and status onto the OLED buffer.
     */
    void drawTemperatures();

    /**
     * @brief Renders the error screen onto the OLED buffer.
     */
    void drawError();

    /**
     * @brief Helper to center text on the screen horizontally.
     * @param text The string to print.
     * @param y The Y cursor coordinate.
     * @param size The text scale size.
     */
    void drawCenteredText(const char* text, int16_t y, uint8_t size);
};

// Extern declaration for global access
extern DisplayManager display;
