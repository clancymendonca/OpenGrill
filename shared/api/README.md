# Shared REST API Contracts

This directory contains OpenAPI contracts and REST endpoint definitions.

## Key Enpoints

### User Registry
- `POST /api/v1/auth/register-user`: Body `UserCreate` returns `UserResponse`.
- `POST /api/v1/auth/login-user`: Form urlencoded `username`/`password` returns `TokenResponse`.

### Live Diagnostics Telemetry
- `POST /api/v1/diagnostics/update`: Live diagnostic packets from ESP32.
- `GET /api/v1/diagnostics/{mac}`: Vitals info.
