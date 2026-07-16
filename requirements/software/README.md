# Software Requirements

This folder contains software and firmware requirements, specifying code behavior, protocol handlers, API schemas, and data structures.

## Purpose
To define the low-level logic, APIs, and algorithms implemented in firmware (ESP32-S3), backend services (FastAPI), and mobile apps (React Native).

## Contents
- [README.md](file:///home/clancy_mendonca/Prototype/OpenGrill/requirements/software/README.md) - This document.
- Sample requirements detailed below.

## Naming Convention
Files must be prefixed with `REQ-SW-` followed by a three-digit sequential index.
Example: `REQ-SW-001_spi_driver.md`

## Usage
Used by Software and Firmware engineers to design data models, implement drivers, create backend routes, and write unit tests.

## Future Expansion
Updated when new API versions are launched or additional features are requested (e.g. bluetooth pairing, offline caching).

---

## Sample Requirement Document: REQ-SW-001

### REQ-SW-001: Thermocouple SPI Driver

| Attribute | Details |
| :--- | :--- |
| **ID** | REQ-SW-001 |
| **Title** | Thermocouple SPI Driver |
| **Status** | Approved |
| **Priority** | Critical |
| **Component** | ESP32-S3 Firmware |
| **Traceability** | `REQ-HW-001`, `REQ-SYS-001` |

### Description
The firmware shall initialize the SPI peripheral, poll the MAX31855 CS pins every 250ms, decode the 32-bit output stream, check for thermocouple faults (open circuit, short to GND, short to VCC), and convert raw bits to Celsius values.

### Verification Method
Run PlatformIO local unit tests with mocked SPI inputs, verifying correct conversion from raw data to floats and proper assertion of error flags.
