# OpenGrill 🍖🔥

<p align="center">
  <img src="assets/logo/logo.png" alt="OpenGrill Logo" width="200" height="200" />
</p>

<p align="center">
  <strong>An open-source smart grilling platform powered by ESP32, FastAPI, React Native, and Open Hardware.</strong>
</p>

<p align="center">
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-Multi--License-blue.svg" alt="License Badge" /></a>
  <a href="https://platformio.org"><img src="https://img.shields.io/badge/PlatformIO-v6.0+-orange.svg" alt="PlatformIO Badge" /></a>
  <a href="https://www.espressif.com/en/products/socs/esp32-s3"><img src="https://img.shields.io/badge/ESP32--S3-Dual--Core-red.svg" alt="ESP32 Badge" /></a>
  <a href="https://fastapi.tiangolo.com"><img src="https://img.shields.io/badge/FastAPI-v0.100+-green.svg" alt="FastAPI Badge" /></a>
  <a href="https://reactnative.dev"><img src="https://img.shields.io/badge/React%20Native-0.72+-blue.svg" alt="React Native Badge" /></a>
  <a href="https://www.python.org"><img src="https://img.shields.io/badge/Python-3.10+-yellow.svg" alt="Python Badge" /></a>
  <a href="https://www.typescriptlang.org"><img src="https://img.shields.io/badge/TypeScript-v5.0-blue.svg" alt="TypeScript Badge" /></a>
  <a href="https://github.com/features/actions"><img src="https://img.shields.io/badge/CI/CD-GitHub%20Actions-brightgreen.svg" alt="GitHub Actions Badge" /></a>
  <a href="https://github.com/psf/black"><img src="https://img.shields.io/badge/code%20style-black-000000.svg" alt="Code Style Badge" /></a>
  <a href="VERSION"><img src="https://img.shields.io/badge/Version-0.1.0--alpha-blueviolet.svg" alt="Version Badge" /></a>
  <a href="https://opensource.org"><img src="https://img.shields.io/badge/Open%20Source-%E2%9D%A4-red.svg" alt="Open Source Badge" /></a>
</p>

---

## 📖 Project Description

OpenGrill is an end-to-end, open-source ecosystem designed to automate and monitor BBQ smoking and grilling. It integrates precision ESP32-S3 firmware, a reliable FastAPI cloud backend, and a cross-platform React Native mobile client. With features like automated draft-fan PID controller tuning, thermocouple reading filters, physical safety boundaries, and offline simulation via Wokwi, OpenGrill brings enterprise-level industrial automation to the backyard pitmaster.

Whether you're developing custom grilling hardware, integrating smart sensors, or writing BBQ cook logging algorithms, OpenGrill provides a fully transparent, modular, and open codebase to realize your projects.

---

## ✨ Features

- **Precision Firmware**: FreeRTOS-based ESP32-S3 software featuring non-blocking temperature loop polling (DS18B20 1-Wire & K-type thermocouples), PID controller fan-speed adjustments, and Hall-effect safety interrupts.
- **Wokwi Simulator**: Fully simulated hardware environment inside VS Code. Develop and test firmware logic without physical hardware!
- **FastAPI Cloud Backend**: Modern Python API using clean architecture. Handles secure user logins, real-time MQTT telemetry pipelines, and Over-The-Air (OTA) firmware checking models.
- **React Native Mobile App**: Stunning, interactive dashboards built with Expo, TypeScript, Zustand, and TanStack Query. Features real-time charts, active alarms, and remote cook profile controls.
- **Open Hardware**: Enclosures designed using FreeCAD, and schematic layouts designed using KiCad. Engineered to withstand high-temperature environments.

---

## 📐 System Architecture

OpenGrill components are asynchronous and coordinate via secure REST endpoints and a central MQTT broker.

```mermaid
graph TD
    subgraph Mobile Client
        RN[React Native App]
    end

    subgraph Cloud Infrastructure
        API[FastAPI Backend]
        DB[(PostgreSQL)]
        MQTT[Mosquitto MQTT Broker]
    end

    subgraph Physical Hardware
        ESP[ESP32-S3 Firmware]
        Probe[DS18B20 / Thermocouples]
        Motor[Servo / Draft Fan]
        OLED[OLED SSD1306 Display]
    end

    RN -- HTTPS / JWT --> API
    RN -- MQTT / WebSockets --> MQTT
    API -- SQLAlchemy --> DB
    ESP -- MQTT Telemetry --> MQTT
    ESP -- HTTPS OTA Checks --> API
    ESP -- Reading --> Probe
    ESP -- Control / PWM --> Motor
    ESP -- Render --> OLED
```

---

## 🗂️ Repository Structure

```text
OpenGrill/
├── .github/                  # Community configurations, issue and PR templates
├── firmware/                 # ESP32-S3 Firmware (PlatformIO + FreeRTOS + C++)
├── backend/                  # FastAPI Cloud Backend (Python + PostgreSQL + Pytest)
├── mobile/                   # React Native Client (TypeScript + Expo + Zustand)
├── shared/                   # Shared JSON schemas, MQTT topics, API contracts
├── scripts/                  # Automated helper scripts (build, flash, docker-compose)
├── database/                 # PostgreSQL migrations and default seeding profiles
├── docs/                     # Design document folders split by domain
├── cad/                      # 3D enclosures, STEP and STL models
├── pcb/                      # KiCad electrical diagrams and gerbers
├── infrastructure/           # Docker environments & reverse proxy configuration
└── ml/                       # Telemetry cook logs and future ML pipelines
```

---

## 🛠️ Technology Stack

| Layer | Technology | Description |
|---|---|---|
| **Firmware** | ESP32-S3, PlatformIO, Arduino, FreeRTOS | Multi-threaded controller logic |
| **Backend** | Python 3.10+, FastAPI, SQLAlchemy, Alembic | Async API endpoints & JWT authentication |
| **Mobile App** | React Native, TypeScript, Expo, Zustand | Multi-platform application client |
| **Database** | PostgreSQL | Cook profiles, logs, and telemetry store |
| **Broker** | Mosquitto (MQTT) | Low-latency message distribution |
| **Simulation** | Wokwi VS Code Extension | Virtual breadboard prototyping |
| **CAD/EDA** | KiCad 7.0, FreeCAD | Circuit schematics, PCB layouts, cases |

---

## 🚀 Quick Start

Ensure you have **Docker**, **Node.js 18+**, **Python 3.10+**, and **PlatformIO** installed.

### 1. Infrastructure Setup (Docker)
Start the PostgreSQL database and Mosquitto MQTT broker:
```bash
docker-compose -f infrastructure/docker-compose.yml up -d
```

### 2. Backend Setup
Create a virtual environment and run the development server:
```bash
cd backend
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
make backend
```

### 3. Mobile Setup
Install dependencies and run the Metro bundler:
```bash
cd mobile
npm install
make mobile
```

### 4. Firmware Setup
Compile the ESP32-S3 firmware and flash your physical controller:
```bash
cd firmware
make build
make flash
```
*For software-only testing, open the directory in VS Code and launch the **Wokwi Simulator**.*

---

## 📸 Screenshots & Previews

We believe in open development. Here is what the current release looks like:

| Mobile App Dashboard | Wokwi Hardware Simulation |
| :---: | :---: |
| ![Mobile App Preview](assets/screenshots/mobile_app.png) | ![Wokwi Simulation](assets/screenshots/wokwi_simulation.png) |
| **ESP32 Firmware Shell** | **CAD Enclosure Design** |
| ![Firmware Preview](assets/screenshots/firmware_output.png) | ![CAD Design Preview](assets/screenshots/cad_design.png) |
| **PCB KiCad Layout** | **Modular Architecture Block** |
| ![PCB Layout Preview](assets/screenshots/pcb_layout.png) | ![Architecture Diagram Preview](assets/screenshots/architecture_diagram.png) |

---

## 🗺️ Roadmap

- [x] **Phase 1: Core Firmware Development** - Button inputs, SSD1306 rendering, sensor polling.
- [x] **Phase 2: Automated Simulation** - Decoupled state machine testing via Wokwi.
- [x] **Phase 3: IoT Networking** - BLE GATT services, Wi-Fi management, NVS parameters.
- [x] **Phase 4: Cloud Syncing** - JWT logins, API models, MQTT telemetries, OTA updates.
- [x] **Phase 5: Predictive Analytics** - Data schema logs and cook curve reviews.
- [ ] **Phase 6: Production Hardware** - High-temperature IP54 custom ESP32-S3 PCB and enclosures.
- [ ] **Phase 7: Safety Certifications** - EMC compliance, food safety testing, and public hardware manufacturing.

For the detailed execution timeline, check [Roadmap.md](file:///home/clancy_mendonca/Prototype/OpenGrill/docs/Roadmap.md).

---

## 🤝 Contributing

Contributions are what make the open-source community an amazing place to learn, inspire, and create. Any contributions you make are **greatly appreciated**.

Please read our [Contributing Guide](file:///home/clancy_mendonca/Prototype/OpenGrill/.github/CONTRIBUTING.md) to understand our branching strategy, coding standards, and pull request process.

All participants must abide by our [Code of Conduct](file:///home/clancy_mendonca/Prototype/OpenGrill/CODE_OF_CONDUCT.md).

---

## 🛡️ License

OpenGrill is a multi-discipline project. We use different open licenses to match the needs of firmware, software, and hardware components:

- **Firmware**: Apache License 2.0 (with patent grants)
- **Backend & Mobile**: MIT License (highly permissive)
- **CAD & PCB Hardware**: CERN Open Hardware Licence (CERN-OHL-W v2)
- **Documentation**: CC-BY-4.0

For full details, please refer to [LICENSING_GUIDE.md](file:///home/clancy_mendonca/Prototype/OpenGrill/docs/community/LICENSING_GUIDE.md).

---

## 💬 Community

- **Support & Questions**: Post in [GitHub Discussions Help](https://github.com/OpenGrill/OpenGrill/discussions/categories/help) or reach out via email.
- **Feature Ideation**: Pitch your concepts in [GitHub Discussions Ideas](https://github.com/OpenGrill/OpenGrill/discussions/categories/ideas).
- **Vulnerability Reporting**: See [SECURITY.md](file:///home/clancy_mendonca/Prototype/OpenGrill/.github/SECURITY.md) for secure reporting.

---

## 🎁 Acknowledgements

- [Home Assistant](https://github.com/home-assistant/core) for dashboard inspiration.
- [ESPHome](https://github.com/esphome/esphome) for excellent ESP32 architectural patterns.
- [Wokwi](https://wokwi.com) for their awesome simulation toolchain.
- The open hardware community for fostering collaborative designs.
