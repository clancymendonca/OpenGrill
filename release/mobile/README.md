# Release - Mobile Workflow

This directory archives signed, verified release builds and notes for **mobile**.

## Purpose
To serve as the distribution store and release workflow checklist specifically for mobile artifacts.

## Contents
- [README.md](file:///home/clancy_mendonca/Prototype/OpenGrill/release/mobile/README.md) - This document.
- Local release logs or notes files.

## Release Workflow Guidelines
To release a new version of mobile:
1. Check that all verification checklists in `validation/mobile/verification_checklist.md` are passed.
2. Increment the corresponding version field in the root [VERSION](file:///home/clancy_mendonca/Prototype/OpenGrill/VERSION) file.
3. Build the production bundle or compile the final binary.
4. Name the artifact using the format: `opengrill_mobile_v[MAJOR].[MINOR].[PATCH].[ext]`
5. Upload the compiled artifact to this directory and update the release notes file.

## Naming Convention
- Release Notes: `REL-NOTE-MOB-[VERSION].md`
- Binaries/Packages: `opengrill_mobile_v[VERSION].[ext]`

## Usage
Used by Release Managers, DevOps engineers, and Operations operators to verify target deployments.

## Future Expansion
Integrate automated CI/CD upload tasks that push artifacts to these folders on Git tag creation.
