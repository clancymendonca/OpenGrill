# Field Testing Directory

This directory contains resources, guides, reports, environment logs, and media assets collected during field testing of the OpenGrill system.

## Purpose
To validate the reliability, durability, and user experience of OpenGrill hardware and software under real-world cooking and weather conditions.

## Contents
- **[prototype-v1/](file:///home/clancy_mendonca/Prototype/OpenGrill/field-testing/prototype-v1/)**: Test logs and records specifically matching the Prototype V1 hardware revision.
- **[prototype-v2/](file:///home/clancy_mendonca/Prototype/OpenGrill/field-testing/prototype-v2/)**: Test logs and records matching the Prototype V2 hardware revision.
- **[weather/](file:///home/clancy_mendonca/Prototype/OpenGrill/field-testing/weather/)**: Extreme weather performance logs (e.g. sub-zero winter, rain exposure, direct high solar index).
- **[temperature/](file:///home/clancy_mendonca/Prototype/OpenGrill/field-testing/temperature/)**: Long-term temperature tracking, thermal insulation, and sensor stability logs.
- **[photos/](file:///home/clancy_mendonca/Prototype/OpenGrill/field-testing/photos/)**: Photographic evidence of hardware setups, degradation, soot build-up, and outdoor configurations.
- **[logs/](file:///home/clancy_mendonca/Prototype/OpenGrill/field-testing/logs/)**: Raw console logs, SQLite/CSV telemetry exports, and connection logs captured during tests.
- **[reports/](file:///home/clancy_mendonca/Prototype/OpenGrill/field-testing/reports/)**: Comprehensive field testing summary reports.

## How to Record Field Tests
1. **Prepare Setup**: Check power bank capacity, thermocouple probes, Wi-Fi router signal strength, and environmental conditions.
2. **Launch Logging**: Connect the serial debugger or start live CSV database export.
3. **Capture Conditions**: Record ambient temperature, humidity, wind speed, solar index, and fuel type. Take setup photographs.
4. **Log Events**: Note anomalies (e.g. Wi-Fi drop, probe disconnect, lag on UI).
5. **Compile Report**: Draft a field-test report in `reports/` linking to raw logs in `logs/` and media in `photos/`.

## Naming Convention
- Reports: `REP-FT-[NUMBER]_[date]_[author].md` (e.g. `REP-FT-001_2026-07-16_clancy.md`)
- Logs: `LOG-FT-[NUMBER]_[date].csv` or `LOG-FT-[NUMBER]_[date].txt`
- Photos: `IMG-FT-[NUMBER]_[date]_[seq].png`

## Future Expansion
Additional folders for new prototypes (v3, v4) or specialized environment types (e.g. high altitude, marine atmosphere) should be created as needed.
