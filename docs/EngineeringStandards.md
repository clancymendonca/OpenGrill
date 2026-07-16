# Engineering Standards

This document establishes the development conventions, branching systems, coding guidelines, and version control strategies for the OpenGrill project.

---

## 1. Naming Conventions

### Firmware (C++ / Arduino)
- **Class Names**: CamelCase (e.g. `class WiFiManager`, `class SafetyManager`).
- **Method Names**: camelCase (e.g. `void setupRoutes()`, `float getAverageTemp()`).
- **Private Member Variables**: prefixed with `m_` (e.g. `m_currentState`, `m_server`).
- **Global Instances**: camelCase (e.g. `extern WebServerManager webServerManager`).
- **Constants & Macro Defines**: UPPER_CASE (e.g. `MAX_SAFE_TEMP_C`, `PIN_OLED_SDA`).

### Backend (Python / FastAPI)
- **Class Names**: CamelCase (e.g. `class UserRepository`, `class DeviceDiagnosticsUpdate`).
- **Function/Variable Names**: snake_case (e.g. `def get_db()`, `device_mac`).
- **File Names**: snake_case (e.g. `models.py`, `test_api.py`).

### Mobile (TypeScript / React Native)
- **Component Names**: CamelCase (e.g. `function MainAppContent()`).
- **File Names**: CamelCase for components (`App.tsx`), camelCase for helpers (`api.ts`).

---

## 2. Git Branch Strategy

We follow the standard Git-Flow branch naming patterns:
- **`main`**: Production release binaries. Must always compile and remain stable.
- **`develop`**: Daily integration branch for features.
- **`feature/short-summary`**: Individual feature branches branched off `develop`.
- **`bugfix/short-summary`**: Bug repair branches.

---

## 3. Commit Message Convention

We adhere to the Conventional Commits specification:
- **`feat:`**: Introduces a new feature (e.g. `feat: implement NVS status tracking`).
- **`fix:`**: Fixes a bug (e.g. `fix: correct state machine lift getter`).
- **`docs:`**: Documentation improvements (e.g. `docs: update root README diagram`).
- **`refactor:`**: Code changes that neither fix a bug nor add a feature.

---

## 4. Coding Standards

- **Microcontroller Integrity**: Never use blocking delays (`delay()`) inside the main ESP32 loop. Use non-blocking timers (`millis()`) and state machine checks.
- **Clean API Architectures**: All API data definitions must pass through Pydantic models. Database endpoints must utilize database transactions with `try/finally` blocks.
- **TypeScript Strictness**: Avoid the use of `any` types in client code. Specify TypeScript interfaces for all query results.

---

## 5. Versioning Strategy

We adhere to **Semantic Versioning 2.0.0 (SemVer)**:
- **Format**: `MAJOR.MINOR.PATCH` (e.g. `0.1.0`).
- **Pre-releases**: Tagged with tags like `-alpha` or `-beta` (e.g. `0.1.0-alpha`).
- **Versioning Increments**:
  - `MAJOR` version: incompatible API changes.
  - `MINOR` version: backwards-compatible features additions.
  - `PATCH` version: backwards-compatible bug fixes.
