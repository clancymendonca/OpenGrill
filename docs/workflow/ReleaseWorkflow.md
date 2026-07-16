# Release Workflow SOP

This document defines the release cadence, versioning increments, and validation gates required for product distribution.

## 1. Release Cadence
- **Patch/Minor Releases**: Executed bi-weekly on staging and monthly on production.
- **Major Releases**: Determined by product roadmap milestones (hardware rev spins, major user features).

## 2. Pre-Release Validation Gates
A release candidate can only be promoted to production if:
- All items on the verification checklist in [validation/README.md](file:///home/clancy_mendonca/Prototype/OpenGrill/validation/README.md) are signed off.
- The Requirement Traceability Matrix has 100% coverage.
- Secure Boot and Flash Encryption pass production compile checks.

## 3. Artifact Distribution
- Firmware binaries are pushed to the HTTPS S3 update bucket.
- API Docker images are pushed to ECR.
- Mobile application bundles are submitted to App Store/Play Console staging tracks.
