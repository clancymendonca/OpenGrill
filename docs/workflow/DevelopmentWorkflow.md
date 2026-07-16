# Development Workflow SOP

This document defines the standard operating procedures for hardware, firmware, and software engineering development cycles.

## 1. Local Setup
All engineers must check out the repository and configure their local dependencies matching the monorepo configuration:
- **Firmware**: PlatformIO with VSCode integration. Target: ESP32-S3.
- **Backend API**: Python 3.10+ with FastAPI. Database migrations managed by Alembic.
- **Mobile Client**: React Native with Node.js LTS version.

## 2. Coding Guidelines
- Maintain formatting standards (clang-format for C++, black/flake8 for Python, prettier for JS).
- Do not commit secrets, test environment configurations, or API keys directly. Use `.env` or system environment variables.
- Write unit tests for all new drivers, API endpoints, or UI hooks.

## 3. Local Verification
Before committing code, verify it locally:
- Firmware compiles successfully using PlatformIO.
- Pytest suite runs and completes with 100% success on the backend.
- Lint and type checkers pass (mypy, eslint).
