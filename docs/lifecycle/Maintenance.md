# Product Lifecycle: Maintenance Phase

The Maintenance Phase details procedures for managing devices deployed in the field, including customer support escalations, security patching, and bug fixes.

## 1. Field Support
- Support agents use guides under [support/](file:///home/clancy_mendonca/Prototype/OpenGrill/support/) to triage user complaints.
- Known hardware limitations are tracked and documented in the known issues list.

## 2. Security & OTA Updates
- Critical security vulnerabilities or software bugs are patched in firmware and pushed automatically via HTTPS OTA.
- Backend containers are patched and re-deployed via Git Flow CI/CD pipelines.
