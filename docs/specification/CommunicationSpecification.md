# Communication Specification

## 1. Purpose
Defines data serialization formats, security handshakes, and transmission topics.

## 2. Scope
Applies to BLE provisioning services, FastAPI REST routes, and MQTT broker subscriptions.

## 3. Requirements
- **BLE GATT**: Exposes a configuration service with SSID and PASS characteristics.
- **REST API**: JSON payloads over HTTPS utilizing OAuth2 JWT bearer tokens.
- **MQTT Topics**: Devices publish to `device/{mac}/status` and subscribe to `device/{mac}/command`.

## 4. Constraints
- Latency for MQTT commands must not exceed 250ms.
- Session tokens must expire after 60 minutes.

## 5. Future Expansion
- Offline fallback cache for storing telemetry packets if WiFi goes offline temporarily.
