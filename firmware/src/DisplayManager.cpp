#include "DisplayManager.h"
#include "StateMachine.h"
#include "LiftController.h"
#include "FlipController.h"
#include "HallSensorManager.h"
#include "TemperatureManager.h"
#include "SafetyManager.h"
#include "WiFiManager.h"
#include "ProfileManager.h"
#include <Wire.h>

DisplayManager display;

DisplayManager::DisplayManager()
    : m_display(Config::OLED_WIDTH, Config::OLED_HEIGHT, &Wire, -1),
      m_leftTemp(Config::TEMP_ERROR_VAL),
      m_rightTemp(Config::TEMP_ERROR_VAL),
      m_status("BOOT"),
      m_errorMsg("NO ERROR"),
      m_currentScreen(ScreenType::SPLASH),
      m_splashStartTime(0),
      m_lastRenderTime(0) {}

bool DisplayManager::begin() {
    Wire.begin(Pins::OLED_SDA, Pins::OLED_SCL);

    if (!m_display.begin(SSD1306_SWITCHCAPVCC, Config::OLED_ADDRESS)) {
        return false;
    }

    m_display.clearDisplay();
    m_display.setTextColor(SSD1306_WHITE);
    m_display.display();
    return true;
}

void DisplayManager::showSplash() {
    m_currentScreen = ScreenType::SPLASH;
    m_splashStartTime = millis();
    
    m_display.clearDisplay();
    drawSplash();
    m_display.display();
}

void DisplayManager::showTemperatures(float leftTemp, float rightTemp, const char* status) {
    m_leftTemp = leftTemp;
    m_rightTemp = rightTemp;
    m_status = status;

    if (m_currentScreen == ScreenType::SPLASH) {
        if (millis() - m_splashStartTime >= Config::SYSTEM_BOOT_DURATION) {
            m_currentScreen = ScreenType::TEMPERATURE;
        }
    } else {
        m_currentScreen = ScreenType::TEMPERATURE;
    }
}

void DisplayManager::showError(const char* errorMessage) {
    m_errorMsg = errorMessage;

    if (m_currentScreen == ScreenType::SPLASH) {
        if (millis() - m_splashStartTime >= Config::SYSTEM_BOOT_DURATION) {
            m_currentScreen = ScreenType::ERROR;
        }
    } else {
        m_currentScreen = ScreenType::ERROR;
    }
}

void DisplayManager::update() {
    uint32_t now = millis();

    // Check for splash screen timeout
    if (m_currentScreen == ScreenType::SPLASH && 
        (now - m_splashStartTime >= Config::SYSTEM_BOOT_DURATION)) {
        m_currentScreen = ScreenType::TEMPERATURE;
    }

    // Automatically transition to error screen if system is in fault
    if (m_currentScreen != ScreenType::SPLASH) {
        if (safetyManager.hasSafetyFault()) {
            m_currentScreen = ScreenType::ERROR;
            m_errorMsg = safetyManager.getFaultMessage();
        } else {
            m_currentScreen = ScreenType::TEMPERATURE;
        }
    }

    // Refresh OLED at the scheduled update interval
    if (now - m_lastRenderTime >= Config::DISPLAY_UPDATE_INTERVAL || m_lastRenderTime == 0) {
        m_display.clearDisplay();

        switch (m_currentScreen) {
            case ScreenType::SPLASH:
                drawSplash();
                break;
            case ScreenType::TEMPERATURE:
                drawTemperatures();
                break;
            case ScreenType::ERROR:
                drawError();
                break;
        }

        m_display.display();
        m_lastRenderTime = now;
    }
}

void DisplayManager::drawSplash() {
    m_display.drawRect(0, 0, Config::OLED_WIDTH, Config::OLED_HEIGHT, SSD1306_WHITE);
    drawCenteredText("SMART", 15, 2);
    drawCenteredText("BBQ", 35, 2);
    m_display.drawFastHLine(20, 54, 88, SSD1306_WHITE);
}

void DisplayManager::drawTemperatures() {
    m_display.setTextColor(SSD1306_WHITE);

    // 1. Header Title & WiFi info
    m_display.setTextSize(1);
    m_display.setCursor(0, 2);
    m_display.print("SMART BBQ");
    
    // Print Wifi IP or AP Mode info
    m_display.setCursor(58, 2);
    if (wifiManager.isAPMode()) {
        m_display.print("AP Mode");
    } else if (wifiManager.isConnected()) {
        m_display.print(wifiManager.getIPAddress());
    } else {
        m_display.print("No WiFi");
    }
    
    m_display.drawFastHLine(0, 11, Config::OLED_WIDTH, SSD1306_WHITE);

    // 2. State & Profile Indicator
    m_display.setCursor(6, 15);
    m_display.print("ST: ");
    m_display.print(stateMachine.getStateString());
    
    m_display.setCursor(70, 15);
    m_display.print("P: ");
    m_display.print(profileManager.getActiveProfile().name);

    // 3. Lift and Flip Info
    // Lift Label
    m_display.setCursor(6, 28);
    m_display.print("LIFT: ");
    if (hallSensorManager.isAtBottom()) {
        m_display.print("LOW");
    } else if (hallSensorManager.isAtCookingHeight()) {
        m_display.print("MID");
    } else if (hallSensorManager.isAtTop()) {
        m_display.print("HIGH");
    } else {
        // Fallback: print moving angle
        m_display.print(static_cast<int>(liftController.getCurrentAngle()));
        m_display.write(247); // Degree symbol
    }

    // Flip Label
    m_display.setCursor(70, 28);
    m_display.print("FLIP: ");
    m_display.print(static_cast<int>(flipController.getCurrentAngle()));
    m_display.write(247); // Degree symbol

    // 4. Divider Line for Temperatures
    m_display.drawFastHLine(0, 39, Config::OLED_WIDTH, SSD1306_WHITE);
    m_display.drawFastVLine(64, 39, 25, SSD1306_WHITE);

    // Left Temp column
    float left = temperature.getLeftTemp();
    m_display.setCursor(4, 42);
    m_display.print("L");
    
    m_display.setTextSize(2);
    m_display.setCursor(14, 46);
    if (left == Config::TEMP_ERROR_VAL) {
        m_display.print("ERR");
    } else {
        m_display.print(left, 1);
        m_display.setTextSize(1);
        m_display.write(247); // Degree symbol
        m_display.print("C");
    }

    // Right Temp column
    m_display.setTextSize(1);
    float right = temperature.getRightTemp();
    m_display.setCursor(68, 42);
    m_display.print("R");
    
    m_display.setTextSize(2);
    m_display.setCursor(78, 46);
    if (right == Config::TEMP_ERROR_VAL) {
        m_display.print("ERR");
    } else {
        m_display.print(right, 1);
        m_display.setTextSize(1);
        m_display.write(247); // Degree symbol
        m_display.print("C");
    }
}

void DisplayManager::drawError() {
    m_display.drawRect(0, 0, Config::OLED_WIDTH, Config::OLED_HEIGHT, SSD1306_WHITE);

    m_display.setTextSize(1);
    m_display.setTextColor(SSD1306_WHITE);
    drawCenteredText("!!! SYSTEM FAULT !!!", 8, 1);

    m_display.setTextSize(2);
    drawCenteredText(m_errorMsg, 24, 2);

    m_display.setTextSize(1);
    m_display.drawFastHLine(10, 48, 108, SSD1306_WHITE);
    drawCenteredText("PRESS START TO RETRY", 52, 1);
}

void DisplayManager::drawCenteredText(const char* text, int16_t y, uint8_t size) {
    if (text == nullptr) return;
    int16_t textWidth = strlen(text) * 6 * size;
    int16_t x = (Config::OLED_WIDTH - textWidth) / 2;
    if (x < 0) x = 0;
    
    m_display.setTextSize(size);
    m_display.setCursor(x, y);
    m_display.print(text);
}
