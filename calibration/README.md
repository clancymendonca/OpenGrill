# Calibration Master Directory

This directory contains the procedures, parameters, lookup tables, and calibration templates for the OpenGrill sensor and actuator arrays.

## Purpose
To establish standard workflows for adjusting and verifying sensor accuracy (thermocouples, hall-sensors) and control accuracy (fan/damper motors) to ensure regulatory and operational conformity.

## Contents
- **[thermocouples/](file:///home/clancy_mendonca/Prototype/OpenGrill/calibration/thermocouples/)**: Temperature offset compensation, Cold-Junction Compensation (CJC) lookup tables, and test rig setups.
- **[hall-sensors/](file:///home/clancy_mendonca/Prototype/OpenGrill/calibration/hall-sensors/)**: Lid-open detection trigger values, magnetic flux baseline adjustment, and noise thresholds.
- **[motors/](file:///home/clancy_mendonca/Prototype/OpenGrill/calibration/motors/)**: Fan PWM-to-RPM curves, damper motor step alignment, and duty-cycle limits.
- **[factory-defaults/](file:///home/clancy_mendonca/Prototype/OpenGrill/calibration/factory-defaults/)**: Master JSON configurations loaded onto devices during final manufacturing flash.

## Naming Convention
- Procedures: `CAL-PROC-[SENSOR_PREFIX]_[description].md`
- Reports/Tables: `CAL-DATA-[SENSOR_PREFIX]_[device_uuid]_[date].json`

## Usage
1. Use the calibration templates inside each directory to test and offset raw ADC readings.
2. Hardcode or provision the resulting parameters into the non-volatile storage (NVS) partition of the ESP32-S3 or commit to `factory-defaults/` directory.

## Future Expansion
Additional folders should be created for new sensors (e.g. weight scale strain gauges, ambient humidity probes) as hardware revisions evolve.
