# Manufacturing Engineering and SOP Workflow

This document coordinates how hardware designs are transitioned to the assembly line at the contract manufacturer (CM).

## 1. Design for Manufacturing (DFM)
Before finalizing hardware layouts:
- Run electrical DRC (Design Rule Checks) matching CM capabilities.
- Verify component availability to prevent BOM lead time lockouts.
- Model mechanical clearances in CAD to ensure ease of manual assembly.

## 2. Test Fixture Setup
- Test engineers build custom bed-of-nails test fixtures (`fixtures/`) with spring pins mapping to PCBA test points.
- The fixture runs automated checking scripts (`factory-tests/`) to verify power-rail resistance, SPI paths, and sensor output ranges.

## 3. Final Calibration and Sign-off
- Every board undergoes in-line calibration at the end of the line.
- Calibration values are locked into the device NVS partition.
- Label printer prints unique serialized bar-code labels with MAC addresses.
