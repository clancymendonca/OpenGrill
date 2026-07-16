# OpenGrill Repository Architecture Specification

This document details the complete directory hierarchy and root configuration structure for the commercial-grade **OpenGrill** IoT cooking platform. 

The repository is structured as a **monorepo** designed to support cross-functional collaboration among:
- **Firmware Engineers** (ESP32-S3 / C++)
- **Backend Engineers** (FastAPI / PostgreSQL / MQTT)
- **Mobile Engineers** (React Native / TypeScript)
- **Mechanical Engineers** (CAD / FreeCAD)
- **Electronics & PCB Engineers** (KiCad / Schematics / BOM)
- **ML/Data Scientists** (Python / Jupyter / Predictive Telemetry)
- **DevOps & Infrastructure Engineers** (Docker / Terraform / K8s / CI-CD)
- **Quality Assurance & Test Engineers** (Automated QA / HIL / SIL testing)
- **Manufacturing & Compliance Teams** (Factory tooling / certification)

---

## 1. Directory Tree Overview

Below is the complete architectural layout of the monorepo, showing all systems, hardware designs, simulation environments, cloud services, and release targets.

```text
OpenGrill/ (Repository Root)
├── .github/                       # GitHub Actions workflows and templates
├── .vscode/                       # VS Code workspace settings
├── assets/                        # Global branding, media, and marketing assets
├── backend/                       # FastAPI Cloud Service (Clean Architecture)
├── cad/                           # 3D Mechanical CAD projects
├── database/                      # Relational schema, migrations, and backups
├── design/                        # UI/UX wireframes, branding, and assets
├── docs/                          # Comprehensive technical documentation
├── electronics/                   # Wiring, calculations, and schematics
├── firmware/                      # ESP32-S3 C++ Firmware (PlatformIO Project)
├── hardware/                      # Mechanical assemblies and components
├── infrastructure/                # IaC, Docker, Nginx, and cloud configs
├── ml/                            # Machine learning model training and inference
├── mobile/                        # React Native Mobile App (Feature-Based)
├── pcb/                           # KiCad schematics and Gerber outputs
├── release/                       # Output directory for production build artifacts
├── research/                      # Scientific literature and benchmarks
├── scripts/                       # Automation scripts for build, flash, and deploy
├── shared/                        # Shared contracts (schemas, APIs, MQTT topics)
├── simulation/                    # Simulators (Wokwi, mock telemetries)
├── testing/                       # Global end-to-end integration and QA suites
└── tools/                         # Operational helper tools (calibration, serial)
```

---

## 2. Detailed Folder Architecture

### 📁 `.github/`
Manages repository workflow templates and Continuous Integration/Continuous Deployment (CI/CD) pipelines.
- `workflows/` - YAML definitions for GitHub Actions pipelines (firmware build verification, backend API unit tests, mobile app linting/building, and auto-generated API clients).
- `ISSUE_TEMPLATE/` - Standardized issue templates for reporting bugs, requesting features, and hardware failure analysis.
- `pull_request_template.md` - Checklist enforcing pre-commit hook completion, passing tests, and compliance validation before merging.

### 📁 `assets/`
Centralized repository for global visual resources, preventing duplication across the backend, website, and mobile repositories.
- `logo/` - Scalable Vector Graphics (SVG) and raster files for product logos.
- `icons/` - Main launcher icons for iOS, Android, and web dashboards.
- `photos/` - Product imagery, wiring schematics photos, and PCB layouts.
- `animations/` - Lottie and GIF files used in the mobile onboarding and cooking status screens.
- `screenshots/` - App store store assets and documentation graphics.
- `videos/` - Assembling tutorials, maintenance demonstrations, and promotional guides.

### 📁 `backend/`
The enterprise FastAPI backend. It utilizes **Clean Architecture** principles to isolate the core domain logic from routers, databases, and third-party APIs.
- `alembic/` - Database schema migrations tracked via Alembic.
- `tests/` - Backend testing suites (unit tests for services, integration tests for API endpoints, and mock MQTT connections).
- `scripts/` - Script utilities for backend maintenance, database seeding, and performance logging.
- `logs/` - Target folder for local runtime server logs.
- `app/`
  - `api/` - Presentation layer routing incoming HTTP traffic.
    - `routers/` - Declarative FastAPI routes grouped by resource (e.g., `users.py`, `devices.py`, `recipes.py`, `sessions.py`, `ota.py`).
    - `controllers/` - Resolvers containing input mapping that delegate requests to underlying business services.
    - `middleware/` - Request hooks for JWT validation, CORS, API rate-limiting, and metric logging.
  - `core/` - Application-wide configuration and foundational drivers.
    - `auth/` - Token handling, bcrypt hashers, and OAuth2 flow configurations.
    - `security/` - Cryptographic parameters, API keys, and injection filters.
    - `config.py` - Pydantic base settings class mapping environment variables.
    - `database.py` - Database session setups, connection pooling, and base class models.
  - `services/` - Pure domain logic services.
    - `recipes/` - Logic for custom recipe configurations and preset optimizations.
    - `sessions/` - Tracking cooking sessions, calculating historical temperature profiles.
    - `analytics/` - Analysis engines evaluating heating rates, cook errors, and battery health.
    - `notifications/` - Multi-channel alerts engine routing to push notifications, emails, or SMS.
    - `firmware/` - Handles binary stream generation for firmware OTA updates.
    - `devices/` - Device twin tracking, device ownership mapping, and state verification.
  - `repositories/` - Data access abstractions (Repository Pattern) isolating SQL commands from service code.
  - `models/` - SQLAlchemy data schema representations of DB tables.
  - `schemas/` - Pydantic data schemas validating incoming requests and outcoming payloads.
  - `utils/` - Global helpers, thermal converters, and mathematical calculators.
  - `workers/` - Background tasks workers (e.g., Celery/Redis) processing long-running jobs.
  - `events/` - Message routers managing non-HTTP communications.
    - `mqtt/` - MQTT client loop listeners parsing incoming broker topics.
    - `telemetry/` - Decodes and streams incoming high-speed device reports.

### 📁 `cad/`
Stores the mechanical structural assets of the OpenGrill enclosure and accessories.
- `freecad/` - Source models files (`.FCStd`) for parametric designs.
- `step/` - High-precision STEP files for fabrication or importing into other engineering CAD projects.
- `stl/` - Stereolithography files optimized for physical 3D prototyping prints.
- `dxf/` - 2D drawing exchange vector layout maps for sheet metal laser cutting.
- `renders/` - Photorealistic visual representations of the structural grill layout.

### 📁 `database/`
Dedicated database assets layer, allowing SQL lifecycle tracking independent of FastAPI.
- `schema/` - Baseline database schemas (DDL) for users, sessions, devices, and logs.
- `migrations/` - Raw SQL migration scripts, keeping track of table changes.
- `seed/` - Default system configuration presets (e.g., standard USDA cooking temperatures, default factory recipe setups).
- `views/` - Relational query views aggregating usage telemetry metrics.
- `functions/` - Database-level functions (e.g., calculations of running averages).
- `procedures/` - Stored procedures executing database cleanup routines.
- `backups/` - Database snapshot files and automated backup schedules.

### 📁 `design/`
Visual layout guidelines, wireframes, and developer interface rules.
- `figma/` - Figma workspace maps, documentation links, and offline layout drafts.
- `wireframes/` - Low-fidelity sketches showing screen navigations and layout concepts.
- `branding/` - Guidelines on color schemes, typography, and standard brand rules.
- `icons/` - Vector collections of app navigation icons.
- `ui/` - High-fidelity mockup pages of mobile views.
- `ux/` - Customer journey maps, screen transition patterns, and user experience specifications.

### 📁 `docs/`
Technical and operational documentation, organized by system layer.
- `architecture/` - Decoupled overview charts, state tables, and system interaction specifications.
- `api/` - Interactive Swagger specifications and markdown documents detailing API routes.
- `firmware/` - Register maps, state transition loops, and driver guidelines.
- `backend/` - Infrastructure topologies, database relations, and caching documentation.
- `mobile/` - Navigation workflows, local store architectures, and push-notifications setups.
- `electronics/` - Pinouts, wiring diagrams, and power constraints metrics.
- `mechanical/` - Exploded views guides, structural physical limitations, and maintenance routines.
- `deployment/` - Staging deploy steps, AWS setups, DNS configurations, and Nginx configurations.
- `testing/` - Quality check targets, unit metrics, and physical tests procedures.
- `pcb/` - PCB layers descriptions, routing limitations, and electrical validation specifications.
- `cad/` - Enclosure dimensions, fit testing logs.
- `ml/` - ML algorithm specifications, training datasets structures, and precision calculations.
- `adr/` - Architectural Decision Records tracking key technological pivots.
- `specification/` - Detailed product requirements specification documents.
- `roadmap/` - Milestones and development tracks.
- `meeting-notes/` - Logs of design and development alignment discussions.

### 📁 `electronics/`
Contains system-level electrical engineering designs and calculations.
- `bom/` - Global hardware Bill of Materials linking components to suppliers (DigiKey, Mouser) and part numbers.
- `datasheets/` - PDF files detailing components (MCU, power chips, temperature probes, sensor buffers).
- `schematics/` - High-level system-wide electrical diagrams.
- `wiring/` - Cable harness guides and wire layout termination paths.
- `calculations/` - Power budgets spreadsheets, thermal evaluations, and RF link calculations.
- `connectors/` - Standard ports maps (USB-C, probe sockets, AC power inputs).
- `power/` - Power distribution schematics, switching regulators, battery backups.
- `thermal/` - Heat distribution reviews, thermal pads, heatsinks, dissipation strategies.
- `testing/` - Electrical bench test protocols, multimeter points, osciloscopes maps.

### 📁 `firmware/`
The PlatformIO firmware workspace tailored for the dual-core ESP32-S3 microcontroller.
- `config/` - Partition mapping files (`partitions.csv`), SDK configurations (`sdkconfig.defaults`), and build target environments.
- `test/` - Native unit tests and physical target tests run via PlatformIO test runners.
- `docs/` - Local API maps, board hardware specs, and pin configuration guidelines.
- `include/` - Global headers, constants (`pins.h`), and configuration structures (`config.h`).
- `src/` - Core firmware application execution.
  - `boot/` - Secure bootloaders setups and physical partition initialization.
  - `hal/` - Hardware Abstraction Layer, wrapping microcontroller-specific SDK APIs (Arduino/ESP-IDF).
  - `controllers/` - Actuators controls (e.g., motor sweep controller, thermal controller, safety controller).
  - `managers/` - System logic orchestration.
    - `network/` - WiFi driver loop interfaces, signal RSSI managers.
    - `storage/` - Flash Non-Volatile Storage (NVS) wear-leveling managers saving user profiles and settings.
    - `ota/` - Logic for downloading and flashing firmware updates securely.
    - `logging/` - Flash-backed circular logger, formatting logs.
    - `security/` - Cryptographic signature checkers, secure boot verifications.
    - `diagnostics/` - Power-on Self-test (POST) sequences and runtime system assertions.
  - `services/` - Multi-tasking application routines.
    - `state_machine/` - Core system state control loop (e.g., `PREHEATING`, `COOKING`, `FLIP`).
    - `tasks/` - FreeRTOS task schedules (Core 0 safety routines vs. Core 1 cloud publishing).
    - `communication/` - Communication wrappers.
      - `ble/` - Provisioning services, advertising characteristics.
      - `mqtt/` - MQTT command handlers and subscription interfaces.
      - `protocols/` - Formatting of JSON packets and telemetry serialization.
- `lib/` - Custom driver interfaces and components.
  - `drivers/` - Low-level hardware drivers (DS18B20 1-wire, PWM motor driver).
  - `sensors/` - Wrappers for physical sensors, implementing digital filters and error fallbacks.
  - `motors/` - Physical motor controllers (lift assembly actuators, mechanical flipping hinges).

### 📁 `hardware/`
Details the mechanical engineering design components of the OpenGrill.
- `frame/` - Structural support components, steel frames, and heat shielding brackets.
- `lift/` - Motorized mechanism files raising/lowering the cooking grate.
- `flip/` - Automated spatulas/clamps mechanisms for turning foods.
- `firebox/` - Charcoal/gas combustion designs, burner configurations, and airflow vents.
- `blower/` - Blower fans and duct designs.
- `enclosure/` - Weatherproof case, control panels, screen glass, and outer shell designs.
- `manufacturing/` - DFMA documentation, sheet metal drawings, and injection mold tolerances.
- `exploded-view/` - High-resolution hardware assemblies and mounting instruction charts.

### 📁 `infrastructure/`
Contains configurations for local development and cloud production operations.
- `docker/` - Dockerfiles and docker-compose templates hosting backend containers, database services, and MQTT brokers.
- `nginx/` - Reverse proxy maps, SSL/TLS parameter definitions, and rate-limiting scripts.
- `terraform/` - Infrastructure as Code (IaC) configuration scripts provisioning cloud nodes (AWS, GCP, etc.).
- `monitoring/` - Configuration setups for Prometheus telemetry logs, Grafana, and Alertmanager.
- `github-actions/` - Self-hosted runner templates and security key management configurations.
- `kubernetes/` - Production orchestration settings (Helm files, deploy scripts, service maps, ingress).

### 📁 `ml/`
Machine Learning workspace for predictive cooking analysis (e.g., predicting target thermal curves, preheat times, and burger flipping triggers).
- `datasets/` - Pre-recorded telemetry CSV samples linking thermal rates to meat doneness.
- `training/` - Model training logic, pipeline definitions, and data pre-processing scripts.
- `models/` - Serialized ML model files (`.onnx`, `.tflite` for edge, or serialized weights packages).
- `evaluation/` - Precision/recall analyses, loss curves, verification logs.
- `inference/` - Real-time calculation models validating active session sensors.
- `notebooks/` - Jupyter Notebooks detailing exploratory data analysis (EDA).
- `api/` - Core forecasting API exposing model endpoints to backend servers.

### 📁 `mobile/`
The React Native mobile client written in TypeScript, implementing a **Feature-Based Architecture**.
- `app/` - Central configuration entry point, store declarations, and app providers.
- `src/` - Application core logic folder.
  - `assets/` - Local images, icons, and font files.
  - `components/` - Global, reusable UI components (custom buttons, graph widgets, dial selectors).
  - `features/` - Business domain directories (each containing UI views, selectors, state slices, and custom hooks).
    - `auth/` - Screens and stores managing authentication, JWT tokens, and account setups.
    - `cooking/` - Live cook monitors, target heat adjusters, and flip timers.
    - `recipes/` - Presets lists, custom recipe configuration forms, and USDA database lookup tables.
    - `devices/` - BLE connection step-wizards, status checkers, and OTA progress bars.
    - `analytics/` - Historical charts, cooking statistics, and device maintenance reports.
  - `screens/` - Structural pages mapped to navigation routes.
  - `navigation/` - Navigation layouts (e.g., Tab bar, stack navigator wrappers).
  - `hooks/` - Global custom React hooks (e.g., device status checkers, Bluetooth state listeners).
  - `services/` - Client connections with external systems.
    - `api/` - REST client setups utilizing interceptors for backend requests.
    - `ble/` - BLE driver manager handles pairing, bonding, and writing SSID parameters to the ESP32.
    - `mqtt/` - Local MQTT subscriber listening to real-time status packets when cloud-connected.
    - `storage/` - Key-value persistent caches (MMKV / AsyncStorage wrappers).
  - `state/` - Global state managers (e.g., Zustand state slices).
  - `theme/` - CSS tokens defining colors, grid lines, dark mode switches, and font sets.
  - `constants/` - System-wide configuration limits, error tables, and system parameters.
  - `types/` - TypeScript interface declarations and navigation types.
  - `utils/` - Shared unit converters, date formatters, and network status validation logic.
- `tests/` - Unit tests for custom hooks, component tests, and screen-render verification.

### 📁 `pcb/`
Houses the electrical design files for the printed circuit boards.
- `kicad/` - KiCad PCB schematics, board layout files, and netlists.
- `gerbers/` - Plot and drill outputs sent to PCB production facilities.
- `fabrication/` - Specifications detailing stackup configurations, copper weights, impedance targets, and surface treatments.
- `assembly/` - Assembly maps, Pick-and-Place coordinates listings, and component orientation charts.
- `3d/` - PCB 3D STEP representations validating physical casing fits.
- `libraries/` - Custom KiCad footprint, schematic symbol, and 3D step libraries.

### 📁 `release/`
Outputs directory of versioned targets generated by the CI/CD pipeline, ready for deployment or distribution.
- `firmware/` - Compiled `.bin` production files, partitions tables, and bootloaders.
- `mobile/` - Android bundles (`.aab` / `.apk`) and iOS builds (`.ipa` / testflight links).
- `backend/` - Frozen Docker image configurations and database snapshot profiles.
- `documentation/` - Generated PDF user manuals, developer reference sheets, and compliance documents.

### 📁 `research/`
Exploratory studies, engineering evaluations, and analysis files.
- `papers/` - Literature on thermal physics, meat structure degradation, and temperature modeling.
- `references/` - Standard reference documents (e.g., USDA guidelines, Bluetooth GATT specs).
- `benchmarks/` - Thermal reaction times benchmarks, comparative heat rate reports.
- `competitors/` - Competitive research files, teardown details, and UI pattern notes.
- `notes/` - Technical logs, brainstorm maps, and research records.

### 📁 `scripts/`
Maintenance and tooling automation scripts.
- `build/` - Multi-platform compilation scripts (firmware compiler, backend bundler).
- `flash/` - Scripts flashing targets to hardware boards via PlatformIO.
- `docker/` - Scripts initiating development environments (database servers, message queues).
- `generate/` - Automators generating database schemas, Protobuf buffers, and client libraries.
- `deploy/` - Target deployment scripts routing releases to AWS.
- `backup/` - Automated database snapshots tools.
- `restore/` - Disaster recovery procedures verifying database states.

### 📁 `shared/`
Shared definitions and interface contracts, establishing a single source of truth across systems.
- `api/` - OpenAPI definitions and Swagger schemas mapping FastAPI routers.
- `mqtt/` - YAML/JSON payload templates defining MQTT command sets and telemetry updates.
- `json/` - Static configurations data shared between systems.
- `schemas/` - General model validation rules parsing configurations.
- `contracts/` - Interface data definitions (e.g., Protobuf files) validating cross-system transmissions.

### 📁 `simulation/`
Virtual testing and validation environments.
- `wokwi/` - Wokwi virtual simulator environment files, diagrams, and chip configurations.
- `mock-data/` - Pre-recorded datasets simulating cooking errors, extreme heating spikes, and bad connections.
- `hardware-tests/` - Unit tests verifying custom drivers using mock hardware.
- `integration-tests/` - Tests validating the firmware's ability to process telemetry using mock servers.
- `test-benches/` - Simulator benches verifying firmware behavior under virtual loads.

### 📁 `testing/`
QA and End-to-End integration test configurations.
- `firmware/` - Test protocols verifying safety limits and state changes.
- `backend/` - Server scale tests, database stress checks, and penetration test profiles.
- `mobile/` - Mobile user-flow testing scripts (Detox, Appium).
- `integration/` - E2E tests verifying complete mobile-to-cloud-to-firmware workflows.
- `performance/` - Locust / JMeter configs simulating large fleets of OpenGrill devices.
- `hardware/` - Fatigue, thermal, and vibration test configurations for physical components.

### 📁 `tools/`
Operational and testing utilities.
- `flash/` - Tools flashing microcode onto empty chips in production environments.
- `calibration/` - Calibration offsets generators for temperature probes.
- `serial/` - Customized serial monitoring, shell controls, and log analysis scripts.
- `temperature/` - Mathematical simulation tools to graph sensor response times.
- `generators/` - Scripts generating code maps, configurations, and mock datasets.

---

## 3. Root Files and Configurations

### 📄 `README.md`
The main developer documentation portal. Outlines system components, monorepo guidelines, fast setup instructions, environment dependencies, and onboarding checklists for all engineering teams.

### 📄 `LICENSE`
The legal file specifying ownership, license constraints, and usage permissions of the codebase.

### 📄 `CODE_OF_CONDUCT.md`
Defines professional guidelines, behavioral expectations, and conflict resolution processes for the project contributors.

### 📄 `CONTRIBUTING.md`
Outlines development protocols, branch naming schemes (Git-Flow), code review requirements, and pull request steps.

### 📄 `SECURITY.md`
Specifies vulnerability reporting guidelines, security support terms, and secure disclosure channels.

### 📄 `CHANGELOG.md`
Documents incremental changes (features, bug fixes, breaking changes) implemented in each SemVer release.

### 📄 `VERSION`
A plain-text file containing the current global product version (e.g., `1.2.0`), serving as the single source of truth for CI/CD builds, compilation flags, and releases.

### 📄 `Makefile`
Defines shortcuts for common engineering operations, including building codebases, running test suites, starting local Docker infrastructure, and running schema migrations.

### 📄 `.gitignore`
Prevents local configurations, compile outputs, system files, and secrets (e.g., `.env` files, build logs, cache directories, `.pio` outputs) from being tracked by Git.

### 📄 `.gitattributes`
Configures file-handling instructions for Git, including line ending defaults and tracking files via Git LFS (Large File Storage) for binary CAD/STEP, PCB, and ML weight assets.

### 📄 `.editorconfig`
Establishes unified editor formatting standards (tab sizing, character sets, line endings) across IDEs (VS Code, CLion, PyCharm).

### 📄 `.pre-commit-config.yaml`
Automates pre-commit quality hooks (e.g., formatters like Black, Prettier, Clang-Format, and linters like Flake8, ESLint, cppcheck) before code is committed to Git.

### 📄 `OpenGrill.code-workspace`
A VS Code workspace configuration mapping all directories as a multi-root workspace. This isolates settings, terminal workspaces, extensions, and task runners for the backend, firmware, and mobile projects.

---

## 4. Recommending Missing Folders for Commercial IoT Products

For a commercial IoT product, several standard folder layers are typically missing from consumer or prototype layouts. Adding the following directories will align the repository structure with commercial enterprise engineering standards:

```text
OpenGrill/ (Repository Root)
├── compliance/                   # Regulatory testing, certs, and documents
│   ├── fcc/                      # FCC Part 15 submittals and reports
│   ├── ce/                       # Conformité Européenne compliance
│   ├── ul/                       # UL safety testing logs (grills safety standard UL 1026)
│   └── rohs_weee/                # Hazardous materials & recycling directives
│
├── manufacturing/                # Assembly line configuration, EOL, and fixtures
│   ├── test-fixtures/            # Bed-of-Nails ICT & FCT mechanical design and wiring
│   ├── firmware-flashing/        # Factory mass flashing tools & production configurations
│   ├── calibration/              # Calibration software used at end-of-line
│   └── quality-control/          # Factory test specs, EOL limits, yield logs
│
├── provisioning/                 # Device cryptographic credentials and PKI
│   ├── certificates/             # Secure elements CA, provisioning scripts
│   ├── keys/                     # Secure boot encryption keys, public key templates
│   └── dynamic-provisioning/     # AWS JITP/JITR registration configurations
│
└── legal/                        # OSS licenses attributions and legal compliance
    ├── license-attribution.txt   # Third-party attribution list for mobile store listings
    ├── disclosures.txt           # Regulatory user warnings (RF exposure, safety warnings)
    └── firmware-license-map.json # Auto-compiled listing of vendored firmware licenses
```

### Why These Folders Are Crucial for a Commercial Product:

1. **`compliance/` (Regulatory Testing and Certification)**
   - Commercial electronics must meet strict RF and safety rules to be sold.
   - **FCC/CE/UL/RoHS** files track official laboratory test results, pre-compliance test data, and certification files. Keeping these in the monorepo ensures that hardware changes can be cross-referenced with certification boundaries (e.g., avoiding modifications that invalidate RF certificates).

2. **`manufacturing/` (End-of-Line testing and flashing)**
   - Scaling production from 10 prototypes to 10,000 units requires a automated testing setup.
   - **`test-fixtures/`** stores files for building test fixtures (e.g., Bed-of-Nails configurations, PCB contact point mappings).
   - **`firmware-flashing/`** contains script automations used by manufacturing partners to flash primary bootloaders and factory test applications.

3. **`provisioning/` (Device Security and PKI)**
   - Commercial IoT devices must be uniquely authenticated using cryptographic keys to prevent cloning and unauthorized cloud access.
   - This directory outlines the production PKI configurations, containing key generation templates, scripts for writing certificates to Secure Elements (e.g., ATECC608A), and configurations for Cloud registration systems (such as AWS IoT Core Just-In-Time Provisioning).

4. **`legal/` (Licenses & Disclosures)**
   - App stores (Apple App Store, Google Play Store) and compliance boards require clear listing of Open Source Licenses (OSS) used.
   - This folder automates the compilation of licenses, ensuring that shipping software is legally compliant.

---

## 5. Cross-Functional Workspace Interaction Model

Below is a brief workflow illustrating how different engineering disciplines interact with this repository architecture:

- **Firmware Engineers**: Develop drivers in `firmware/lib/drivers`, implement state machines in `firmware/src/services/state_machine`, and execute local hardware testing via `simulation/wokwi`.
- **Backend Engineers**: Create schema structures in `database/schema`, update Alembic migrations in `backend/alembic`, and implement REST/MQTT handlers in `backend/app/api` and `backend/app/events`.
- **Mobile Engineers**: Implement features in `mobile/src/features` and test Bluetooth and Wi-Fi onboarding wizards in `mobile/src/services/ble`.
- **Electronics & PCB Engineers**: Manage footprints, schematics, and board layouts in `pcb/kicad`, and generate manufacturing file exports in `pcb/gerbers`.
- **Mechanical Engineers**: Modify outer casing configurations in `cad/freecad` and coordinate physical component bounds with PCB 3D STEP models in `pcb/3d`.
- **DevOps & QA Engineers**: Manage runner configurations in `infrastructure/kubernetes`, construct testing scripts in `testing/integration`, and verify deployments using `scripts/deploy`.
- **ML/Data Scientists**: Analyze historical session records in `ml/notebooks`, retrain forecasting engines using data from `ml/datasets`, and deploy prediction models via `ml/api`.
