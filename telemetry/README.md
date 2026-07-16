# Telemetry and Event Logging Directory

This directory details the telemetry specifications, event models, JSON schemas, metrics, and MQTT communication payloads used across the OpenGrill ecosystem.

## Purpose
To establish a rigorous data specification for all client-to-cloud events, ensuring uniform parsing, analytics mapping, and monitoring dashboard configuration.

## Contents
- **[events/](file:///home/clancy_mendonca/Prototype/OpenGrill/telemetry/events/)**: Event ID classification tables and logging severity schemas.
- **[metrics/](file:///home/clancy_mendonca/Prototype/OpenGrill/telemetry/metrics/)**: Core KPI and performance metrics definitions (e.g. RSSI stability, sensor drift, CPU cycle limits).
- **[logs/](file:///home/clancy_mendonca/Prototype/OpenGrill/telemetry/logs/)**: Raw logging payload formats and diagnostics schemas.
- **[mqtt/](file:///home/clancy_mendonca/Prototype/OpenGrill/telemetry/mqtt/)**: MQTT topic design sheets and request-response payload specs.
- **[json/](file:///home/clancy_mendonca/Prototype/OpenGrill/telemetry/json/)**: Master JSON-Schema definitions for automated validator engines.

---

## Telemetry MQTT Payload Schema

All periodic device data is published to topic:
`telemetry/{client_mac}/state`

### JSON Payload Schema
```json
{
  "timestamp": 1752768000,
  "device_id": "30:AE:A4:07:0D:64",
  "firmware": "0.1.0-alpha",
  "status": "COOKING",
  "temperatures": {
    "ambient": 112.5,
    "probes": [62.0, null, null, null]
  },
  "fan_speed_pct": 45,
  "wifi_rssi": -65,
  "lid_open": false,
  "battery_pct": 98
}
```

## Core Event IDs

| Event ID | Name | Severity | Description |
| :--- | :--- | :--- | :--- |
| **EVT-SYS-100** | System Boot | INFO | ESP32 successfully booted and initialized drivers |
| **EVT-CON-101** | Wi-Fi Connected | INFO | Connected to local AP and received IP |
| **EVT-CON-102** | Wi-Fi Disconnected | WARNING | Connection lost. Attempting auto-reconnect |
| **EVT-SNS-201** | Probe Disconnect | WARNING | Probe port went open-circuit during active session |
| **EVT-SNS-202** | Over-Temperature | CRITICAL | Ambient temperature exceeded 250 C safety limit |
| **EVT-ACT-301** | Fan Failure | CRITICAL | Fan motor feedback loop shows zero RPM despite PWM |

## Core Metric Definitions

- **`ambient_temp_c`**: Ambient chamber temperature in Celsius. Range: `[-40.0, 300.0]`. Resolution: `0.1`.
- **`probe_temp_c`**: Food probe temperature. Range: `[-40.0, 300.0]`.
- **`fan_duty_cycle`**: PWM percentage applied to air fan. Range: `[0, 100]`.
- **`wifi_signal_dbm`**: Received Signal Strength Indicator (RSSI) of the Wi-Fi client. Unit: `dBm`. Target: `>-75 dBm`.
- **`heap_free_bytes`**: Free RAM available on the ESP32 heap. Target: `>45000 bytes` for stability.

## Naming Convention
- Schema Files: `schema-[FOLDER_PREFIX]_[description].json`
- Specifications: `spec-[FOLDER_PREFIX]_[description].md`

## Usage
Firmware developers must match MQTT serialization to these schemas. Backend developers use the JSON-schemas to validate incoming messages.
