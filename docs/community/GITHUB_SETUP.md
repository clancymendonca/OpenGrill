# GitHub Repository Configuration SOP ⚙️

This document details the configuration requirements for the OpenGrill GitHub repository, covering community discussions, project boards, labels, release strategy, and the design of automated CI/CD workflows.

---

## 🌐 0. GitHub Repository Settings

Configure the following metadata in the GitHub Repository settings page:

* **Repository Name**: `OpenGrill`
* **Description**: `Open-source smart grilling platform powered by ESP32, FastAPI, React Native, and open hardware.`
* **Website**: `https://opengrill.com` *(Placeholder / Custom domain)*
* **Topics**:
  - `esp32`
  - `platformio`
  - `iot`
  - `embedded`
  - `arduino`
  - `fastapi`
  - `react-native`
  - `mqtt`
  - `wokwi`
  - `hardware`
  - `opensource`
  - `grill`
  - `barbecue`
  - `kicad`
  - `freecad`

---

## 💬 1. GitHub Discussions Categories

To build an active community of IoT developers and BBQ pitmasters, we suggest configuring the following discussion categories on GitHub:

1. **📢 General**
   - **Purpose**: Community announcements, welcome threads, general chat, and updates.
   - **Format**: Announcements or open discussions.
2. **💡 Ideas**
   - **Purpose**: Brainstorming new features, mechanical enhancements, or software integrations.
   - **Format**: Open discussions.
3. **🔌 Firmware**
   - **Purpose**: Questions regarding ESP32-S3 firmware logic, PlatformIO, FreeRTOS tasks, and Wokwi simulation.
   - **Format**: Q&A style.
4. **🐍 Backend**
   - **Purpose**: Questions or ideas regarding FastAPI endpoints, SQLAlchemy routing, and PostgreSQL db integrations.
   - **Format**: Q&A style.
5. **📱 Mobile**
   - **Purpose**: React Native client UI, Expo metro, state management, and testing queries.
   - **Format**: Q&A style.
6. **🛠️ Hardware**
   - **Purpose**: KiCad PCB layout reviews, component choices, CAD IP54 enclosure designs, and thermal isolation profiles.
   - **Format**: Open discussions.
7. **🙌 Show and Tell**
   - **Purpose**: Sharing custom smoker assemblies, smoking graphs, cook logs, and successful grilling results!
   - **Format**: Open discussions.
8. **🙋 Help**
   - **Purpose**: General troubleshooting, compilation failures, and configuration help.
   - **Format**: Q&A style.

---

## 📋 2. GitHub Project Board Columns

For team coordination and sprint tracking, we recommend setting up a GitHub Project Board with the following columns:

| Column | Description | Automation Trigger |
| --- | --- | --- |
| **Backlog** | Unprioritized features, bug ideas, and minor enhancements. | Newly created issues. |
| **Todo** | Prioritized action items approved for the next release milestone. | Issues prioritized by maintainers. |
| **In Progress** | Tasks with active developer assignments. | Moving an issue here, or linking to a branch. |
| **Review** | Pull requests awaiting reviews. | PRs opened targeting `develop`. |
| **Testing** | PRs merged to `develop` that are undergoing hardware or staging verification. | Merging PR to `develop`. |
| **Done** | Fully resolved issues and deployed code. | PRs merged and closed. |

---

## 🏷️ 3. Recommended Repository Labels

Use the following label configuration to triage issues and pull requests:

| Label Name | Description | Color (Hex) | Purpose |
| --- | --- | --- | --- |
| `bug` | Something isn't working correctly | `#d73a4a` | Standard bug tracking |
| `enhancement` | New feature or system improvement | `#a2eeef` | Feature requests |
| `good first issue` | Friendly task for newcomers | `#7057ff` | Community onboarding |
| `help wanted` | Extra attention needed from maintainers | `#008672` | Community assistance |
| `documentation` | Improvements or additions to docs | `#0075ca` | Documentation updates |
| `firmware` | ESP32-S3 C++ firmware related | `#cfd3d7` | Firmware scoping |
| `backend` | FastAPI & PostgreSQL related | `#e4e669` | Backend scoping |
| `mobile` | React Native client related | `#5319e7` | Mobile scoping |
| `cad` | FreeCAD enclosure modeling related | `#bfd4f2` | Mechanical scoping |
| `pcb` | KiCad board layout related | `#b60205` | Electronics scoping |
| `electronics` | Circuitry, BOM, and components related | `#1d76db` | Electronics scoping |
| `iot` | MQTT, Wi-Fi, BLE, and sensor integration | `#fbca04` | Telemetry scoping |
| `mqtt` | MQTT broker or telemetry topics related | `#1c39bb` | Communications scoping |
| `api` | Backend REST endpoints and JSON schemas | `#d4c5f9` | Interface scoping |
| `question` | Further information requested | `#d876e3` | Q&A triage |
| `duplicate` | This issue or PR already exists | `#cfd3d7` | Cleanup triage |
| `invalid` | This doesn't seem right or is out of scope | `#e6e6e6` | Cleanup triage |
| `wontfix` | This will not be worked on | `#ffffff` | Cleanup triage |

---

## 🚀 4. Release Strategy & SemVer

OpenGrill follows **Semantic Versioning 2.0.0 (SemVer)**. Every version tag is formatted as `MAJOR.MINOR.PATCH` (e.g., `1.0.0`).

### Release Tags & Workflow
1. **v0.1.0-alpha**: Early developer preview. Focuses on core firmware logic (sensor polling, PID fan) and mock endpoints.
2. **v0.2.0-alpha**: Integration release. Adds local Wi-Fi management, persistent NVS parameters, and basic React Native screens.
3. **v0.3.0-beta**: Feature-complete testing version. Implements JWT logins, MQTT telemetry synchronization, and OTA check routing. Includes Wokwi full simulation verification.
4. **v1.0.0**: General Availability (GA). Production-ready release with custom KiCad PCB designs, IP54 CAD enclosures, and stable mobile apps.

### Version Increments
- **MAJOR**: Changes that break compatibility (e.g. changing API payloads or hardware pin configurations).
- **MINOR**: Backward-compatible new features (e.g. adding a new temperature sensor model).
- **PATCH**: Backward-compatible bug fixes (e.g. fixing motor noise thresholds or minor UI alignment).

---

## 🛡️ 5. Automated CI/CD Workflow Designs

This section outlines the blueprints for the GitHub Actions workflows to be implemented in `.github/workflows/`.

```mermaid
graph TD
    Trigger[PR to develop / Push to main] --> Lint[1. Linting & Formatting]
    Lint --> FW[2. Firmware Build]
    Lint --> BE[3. Backend Tests]
    Lint --> MB[4. Mobile Build]
    Lint --> DOC[5. Documentation Build]
    FW & BE & MB & DOC --> Merge[Merge Approval]
    Merge --> REL[6. Release Workflow]
```

### 1. Code Linting Workflow (`lint.yml`)
* **Trigger**: On any Pull Request targeting `develop` or `main`.
* **Actions**:
  - Run `clang-format` on C++ firmware code.
  - Run `flake8` and `black` formatter check on backend Python files.
  - Run `eslint` and `prettier` check on TypeScript mobile client.
* **Goal**: Enforce clean coding standards before code compiles.

### 2. Firmware Compilation Workflow (`firmware-build.yml`)
* **Trigger**: On push or PR modifying the `firmware/` directory.
* **Actions**:
  - Set up Python and install PlatformIO.
  - Cache PlatformIO libraries and toolchains.
  - Run compilation command: `pio run` for the ESP32-S3 target.
* **Goal**: Prevent broken code from merging.

### 3. Backend Verification Workflow (`backend-test.yml`)
* **Trigger**: On push or PR modifying the `backend/` or `database/` directories.
* **Actions**:
  - Start containerized services (PostgreSQL, Mosquitto MQTT broker).
  - Install Python dependencies from `backend/requirements.txt`.
  - Run tests with coverage reporting via `pytest`.
* **Goal**: Validate endpoint security, JWT routines, and telemetry streams.

### 4. Mobile Client Compilation Workflow (`mobile-build.yml`)
* **Trigger**: On push or PR modifying the `mobile/` directory.
* **Actions**:
  - Set up Node.js environment.
  - Install dependencies using NPM cache.
  - Compile TypeScript and execute typescript validations (`tsc`).
  - Optionally, execute Expo build credentials verification.
* **Goal**: Ensure mobile client bundles build cleanly.

### 5. Documentation Workflow (`docs-publish.yml`)
* **Trigger**: On push to `main` modifying the `docs/` or `README.md` file.
* **Actions**:
  - Set up static site generator (e.g., MkDocs or Docusaurus).
  - Build html docs from markdown source.
  - Deploy output pages directly to GitHub Pages.
* **Goal**: Keep developer references automatically up-to-date.

### 6. Artifact Release Workflow (`release.yml`)
* **Trigger**: When a Git tag matching `v*` is pushed.
* **Actions**:
  - Compile production-grade ESP32 firmware binaries.
  - Package React Native application binaries.
  - Build backend Docker image and push to registries.
  - Create a GitHub Release with auto-generated changelogs.
* **Goal**: Automatically package and publish release assets.
