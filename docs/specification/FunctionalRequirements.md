# Functional Requirements Specification

## 1. Purpose
Defines the core operational capabilities, user experiences, and controller logic expected from the OpenGrill.

## 2. Scope
Applies to the ESP32-S3 firmware state machine, local manual push buttons, OLED status screens, API routers, and remote mobile actions.

## 3. Requirements
- **Cooking Sequence Automation**: Preheats, lowers grill, executes cooks timer, prompts user flips, and sounds completion alarms.
- **Physical Controls**: Manual buttons for START, FLIP, and EMERGENCY STOP actions.
- **Remote Controls**: Mobile client capability to pause, resume, and command stops via MQTT.
- **Vitals Monitoring**: Live telemetry updates for core heap blocks, wear indicators, and sensor link status.

## 4. Constraints
- Cooking temperature checks must execute at least once per second (1 Hz).
- Hardware actions (e.g. lift/lower) must automatically pause if temperature limits are exceeded.

## 5. Future Expansion
- Automatic recipe recommendation based on historical user rating indexes.
