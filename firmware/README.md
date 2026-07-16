# OpenGrill ESP32-S3 Firmware

- **Target Chipset**: ESP32-S3
- **Build System**: PlatformIO IDE
- **Core Library**: Arduino Framework
- **Task Scheduler**: FreeRTOS
- **Simulation**: Wokwi Compatible (`diagram.json` and `wokwi.toml` configured)

This directory contains the ESP32-S3 firmware project. It manages Dallas 1-Wire temperature probes, buttons, Hall sensor limits, servo positioning, and communicates via BLE (for provisioning) and MQTT (for status telemetry, heartbeats, and commands).

---

## Firmware Directory Structure

```text
firmware/
├── src/
│   ├── BLEManager.cpp          # Bluetooth provisioning and diagnostics GATT service
│   ├── TelemetryManager.cpp    # Telemetry logging and runtime updates
│   ├── StorageManager.cpp      # Non-volatile storage management (NVS values)
│   ├── main.cpp                # Core bootstrapper and setup routines
│   └── ...
├── include/
│   └── ...
├── platformio.ini              # Build flags and dependency graphs
├── diagram.json                # Wokwi simulation circuit configuration
└── wokwi.toml                  # Wokwi simulator paths mapping
```

---

## Getting Started

### 1. Compile locally with PlatformIO
Make sure you have PlatformIO installed:
```bash
# Compile and build binaries
platformio run --environment esp32dev
```

### 2. Run Wokwi Simulator
The Wokwi simulator runs directly inside VS Code:
1. Open VS Code.
2. Select **File -> Open Folder...** and choose the `firmware/` directory directly.
3. Start the Wokwi simulator from the sidebar or using the Wokwi start simulation command. Wokwi automatically detects `wokwi.toml` and binds the compiled `.elf` firmware from `.pio/build/esp32dev/firmware.elf`.

---

## Configuration & Dependencies

The firmware uses the following standard libraries (managed in `platformio.ini`):
- `Adafruit SSD1306` & `Adafruit GFX`: For rendering screen states.
- `DallasTemperature` & `OneWire`: For measuring grill probe temperatures.
- `ESP32Servo`: For rotating and positioning the mechanism.
- `ArduinoJson`: For parsing JSON commands and serializing NVS profiles.
- `PubSubClient`: For publishing live telemetry data and subscribing to remote MQTT actions.
