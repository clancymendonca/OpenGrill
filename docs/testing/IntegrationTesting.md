# Integration Testing Guide

This document describes end-to-end integration testing.

## 1. Local Stack Integration
To verify communication flows between the ESP32, MQTT, FastAPI, and Mobile clients locally:
1. Spin up the MQTT and DB containers:
   ```bash
   make up
   ```
2. Start the FastAPI API backend:
   ```bash
   make backend
   ```
3. Run the Wokwi ESP32 simulation to confirm status messages are publishing correctly to MQTT.
4. Launch the Mobile Client (`make mobile`) and verify that diagnostics metrics update dynamically via API requests.
