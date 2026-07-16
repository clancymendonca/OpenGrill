# Manufacturing Engineering and Production Directory

This directory contains the standard operating procedures (SOPs), templates, specifications, and fixtures code required to transition OpenGrill from engineering design to high-volume assembly line production.

## Purpose
To detail the end-to-end production pipeline, ensuring that every manufactured device meets rigorous quality thresholds, is correctly calibrated, has its firmware flashed, and is packaged for shipment.

## Production Workflow Overview
The physical manufacturing sequence follows these gates:
```mermaid
graph TD
    A[BOM Sourcing & PCB Assembly] --> B[Test Fixture Bed-of-Nails Check]
    B --> C[Firmware Flashing & MAC Registration]
    C --> D[Sensor & Actuator Calibration]
    D --> E[Sub-assembly Mechanical Assembly]
    E --> F[Full Product Factory Functional Test]
    F --> G[Quality Control Burn-in Test]
    G --> H[Label Printing & Unit Association]
    H --> I[Final Packaging & Shipping Box Allocation]
```

## Subdirectories
- **[assembly/](file:///home/clancy_mendonca/Prototype/OpenGrill/manufacturing/assembly/)**: Mechanical assembly instructions, torque values, and sub-assembly SOPs.
- **[bom/](file:///home/clancy_mendonca/Prototype/OpenGrill/manufacturing/bom/)**: Bill of Materials spreadsheets, component alternates, and supplier sourcing.
- **[factory-tests/](file:///home/clancy_mendonca/Prototype/OpenGrill/manufacturing/factory-tests/)**: Test scripts, bed-of-nails pinouts, and test automation code.
- **[quality-control/](file:///home/clancy_mendonca/Prototype/OpenGrill/manufacturing/quality-control/)**: Out-of-box audit procedures, burn-in standards, and defective unit logs.
- **[labels/](file:///home/clancy_mendonca/Prototype/OpenGrill/manufacturing/labels/)**: Barcode templates, compliance logos (FCC/CE), serial number ranges, and printing code.
- **[packaging/](file:///home/clancy_mendonca/Prototype/OpenGrill/manufacturing/packaging/)**: Box structural diagrams, foam inserts, product manual location, and packing configurations.
- **[fixtures/](file:///home/clancy_mendonca/Prototype/OpenGrill/manufacturing/fixtures/)**: Mechanical layout of test jigs, CAD models of the bed-of-nails fixture, and logic controllers.
- **[firmware-flashing/](file:///home/clancy_mendonca/Prototype/OpenGrill/manufacturing/firmware-flashing/)**: Flashing scripts (using esptool), partition layouts, and MAC address range registries.
- **[calibration/](file:///home/clancy_mendonca/Prototype/OpenGrill/manufacturing/calibration/)**: In-line sensor calibration procedure logs and interface code.

## Naming Convention
- SOP Documents: `SOP-MFG-[FOLDER_PREFIX]_[description].md`
- Code / Scripts: `mfg_[description].[sh|py]`

## Usage
Used by Manufacturing Engineers, Production Line Operators, and QA inspectors at the Contract Manufacturer (CM) facility.

## Future Expansion
Updated as production volume scales or when switching to newer manufacturing test lines.
