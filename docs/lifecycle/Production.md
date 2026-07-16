# Product Lifecycle: Production Phase

The Production Phase details the scaling of hardware manufacturing, packaging assembly lines, and factory flashing procedures.

## 1. Factory Flashing
Devices are flashed at the contract manufacturer (CM) using:
- A golden factory image containing bootloader, application, partition table, and default calibration values.
- Flashing script outputs and MAC address registrations are uploaded to the production cloud.

## 2. Quality Control
- Bed-of-nails test fixtures verify electrical connectivity of every unit.
- Units undergo a 24-hour heat burn-in test to identify early semiconductor failures.
