# Contributing to OpenGrill 🤝

Thank you for taking the time to contribute to OpenGrill! We are excited to build the ultimate open-source smart grilling platform with you.

By contributing to this repository, you agree to abide by our [Code of Conduct](file:///home/clancy_mendonca/Prototype/OpenGrill/CODE_OF_CONDUCT.md).

---

## 🚀 Getting Started

If you are new to the project, here is how you can jump in:

1. **Browse Starter Tasks**: Check out issues labeled [good first issue](https://github.com/OpenGrill/OpenGrill/issues?q=is%3Aissue+is%3Aopen+label%3A%22good+first+issue%22) and [help wanted](https://github.com/OpenGrill/OpenGrill/issues?q=is%3Aissue+is%3Aopen+label%3A%22help+wanted%22). These tasks are designed to be self-contained and friendly to newcomers.
2. **Review Open Issues**: Look through the general issue tracker or create a new issue if you find a bug or have a feature proposal.
3. **Join Discussions**: Engage with developers and BBQ pitmasters on [GitHub Discussions](https://github.com/OpenGrill/OpenGrill/discussions) to brainstorm design patterns.

---

## 🌿 Git Branching Strategy

We use Git Flow for release management. All active development takes place on the `develop` branch.

- **`main`**: Reflects the latest stable production release. Do not submit PRs directly to `main` unless it is a hotfix.
- **`develop`**: The primary branch for integration of new features. All pull requests should target `develop`.
- **Branch Naming Convention**:
  - **Features**: `feature/[ticket-id]_[short_description]` or `feature/[short_description]`
  - **Bug Fixes**: `bugfix/[ticket-id]_[short_description]` or `bugfix/[short_description]`
  - **Documentation**: `docs/[short_description]`
  - **Infrastructure/CI**: `ci/[short_description]`
  - **Releases**: `release/v[version_number]`

---

## ✍️ Commit Message Guidelines

We enforce the [Conventional Commits](https://www.conventionalcommits.org/en/v1.0.0/) specification. This enables automated changelog generation and clean history tracking.

### Format
```text
<type>(<scope>): <description>

[optional body]

[optional footer(s)]
```

### Types
- **`feat`**: A new feature (e.g., `feat(firmware): add digital thermocouple filtering`)
- **`fix`**: A bug fix (e.g., `fix(backend): correct state machine lift getter check`)
- **`docs`**: Documentation changes (e.g., `docs(mobile): clarify expo metro setup steps`)
- **`style`**: Formatting, white-space, missing semi-colons (no code changes)
- **`refactor`**: Refactoring code that doesn't fix a bug or add a feature
- **`perf`**: Performance optimizations
- **`test`**: Adding missing tests or correcting existing tests
- **`chore`**: Maintenance tasks, build configs, dependencies (e.g., `chore(deps): update npm packages`)

### Scopes
Use the component directory name as your scope: `firmware`, `backend`, `mobile`, `pcb`, `cad`, `infra`, or `ci`.

---

## 🛠️ Coding Standards & Conventions

### 1. Firmware (C++ / ESP32 PlatformIO)
- **Class Names**: CamelCase (e.g. `class WiFiManager`, `class SafetyManager`).
- **Method & Function Names**: camelCase (e.g. `void setupRoutes()`, `float getAverageTemp()`).
- **Private Member Variables**: Prefixed with `m_` (e.g. `m_currentState`, `m_server`).
- **Global Instances**: camelCase (e.g. `extern WebServerManager webServerManager`).
- **Constants & Macro Defines**: UPPER_CASE (e.g. `MAX_SAFE_TEMP_C`, `PIN_OLED_SDA`).
- **Non-blocking Rule**: Never use blocking delays (`delay()`) inside the main ESP32 loop. Use non-blocking timers (`millis()`) and state machine checks.

### 2. Backend (Python / FastAPI)
- **Class Names**: CamelCase (e.g. `class UserRepository`, `class DeviceDiagnosticsUpdate`).
- **Function & Variable Names**: snake_case (e.g. `def get_db()`, `device_mac`).
- **File Names**: snake_case (e.g. `models.py`, `test_api.py`).
- **Clean Architecture Rule**: All API data definitions must pass through Pydantic models. Database endpoints must utilize database transactions with `try/finally` blocks.

### 3. Mobile Client (TypeScript / React Native)
- **Component Names**: CamelCase (e.g. `function MainAppContent()`).
- **File Names**: CamelCase for components (`App.tsx`), camelCase for helper modules (`api.ts`).
- **Strict Typing**: Avoid the use of `any` types. Specify explicit TypeScript interfaces for all query results, states, and components.

---

## 📥 Pull Request Checklist

Before submitting your PR, please double-check:
1. **Compilation**: Ensure the firmware builds successfully without warning errors:
   ```bash
   cd firmware && make build
   ```
2. **Tests**: Ensure backend and mobile test suites pass cleanly:
   ```bash
   cd backend && make test
   ```
3. **Linting**: Ensure code adheres to formatting rules (e.g., Python `black` format, TS `prettier`/`eslint`).
4. **Clean Code**: No hardcoded API secrets, credentials, or personal device Wi-Fi details.
5. **PR Template**: Complete the pull request template details.

Once submitted, your PR will require approval from at least one principal maintainer before it is merged.
