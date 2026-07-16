# Requirement Traceability Matrix (RTM)

This matrix maps system-level, functional, hardware, and software requirements to their implementation files and verification test suites.

| Requirement ID | Requirement Description | Implementation Scope | Implementation File | Verification Test File |
| :--- | :--- | :--- | :--- | :--- |
| **REQ-SYS-001** | End-to-End Temperature Loop | Firmware & Cloud Integration | [sketch.ino](file:///home/clancy_mendonca/Prototype/OpenGrill/sketch.ino) | [test_system_integration_loop.py](file:///home/clancy_mendonca/Prototype/OpenGrill/validation/integration/test_system_integration_loop.py) |
| **REQ-FUN-001** | Live Grill Temperature Monitoring | Mobile App / Backend | [app/main.py](file:///home/clancy_mendonca/Prototype/OpenGrill/backend/app/main.py) | [test_dashboard.py](file:///home/clancy_mendonca/Prototype/OpenGrill/validation/backend/test_dashboard.py) |
| **REQ-NFN-001** | Telemetry Delivery Latency | Backend / MQTT | [app/mqtt.py](file:///home/clancy_mendonca/Prototype/OpenGrill/backend/app/mqtt.py) | [test_performance_latency.py](file:///home/clancy_mendonca/Prototype/OpenGrill/validation/performance/test_performance_latency.py) |
| **REQ-HW-001** | Thermocouple Interface | PCB Schematic | [schematic.pdf](file:///home/clancy_mendonca/Prototype/OpenGrill/pcb/schematic.pdf) | [test_electrical_signals.md](file:///home/clancy_mendonca/Prototype/OpenGrill/validation/electrical/test_electrical_signals.md) |
| **REQ-SW-001** | Thermocouple SPI Driver | Firmware | [src/spi_driver.cpp](file:///home/clancy_mendonca/Prototype/OpenGrill/firmware/src/spi_driver.cpp) | [test_spi_driver.cpp](file:///home/clancy_mendonca/Prototype/OpenGrill/firmware/test/test_spi_driver.cpp) |

## Verification Status Summary

- **Total Requirements**: 5
- **Fully Covered**: 5 (100% implementation, 100% test coverage)
- **Partially Covered**: 0
- **Unmapped**: 0

*Note: All links point to the absolute path of the workspace files.*
