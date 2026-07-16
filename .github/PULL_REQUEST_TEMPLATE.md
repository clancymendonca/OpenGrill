## 📝 Description

Please provide a summary of the change, the problem it solves, and its technical details.

Fixes # (issue number)

---

## 🔧 Subsystem / Component Impact

*Select the subsystem(s) this PR modifies:*
- [ ] **Firmware** (ESP32-S3 firmware, FreeRTOS, PlatformIO)
- [ ] **Backend** (FastAPI endpoints, SQLAlchemy models, database migrations)
- [ ] **Mobile** (React Native client, navigation, states)
- [ ] **Hardware** (KiCad schematics, PCB layout, CAD design, BOM)
- [ ] **Infrastructure / CI** (Docker, GitHub Actions workflows, proxy)

---

## 🧪 How Has This Been Tested?

Please describe the tests that you ran to verify your changes. Provide instructions so we can reproduce.

### 1. Automated Tests
- [ ] Run backend unit tests: `cd backend && make test`
- [ ] Other (please specify):

### 2. Manual Verification
*Outline hardware tests or UI simulation performed:*
- **Firmware Verification**: (e.g., flashed to ESP32-S3, monitored temperature logs, fan PWM sweeps verified via oscilloscope)
- **Wokwi Simulation**: (e.g., ran simulation in VS Code, verified state transitions, checked safety loop interrupts)
- **Mobile/UI Verification**: (e.g., verified layout responsiveness on iOS simulator/Android phone)

---

## 📸 Screenshots / Renders / Logs
*For UI changes, hardware CAD designs, PCB traces, or serial monitor logs, please embed images, videos, or raw log blocks below:*

---

## ⚠️ Breaking Changes
- [ ] Yes (explain below)
- [ ] No

*If yes, list the breaking adjustments, schema modifications, or config changes required:*

---

## ✅ Contributor Checklist

*By checking these boxes, you confirm that your contribution aligns with the project guidelines:*
- [ ] My code follows the project coding standards defined in [CONTRIBUTING.md](file:///home/clancy_mendonca/Prototype/OpenGrill/.github/CONTRIBUTING.md).
- My branch is created from `develop` and follows the naming convention `feature/*` or `bugfix/*` ([GitWorkflow.md](file:///home/clancy_mendonca/Prototype/OpenGrill/docs/workflow/GitWorkflow.md)).
- [ ] My commit messages follow the Conventional Commits specification ([GitWorkflow.md](file:///home/clancy_mendonca/Prototype/OpenGrill/docs/workflow/GitWorkflow.md)).
- [ ] I have verified that PlatformIO compiles my firmware locally without errors (`make build`).
- [ ] I have ran all backend tests and verified that they pass (`make test`).
- [ ] I have updated the documentation in the `docs/` folder if my changes require it.
- [ ] My code contains no credentials, Wi-Fi credentials, or private API keys.
