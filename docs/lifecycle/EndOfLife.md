# Product Lifecycle: End of Life (EOL) Phase

The End of Life (EOL) Phase defines the process for winding down support, archiving resources, and disabling online services for older product generations.

## 1. EOL Milestones
- **End of Sale (EOS)**: Stop physical production and commercial sale of the hardware version.
- **End of Support (EO-Support)**: Stop firmware updates and mobile application compatibility patches.
- **End of Service (EO-Service)**: Graceful shutdown of cloud backend listeners and MQTT endpoints for this version.

## 2. Data Archiving & Open Sourcing
- Archive schematic CAD files, PCB layouts, and firmware repositories.
- If viable, publish a final firmware version that redirects device telemetry to local user-managed brokers to prevent paperweighting the devices.
