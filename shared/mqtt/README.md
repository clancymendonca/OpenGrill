# Shared MQTT Topic Structure

This directory documents the MQTT telemetry and commands topic layout.

## Topics Map

### Telemetry (Device -> Cloud)
- Topic: `device/{device_mac}/status`
- Payload: JSON status (Temperatures, states, errors).

### Control Commands (Cloud/App -> Device)
- Topic: `device/{device_mac}/command`
- Payloads:
  - `{"command": "START"}`
  - `{"command": "STOP"}`
  - `{"command": "FLIP"}`
  - `{"command": "LIFT"}`
  - `{"command": "LOWER"}`
  - `{"command": "RESET"}`
  - `{"command": "EMERGENCY_STOP"}`
