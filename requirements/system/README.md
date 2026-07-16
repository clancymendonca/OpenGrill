# System Requirements

This folder contains the system-level requirements specifying how hardware, firmware, network layers, backend databases, and user-facing mobile apps integrate.

## Purpose
To define the complete system behavior and logical interfaces that link different engineering disciplines (electrical, software, cloud).

## Contents
- [README.md](file:///home/clancy_mendonca/Prototype/OpenGrill/requirements/system/README.md) - This document.
- Sample requirements detailed below.

## Naming Convention
Files must be prefixed with `REQ-SYS-` followed by a three-digit sequential index.
Example: `REQ-SYS-001_automatic_failover.md`

## Usage
System requirements are used by Systems Engineers and Integration Leads to design interfaces, coordinate API schemas, and orchestrate validation plans.

## Future Expansion
Expand as new integrated hardware features (e.g. lid control motor, safety auto-shutdown) are planned.

---

## Sample Requirement Document: REQ-SYS-001

### REQ-SYS-001: End-to-End Temperature Loop

| Attribute | Details |
| :--- | :--- |
| **ID** | REQ-SYS-001 |
| **Title** | End-to-End Temperature Loop |
| **Status** | Approved |
| **Priority** | Critical |
| **Component** | ESP32-S3 Firmware / Backend / Database / Mobile App |
| **Traceability** | `REQ-HW-001`, `REQ-SW-001` |

### Description
The system shall collect thermocouple readings via the ESP32-S3 SPI interface, store them locally in flash if disconnected, publish them via MQTT over Wi-Fi when online, write the records to the PostgreSQL database, and push them to the active Mobile client.

### Verification Method
Execute integration test `test_system_integration_loop` to simulate thermocouple input changes and verify database storage and mobile notification triggers.
