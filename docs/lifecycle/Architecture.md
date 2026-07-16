# Product Lifecycle: Architecture Phase

The Architecture Phase establishes the high-level system partitioning, technology stack choices, electrical schematics, and mechanical parameters.

## 1. Component Partitioning
- **Hardware/Electronics**: ESP32-S3 MCU, MAX31855 thermocouple amplifiers, hall-effect lid sensor, 12V PWM fan controller.
- **Embedded Firmware**: FreeRTOS-based ESP-IDF/Arduino code, coordinating SPI driver tasks, NVS data structures, and MQTT networking threads.
- **Cloud Backend**: FastAPI python service, PostgreSQL persistence, and EMQX MQTT Broker.
- **Mobile Client**: React Native application communicating over WebSockets/HTTPS APIs.

## 2. Communications Architecture
- **Local Interface**: Bluetooth Low Energy (BLE) for pairing and local configurations.
- **Remote Interface**: MQTT over TLS v1.3 for telemetry and commands.
