# OpenGrill Full System Architecture Specifications

This document defines the comprehensive software, hardware, and communications architecture for the commercial-grade OpenGrill IoT cooking platform.

---

## 1. System Topology Overview

The OpenGrill is designed as a decoupled, multi-layered IoT platform. Real-time motor sweeps, thermal sensors, and safety overrides are managed at the edge, while heavy compute (statistics aggregation, user authentication, and machine learning predictions) is offloaded to the FastAPI cloud service.

```text
                  +---------------------------+
                  |  React Native Mobile App  |
                  |  (TS + Zustand + Query)   |
                  +-------------+-------------+
                                |
                   HTTPS / MQTT | (Dual Path)
                                v
                  +-------------+-------------+
                  |      FastAPI Backend      |
                  |    (PostgreSQL + JWT)     |
                  +-------------+-------------+
                                |
                     MQTT / BLE | (Control Path)
                                v
                  +-------------+-------------+
                  |     ESP32-S3 Firmware     |
                  |    (PlatformIO + RTOS)    |
                  +---------------------------+
```

---

## 2. Firmware Architecture (ESP32-S3)

The firmware is built using the **Arduino Framework** running on top of **FreeRTOS** on the dual-core ESP32-S3.

```text
               +-----------------------------------------+
               |              main.cpp Boot              |
               +--------------------+--------------------+
                                    |
                                    v
               +--------------------+--------------------+
               |           FreeRTOS Scheduler            |
               +----------+------------------+-----------+
                          |                  |
         (High Priority)  v                  v  (Low Priority)
               +----------+---------+  +-----+--------------+
               |  Thermal Safety &  |  | WiFi, BLE & MQTT   |
               |  Limit Switch Loop |  | Telemetry Task     |
               +--------------------+  +--------------------+
```

### FreeRTOS Multitasking Model
- **Task A (Core 0 - High Priority)**: Monitors temperature sensors and button inputs. Executes the central state machine and safety overrides.
- **Task B (Core 1 - Low Priority)**: Handles WiFi networking status, reads BLE provisioning requests, polls the MQTT broker, and publishes telemetry diagnostics.

### Core Firmware Modules
1. **[StateMachine](file:///home/clancy_mendonca/Prototype/OpenGrill/firmware/src/StateMachine.cpp)**: Coordinative hub mapping system transitions (`BOOT` ➔ `READY` ➔ `PREHEATING` ➔ `COOKING` ➔ `FLIP` ➔ `FINISHED` ➔ `ERROR`).
2. **[TelemetryManager](file:///home/clancy_mendonca/Prototype/OpenGrill/firmware/src/TelemetryManager.cpp)**: Serializes hardware vitals (free heap blocks, WiFi RSSI, sensor status, wear metrics) and streams them to the cloud.
3. **[StorageManager](file:///home/clancy_mendonca/Prototype/OpenGrill/firmware/src/StorageManager.cpp)**: Manages NVS persistent values (cumulative wear minutes, cooks count) to optimize flash lifespan.
4. **[BLEManager](file:///home/clancy_mendonca/Prototype/OpenGrill/firmware/src/BLEManager.cpp)**: Launches custom GATT provisioning profiles to save WiFi SSIDs and passwords.
5. **[MQTTManager](file:///home/clancy_mendonca/Prototype/OpenGrill/firmware/src/MQTTManager.cpp)**: Exposes topic listeners for remote manual controls and parameters tuning.

---

## 3. Backend Cloud Architecture (FastAPI)

The FastAPI backend is structured following Clean Architecture principles to keep route logic separated from database tables:

```text
  Client Request  ➔  APIRouters  ➔  Business Services  ➔  Repositories  ➔  PostgreSQL DB
```

### Database Entity Model
- **Users**: Authentication records utilizing bcrypt-hashed security.
- **Devices**: Grills associated with active users.
- **Recipes**: Default cooking templates (e.g. Chicken, Fish presets) and custom configurations.
- **Cooking Sessions**: Telemetry archives detailing target temperatures, max/min/average temperatures, and errors.
- **Device Diagnostics**: Streams hardware vitals (RSSI, free heap, motor runtimes, hall sensors, and cleaning alerts).

### Async Operations
- High concurrency diagnostic streams are ingested asynchronously.
- Automatic maintenance logic runs triggers (e.g. flagging `cleaning_required` once `cooks_count` reaches 10) to alert the user.

---

## 4. Mobile Client Architecture (React Native)

The React Native application handles local settings and server queries utilizing TypeScript:

```text
                       +----------------------+
                       |     App.tsx Root     |
                       +----------+-----------+
                                  |
                                  v
                       +----------+-----------+
                       |  QueryClientProvider |
                       +----------+-----------+
                                  |
            +---------------------+---------------------+
            v                                           v
  +---------+---------+                       +---------+---------+
  |   Zustand Store   |                       |  TanStack Query   |
  |  (useAppStore)    |                       |    (custom hooks) |
  +---------+---------+                       +---------+---------+
            |                                           |
            +---------------------+---------------------+
                                  |
                                  v
                       +----------+-----------+
                       |      Tab Screen      |
                       |  (Render UI Layout)  |
                       +----------------------+
```

- **API Queries (`useQuery`)**: Auto-polls device diagnostics every 5 seconds to show live heat updates.
- **API Mutations (`useMutation`)**: Invalidates query keys upon custom recipes addition to automatically redraw screens.
- **State Store (`useAppStore`)**: Caches MAC addresses and active JWT tokens.

---

## 5. Protocols & Direct Interfaces

### 1. Bluetooth Low Energy (BLE) Provisioning GATT Service
- **Service UUID**: `4fafc201-1fb5-459e-8fcc-c5c9c331914b`
- **SSID Characteristic UUID**: `beb5483e-36e1-4688-b7f5-ea07361b26a8` (Writable)
- **Password Characteristic UUID**: `cba1092e-36e1-4688-b7f5-ea07361b26a8` (Writable)

### 2. MQTT Topic Strategy
- **Telemetry**: `device/{mac}/status` (JSON packet published every 2 seconds).
- **Remote Operations**: `device/{mac}/command` (Listens for `START`, `STOP`, `FLIP`, `LIFT`, `LOWER`, `RESET`, `EMERGENCY_STOP`).
