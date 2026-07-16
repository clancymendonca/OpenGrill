# Architecture Dependencies Matrix

This document maps core system components to third-party modules, hardware interfaces, or libraries.

| Component | Dependency Target | Dependency Type | Notes |
| :--- | :--- | :--- | :--- |
| **Firmware** | PlatformIO core toolchain | Development environment | Kept locked to stable releases. |
| **Firmware** | Espressif ESP-IDF v5.1 | Operating Framework | Provides secure boot APIs. |
| **Backend** | PostgreSQL 15 | Database Persistence | Hosted on AWS RDS. |
| **Backend** | EMQX Broker | Telemetry Routing | MQTT broker with TLS support. |
| **Mobile** | React Native 0.72 | Frontend framework | Handles mobile GUI. |
