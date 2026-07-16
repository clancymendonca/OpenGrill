# ADR 0005: Choice of MQTT Protocol for Direct Real-Time Communications

## Status
Approved

## Context
The ESP32 controller and the mobile client application need to communicate in real-time. Specifically, when the user presses "EMERGENCY STOP" or triggers a manual "FLIP" request, the latency must be minimal, and the message format must be extremely lightweight to conserve microcontroller memory.

## Decision
We chose **MQTT** (Message Queuing Telemetry Transport) over standard HTTPS polling.

## Consequences
- **Advantages**:
  * Publish/Subscribe decoupled model, enabling the backend, device, and app to listen to topics asynchronously.
  * Very low packet header overhead (2 bytes), minimizing WiFi transmissions.
  * Native support for "Keep Alive" pings to track connection heartbeats.
- **Disadvantages**:
  * Requires setting up and maintaining an external MQTT Broker (e.g. Mosquitto).
