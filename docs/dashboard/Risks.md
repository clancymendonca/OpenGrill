# Project Risk Registry

This registry captures project risks, potential impacts, severity indices, and mitigation plans.

| Risk ID | Description | Component | Severity | Probability | Mitigation Strategy |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **RSK-HW-001** | Lead time delays on MAX31855 ICs | Supply Chain / BOM | High | Medium | Verify pin-compatible alternatives and procure stock early. |
| **RSK-FW-002** | Flash wear-out from excessive telemetry writes | Firmware / NVS | Medium | Low | Implement NVS circular buffer and write aggregation algorithms. |
| **RSK-SEC-003** | Local Bluetooth sniffing of grill commands | Security / BLE | High | Medium | Enforce AES-GCM session key sharing on initial device-app pairing. |
