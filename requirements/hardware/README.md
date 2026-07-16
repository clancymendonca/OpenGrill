# Hardware Requirements

This folder contains hardware requirements defining electrical characteristics, PCB layout constraints, sensor hardware, thermal insulation, and mechanical dimension specifications.

## Purpose
To ensure the physical device is safe, electrically stable, correctly fits inside the mechanical enclosure, and successfully interfaces with the MCU.

## Contents
- [README.md](file:///home/clancy_mendonca/Prototype/OpenGrill/requirements/hardware/README.md) - This document.
- Sample requirements detailed below.

## Naming Convention
Files must be prefixed with `REQ-HW-` followed by a three-digit sequential index.
Example: `REQ-HW-001_mcu_spi.md`

## Usage
Used by Electrical and Mechanical Engineers to select BOM components, design schematics, trace PCBs, and model CAD designs.

## Future Expansion
Updated when new revision boards are commissioned (e.g. adding USB-PD charging, new sensor probes).

---

## Sample Requirement Document: REQ-HW-001

### REQ-HW-001: Thermocouple Interface

| Attribute | Details |
| :--- | :--- |
| **ID** | REQ-HW-001 |
| **Title** | Thermocouple Interface |
| **Status** | Approved |
| **Priority** | Critical |
| **Component** | PCB / Thermocouple Amplifier (MAX31855) |
| **Traceability** | `REQ-SYS-001` |

### Description
The PCB shall support up to four K-type thermocouple inputs connected to MAX31855 thermocouple-to-digital converters, communicating with the ESP32-S3 via a shared SPI bus operating at 4.0 MHz.

### Verification Method
Oscilloscope trace check of SPI SCLK, MISO, and CS lines under active sampling to confirm signal integrity and compliance with MAX31855 timing constraints.
