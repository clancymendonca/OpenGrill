# ADR 0003: Selection of React Native with Expo

## Status
Approved

## Context
Our mobile client must offer a rich graphical interface (live metrics, wear stats, custom recipes editor) on both iOS and Android platforms, while keeping development time and codebase duplication minimal.

## Decision
We chose **React Native with Expo** using TypeScript.

## Consequences
- **Advantages**:
  * Write-once, run-anywhere deployment covering both major mobile platforms.
  * Expo simplifies developer machine setup (no initial Xcode or Android Studio installs required).
  * Fast Refresh allows rapid visual design prototyping.
- **Disadvantages**:
  * Native module bridging adds a slight performance overhead compared to fully native Swift or Kotlin implementations.
