# Security - Ota

This folder contains resources and instructions relating to **ota** on the OpenGrill platform.

## Purpose
To provide documentation, configurations, keys guidelines, and checklists for verification of ota security controls.

## Contents
- [README.md](file:///home/clancy_mendonca/Prototype/OpenGrill/security/ota/README.md) - This document.

---

## Over-The-Air (OTA) Security Specification

OpenGrill implements secure OTA updates to protect devices from flashing malicious or corrupted firmware.

### 1. Transport Layer Security (TLS)
- Firmware binaries are downloaded exclusively via **HTTPS** from a secure release storage bucket.
- The ESP32-S3 uses the `mbedtls` client library initialized with Root CA certificates to authenticate the OTA server.

### 2. Digital Signatures and Integrity
- Every OTA binary is signed using the RSA-3072 private key matching the Secure Boot configuration.
- The device verifies the binary signature locally in flash BEFORE writing it to the boot partition.

### 3. Anti-Rollback Mechanism
- The ESP32-S3 maintains a hardware-secured application security counter in eFuses.
- If an OTA binary contains a version sequence number lower than the eFuse security counter, the firmware update is rejected immediately to prevent downgrade attacks.

## Naming Convention
Follow the security namespace rules:
- Files: `SEC-OTA-[NUMBER]_[description].md`

## Usage
Refer to these procedures when configuring production deployment pipelines or updating keys.
