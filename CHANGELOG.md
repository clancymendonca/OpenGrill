# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

---

## [0.1.0-alpha] - 2026-07-16

### Added
- Monorepo structural isolation for `firmware/`, `backend/`, and `mobile/` subprojects.
- Created `OpenGrill.code-workspace` for isolated VS Code multi-root workspace integrations.
- Created root `Makefile` for unified execution targets.
- Created `VERSION` tracker file.
- Added `/shared/` folder layouts for unified API schema contract definitions.
- Created `scripts/` automation shell pings for builds, flashing, and docker management.
- Implemented `firmware/config/` separation configurations (`development.h`, `production.h`, `pins.h`, `constants.h`).
- Added Architecture Decision Records (ADRs 0001 through 0006) under `docs/adr/`.
- Created electronics hardware documentation with Version 1 and Version 2 Bill of Materials (BOM).
- Expanded `.github/` folder with Bug Report templates, Feature Requests, Pull Request templates, CODEOWNERS, SECURITY guidelines, and CONTRIBUTING checklists.

### Changed
- Refactored ESP32 firmware out of the root directory and consolidated into `firmware/`.
- Restructured `backend/` routers to support unit test mock sqlite databases without PostgreSQL crashes.
- Updated `mobile/` application from JavaScript to a fully-typed TypeScript setup utilizing Zustand state caches, React Navigation containers, and TanStack Query hook fetches.

### Removed
- Removed the old local HTML Web Dashboard and the `WebServerManager` async server from the ESP32 firmware to reduce compile footprint by 69 KB.
