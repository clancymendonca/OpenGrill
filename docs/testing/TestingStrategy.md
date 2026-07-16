# Testing Strategy Blueprint

This document defines testing benchmarks and coverage rules.

## 1. Objectives
- Ensure that firmware safety routines (thermal limit overrides) execute with 100% reliability.
- Maintain API backend route coverage above 80%.
- Enable isolated, repeatable mock environments for local development.

## 2. Testing Pyramid
- **Unit Tests**:
  - Firmware state machine transition checks using Wokwi.
  - Backend database repositories mock tests.
- **Integration Tests**:
  - FastAPI HTTP routes checking using HTTPX.
  - MQTT broker publish/subscribe status updates.
- **Manual Verification**:
  - Mobile interface checks on physical iOS/Android dev devices.
  - Thermal profile evaluations on hardware prototypes.
