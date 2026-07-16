# Firmware Testing Guide

This document describes methods for testing the ESP32-S3 firmware.

## 1. Local Wokwi Simulation
Before uploading code to real hardware, compile the sketch and verify the pins behavior:
1. Open the `/firmware` folder.
2. Build binary outputs using `platformio run`.
3. Verify visual state transitions on the SSD1306 OLED layout inside Wokwi.

## 2. Hardware Unit Testing (Unity Framework)
PlatformIO includes native support for Unity-based test runs:
```bash
# Execute local unit tests on target board
platformio test
```
Unity tests compile and run directly on the connected hardware board via USB serial links.
