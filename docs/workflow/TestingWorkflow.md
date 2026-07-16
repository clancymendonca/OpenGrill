# Testing and Quality Assurance SOP

This document details the automated, manual, and hardware-in-the-loop (HIL) testing procedures.

## 1. Testing Hierarchy
- **Unit Tests**: Rapid local verification of code functions (PlatformIO tests, Pytest, Jest).
- **Integration Tests**: Verification of API boundaries, network handshakes, and database transactions.
- **Hardware-in-the-loop (HIL) Tests**: Flashing physical target test boards in a rack to verify driver timing and sensor signal processing.
- **End-to-End System Tests**: Testing of complete user flow (App actions triggering fan changes on the grill).

## 2. Automation in CI/CD
On every pull request, the CI pipeline automatically:
- Compiles the ESP32-S3 firmware under multiple environments.
- Boots FastAPI backend container and runs database migrations.
- Executes Python API tests.

## 3. Test Coverage Requirements
- **Firmware drivers**: 90%+ branch coverage.
- **Backend API endpoints**: 95%+ line coverage.
