# Functional Requirements

This folder contains the functional specifications for the OpenGrill system, detailing user features, user interface transitions, and operations.

## Purpose
To outline exactly *what* the system does from the end-user's perspective.

## Contents
- [README.md](file:///home/clancy_mendonca/Prototype/OpenGrill/requirements/functional/README.md) - This document.
- [REQ-FUN-001_temperature_monitoring.md](file:///home/clancy_mendonca/Prototype/OpenGrill/requirements/functional/REQ-FUN-001_temperature_monitoring.md) - Sample functional requirement document.

## Naming Convention
Files must be prefixed with `REQ-FUN-` followed by a three-digit sequential index and a short snake_case description.
Example: `REQ-FUN-001_temperature_monitoring.md`

## Usage
Functional requirements are referenced by:
1. Product management to define features.
2. Mobile and Frontend engineers to design UI.
3. Quality Assurance to write user acceptance test scripts.

## Future Expansion
Additional functional requirements (e.g. historical data graphing, custom recipe uploads) should be added as new markdown files following the naming convention.

---

## Sample Requirement Document: REQ-FUN-001

### REQ-FUN-001: Live Grill Temperature Monitoring

| Attribute | Details |
| :--- | :--- |
| **ID** | REQ-FUN-001 |
| **Title** | Live Grill Temperature Monitoring |
| **Status** | Approved |
| **Priority** | Critical |
| **Component** | Mobile App / Backend API / Firmware |
| **Traceability** | `REQ-SYS-001` |

### Description
The system shall continuously display the ambient temperature of the grill and up to four food temperature probes on the mobile application with a latency of less than 2 seconds.

### User Flow
1. User opens the OpenGrill mobile app.
2. The app establishes a connection to the FastAPI backend (via WebSocket or polling) or directly to the ESP32-S3 over local Bluetooth.
3. The dashboard UI updates the temperature dial in real-time.

### Verification Method
Demonstrate that heating a probe updates the mobile app screen within 2 seconds.
