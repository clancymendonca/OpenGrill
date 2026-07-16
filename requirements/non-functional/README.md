# Non-Functional Requirements

This folder contains non-functional requirements (NFRs) specifying system qualities, attributes, operational constraints, and quality of service (QoS) metrics.

## Purpose
To outline operational constraints and performance parameters that the system must satisfy to ensure stability, safety, scalability, and an excellent user experience.

## Contents
- [README.md](file:///home/clancy_mendonca/Prototype/OpenGrill/requirements/non-functional/README.md) - This document.
- Sample requirements detailed below.

## Naming Convention
Files must be prefixed with `REQ-NFN-` followed by a three-digit sequential index.
Example: `REQ-NFN-001_latency.md`

## Usage
Used by Devops, Systems, and Software engineers to size servers, specify antenna gains, and configure system timeouts.

## Future Expansion
Add new files as regulatory standards (e.g. FCC/CE certifications, GDPR privacy compliance) or scale metrics are introduced.

---

## Sample Requirement Document: REQ-NFN-001

### REQ-NFN-001: Telemetry Delivery Latency

| Attribute | Details |
| :--- | :--- |
| **ID** | REQ-NFN-001 |
| **Title** | Telemetry Delivery Latency |
| **Status** | Approved |
| **Priority** | High |
| **Component** | MQTT Broker / Backend API / Firmware |
| **Traceability** | `REQ-SYS-001` |

### Description
The end-to-end telemetry delivery pipeline (ESP32-S3 -> MQTT -> Backend -> WebSocket -> Mobile App) must process and deliver 99% of temperature updates within 1.5 seconds under standard network conditions.

### Verification Method
Measure timestamp differences between ESP32 MQTT publication payload and Mobile App WebSocket reception using log analysis tools.
