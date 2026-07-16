#!/bin/bash
# OpenGrill Monorepo Build Helper Script
set -e

echo "=== Building ESP32-S3 Firmware ==="
cd firmware
platformio run --environment esp32dev
cd ..

echo "=== Checking Python Backend Tests ==="
cd backend
if [ -d ".venv" ]; then
  source .venv/bin/activate
fi
PYTHONPATH=. pytest tests/test_api.py
cd ..

echo "=== Build and Checks Completed Successfully! ==="
