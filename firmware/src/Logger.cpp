#include "Logger.h"
#include "TemperatureManager.h"
#include <Arduino.h>

Logger logger;

Logger::Logger() : m_lastLogTime(0) {}

void Logger::begin() {
    Serial.begin(115200);
    // Give Serial a moment to establish connection
    delay(50); 
    Serial.println("\n=================================");
    Serial.println("  OpenGrill Firmware Phase 1 Boot ");
    Serial.println("=================================");
}

void Logger::logBootComplete() {
    Serial.println("[SYS] Boot Complete. All subsystems initialized successfully.");
}

void Logger::logTemperatures(float left, float right, float avg) {
    Serial.print("[TEMP] Grill Left: ");
    if (left == Config::TEMP_ERROR_VAL) {
        Serial.print("ERR");
    } else {
        Serial.print(left, 1);
        Serial.print(" C");
    }

    Serial.print(" | Grill Right: ");
    if (right == Config::TEMP_ERROR_VAL) {
        Serial.print("ERR");
    } else {
        Serial.print(right, 1);
        Serial.print(" C");
    }

    Serial.print(" | Average: ");
    if (avg == Config::TEMP_ERROR_VAL) {
        Serial.println("ERR");
    } else {
        Serial.print(avg, 1);
        Serial.println(" C");
    }
}

void Logger::logWarning(const char* msg) {
    Serial.print("[WARN] ");
    Serial.println(msg);
}

void Logger::logError(const char* msg) {
    Serial.print("[ERR] ");
    Serial.println(msg);
}

void Logger::update() {
    uint32_t now = millis();

    // Prevent temperature logging during the initial boot phase
    if (now < Config::SYSTEM_BOOT_DURATION) {
        return;
    }

    // Print periodic temperature log
    if (now - m_lastLogTime >= Config::LOG_UPDATE_INTERVAL || m_lastLogTime == 0) {
        float left = temperature.getLeftTemp();
        float right = temperature.getRightTemp();
        float avg = temperature.getAverageTemp();
        
        logTemperatures(left, right, avg);
        m_lastLogTime = now;
    }
}
