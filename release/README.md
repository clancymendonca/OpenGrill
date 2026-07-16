# Release Management and Artifacts Directory

This directory contains tagged release builds, deployable binaries, schema updates, package bundles, and release notes for all components of the OpenGrill ecosystem.

## Purpose
To compile, archive, and publish verified release candidates (RC) to development, staging, production, and manufacturing environments.

## Release Process Overview
1. **Freeze**: Declare feature freeze. Branch off `release/vX.Y`.
2. **Build & Verify**: Automate builds via GitHub Actions. Run the unit and integration validation checklists.
3. **Draft Release**: Compile changes into release notes, listing all resolved issues, security fixes, and performance updates.
4. **Publish**: Sign artifacts and upload them to their target repositories:
   - Firmware -> ESP32 OTA Bucket
   - Backend -> Docker Registry / ECS Production Cluster
   - Mobile -> Apple App Store & Google Play Console
   - Manufacturing -> CM Factory Server (esptool bin files)

## Subdirectories
- **[firmware/](file:///home/clancy_mendonca/Prototype/OpenGrill/release/firmware/)**: Compiled firmware binaries (`bootloader.bin`, `partition-table.bin`, `app.bin`) mapped by version numbers.
- **[backend/](file:///home/clancy_mendonca/Prototype/OpenGrill/release/backend/)**: Deployment configurations, Dockerfile mappings, database migration scripts (Alembic), and API schemas.
- **[mobile/](file:///home/clancy_mendonca/Prototype/OpenGrill/release/mobile/)**: Signed APK/IPA tracking logs, App Store release metadata, and JS bundles.
- **[documentation/](file:///home/clancy_mendonca/Prototype/OpenGrill/release/documentation/)**: PDF exports of engineering requirements, manuals, and compliance certificates.
- **[manufacturing/](file:///home/clancy_mendonca/Prototype/OpenGrill/release/manufacturing/)**: Factory master images containing unified partition layout (bootloader + partition table + app + NVS calibration blocks).

## Naming Convention
All release folders or files must include the semantic version tag:
- Binary naming: `[COMPONENT]_v[MAJOR].[MINOR].[PATCH]-[PRE_RELEASE].[ext]`
- Example: `opengrill_firmware_v0.1.0-alpha.bin`

## Usage
Refer to this folder during final stage deployment or when preparing release files for the manufacturing floor.

## Future Expansion
Updated when new version tags are signed and tagged in Git.
