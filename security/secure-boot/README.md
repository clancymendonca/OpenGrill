# Security - Secure boot

This folder contains resources and instructions relating to **secure boot** on the OpenGrill platform.

## Purpose
To provide documentation, configurations, keys guidelines, and checklists for verification of secure boot security controls.

## Contents
- [README.md](file:///home/clancy_mendonca/Prototype/OpenGrill/security/secure-boot/README.md) - This document.

---

## Secure Boot and Flash Encryption Specification

### 1. Secure Boot V2 (Espressif ESP32-S3)
OpenGrill enforces hardware-rooted verification of the firmware image before execution.
- **Root of Trust**: Public key hash is permanently burned into the ESP32-S3 eFuses (`SECURE_BOOT_KEY0`).
- **Signature verification**: During boot, the ROM bootloader verifies the RSA-3072 signature attached to the bootloader and the application partition.
- **Key Storage**: The signing private key MUST be stored securely in the company's hardware security module (HSM) or hashicorp vault. Never commit private keys to the repository.

### 2. Flash Encryption
To prevent direct readout of firmware from the external SPI flash, Flash Encryption is enabled in **Release** mode.
- **Key Generation**: A unique 256-bit AES key is generated randomly inside the ESP32-S3 chip on first boot.
- **Hardware Access**: The key is stored in eFuse block `BLOCK_KEY0` with read/write protections enabled.
- **Target Partitions**: Bootloader, Partition Table, NVS (non-volatile storage), and Application partitions are encrypted automatically.

## Naming Convention
Follow the security namespace rules:
- Files: `SEC-SEC-[NUMBER]_[description].md`

## Usage
Refer to these procedures when configuring production deployment pipelines or updating keys.
