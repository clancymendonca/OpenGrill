# Mobile Testing Guide

This document covers testing procedures for the React Native Expo client.

## 1. Local Simulator Runs
To test screens behavior and network query caching:
1. Start Metro bundler: `make mobile`
2. Connect mobile physical devices via Expo Go app, or open Android Emulator / iOS Simulator.
3. Verify tab navigations, data caching states, and simulated REST api fallback data.

## 2. Jest Unit Testing
Add future Jest unit testing specs under `/mobile/__tests__/` to assert custom component renderings and store state transitions.
