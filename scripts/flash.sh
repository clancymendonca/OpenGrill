#!/bin/bash
# OpenGrill Firmware Flashing Helper Script
set -e

echo "=== Flashing ESP32-S3 Firmware ==="
cd firmware
platformio run --target upload --environment esp32dev
cd ..
