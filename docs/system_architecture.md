# OpenGrill Firmware Architecture - Phase 1

This document outlines the modular firmware architecture designed for the OpenGrill IoT project (Phase 1).

## System Architecture Overview

The system uses a completely non-blocking, event-driven design based on modern C++ OOP principles. There are no calls to `delay()`, ensuring high system responsiveness, precise LED blinks, buzzer cues, and OLED updates.

```mermaid
graph TD
    MainLoop[main.cpp Loop] --> TempMgr[TemperatureManager]
    MainLoop --> DispMgr[DisplayManager]
    MainLoop --> LedMgr[LEDManager]
    MainLoop --> BuzzMgr[BuzzerManager]
    MainLoop --> LogMgr[Logger]

    TempMgr -->|Coordinates States| LedMgr
    TempMgr -->|Coordinates States| BuzzMgr
    TempMgr -->|Coordinates States| DispMgr
    TempMgr -->|Coordinates States| LogMgr
```

## Module Responsibilities

1. **Pins (`include/pins.h`)**
   - Stores all GPIO assignments in a namespace (`Pins`) using `constexpr` variables. Avoids magic numbers in code.

2. **Config (`include/config.h`)**
   - Configures settings such as I2C address, dimensions, thresholds (e.g. Cooking, Warning), and update frequencies.

3. **TemperatureManager (`TemperatureManager.h/.cpp`)**
   - Manages the DS18B20 sensors on GPIO4 and GPIO5.
   - Sets DallasTemperature to non-blocking mode. Schedules conversions and polls results 800ms later using `millis()`.
   - Computes Left, Right, and Average temperatures. Detects and handles sensor disconnections.
   - Triggers transitions in the system state-machine.

4. **DisplayManager (`DisplayManager.h/.cpp`)**
   - Manages the SSD1306 OLED display using the Adafruit SSD1306 library.
   - Renders the Splash, Temperature Grid, and System Error screens.
   - Leverages a custom center-alignment utility.

5. **LEDManager (`LEDManager.h/.cpp`)**
   - Runs a status LED machine with the following states:
     - `BOOT`: Solid White
     - `READY`: Solid Green
     - `COOKING`: Solid Cyan
     - `WARNING`: Blinking Yellow (500ms)
     - `ERROR`: Blinking Red (250ms)

6. **BuzzerManager (`BuzzerManager.h/.cpp`)**
   - Implements a non-blocking step-duration pattern player.
   - Custom cues: `startup()`, `warning()`, `error()`, and `success()`.

7. **Logger (`Logger.h/.cpp`)**
   - Serial terminal debugging module. Categorizes logs under system prefix headers.

## Pin Definitions

| Component | Pin (GPIO) | Description |
|---|---|---|
| DS18B20 Sensor 1 | GPIO 4 | Left Grill Temp Sensor |
| DS18B20 Sensor 2 | GPIO 5 | Right Grill Temp Sensor |
| RGB LED Red | GPIO 25 | Status LED (Red) |
| RGB LED Green | GPIO 26 | Status LED (Green) |
| RGB LED Blue | GPIO 27 | Status LED (Blue) |
| Active Buzzer | GPIO 14 | Audible alert |
| OLED SDA | GPIO 21 | I2C Data line |
| OLED SCL | GPIO 22 | I2C Clock line |
