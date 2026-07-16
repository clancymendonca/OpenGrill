# ADR 0006: Selection of PlatformIO IDE for Embedded Development

## Status
Approved

## Context
Developing firmware inside the standard Arduino IDE is limited due to the lack of dependency lockfiles, custom build environments, and native unit testing layouts. We need a professional build environment for C++ projects.

## Decision
We chose **PlatformIO** running inside VS Code.

## Consequences
- **Advantages**:
  * Auto-downloads libraries and maintains strict dependency versions in `platformio.ini`.
  * Simplifies multi-environment compilations (e.g. `esp32dev` vs `esp32-s3`).
  * Enables seamless simulator bindings (Wokwi VS Code extension maps directly to PlatformIO build outputs).
- **Disadvantages**:
  * Slightly steeper learning curve for developers coming from the simple Arduino IDE.
