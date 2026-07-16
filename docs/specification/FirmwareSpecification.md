# Firmware Specification

## 1. Purpose
Defines software tasks, state behaviors, NVS allocation keys, and compile constants.

## 2. Scope
Applies to the ESP32-S3 PlatformIO Arduino project.

## 3. Requirements
- **RTOS Tasks**: Separate tasks for temperature monitoring (high priority), display updates (medium priority), and telemetry (low priority).
- **Persistent Storage**: Save accumulative motor runtime, cooks counts, and last stamps in NVS namespace `opengrill`.
- **Display Loop**: Refresh the SSD1306 display at 5 Hz.

## 4. Constraints
- The compiled bin size must not exceed the partition limit of 1.9MB.
- Dynamic memory allocations must be avoided in the main loop to prevent heap fragmentation.

## 5. Future Expansion
- Dual partition setup for secure over-the-air (OTA) firmware updates.
