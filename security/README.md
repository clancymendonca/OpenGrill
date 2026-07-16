# Security Architecture and Compliance Directory

This directory details the security controls, threat vectors, policy standards, and testing procedures deployed to protect OpenGrill hardware, local network traffic, cloud APIs, and user data.

## Purpose
To document and guide developers, DevOps engineers, and security auditors on the device-to-cloud security system implemented in the OpenGrill product ecosystem.

## Core Security Controls & Documentation
1. **[Secure Boot](file:///home/clancy_mendonca/Prototype/OpenGrill/security/secure-boot/)**: Verification of bootloader and application partition signatures using RSA-3072 / ECDSA.
2. **[Flash Encryption](file:///home/clancy_mendonca/Prototype/OpenGrill/security/secure-boot/)**: Hardware-accelerated AES-256 encryption of the ESP32-S3 external SPI flash.
3. **[OTA Security](file:///home/clancy_mendonca/Prototype/OpenGrill/security/ota/)**: Safe HTTPS-based firmware delivery with rolled-back prevention (Anti-rollback counters).
4. **[JSON Web Tokens (JWT) Authentication](file:///home/clancy_mendonca/Prototype/OpenGrill/security/README.md#jwt-authentication-schema)**: Secure authorization for mobile applications connecting to the FastAPI backend.
5. **[MQTT Security](file:///home/clancy_mendonca/Prototype/OpenGrill/security/README.md#mqtt-security-protocol)**: TLS-encapsulated telemetry streaming with certificate verification and ACL constraints.

## Subdirectories
- **[secure-boot/](file:///home/clancy_mendonca/Prototype/OpenGrill/security/secure-boot/)**: Configurations for Espressif Secure Boot V2 and Flash Encryption.
- **[ota/](file:///home/clancy_mendonca/Prototype/OpenGrill/security/ota/)**: RSA key generation guides, certificate revocation lists (CRLs), and OTA server handshake configs.
- **[threat-model/](file:///home/clancy_mendonca/Prototype/OpenGrill/security/threat-model/)**: Threat models matching STRIDE methodology (Spoofing, Tampering, Repudiation, Information disclosure, Denial of service, Elevation of privilege).
- **[penetration-testing/](file:///home/clancy_mendonca/Prototype/OpenGrill/security/penetration-testing/)**: Test cases, network scanning logs, and API penetration reports.
- **[vulnerabilities/](file:///home/clancy_mendonca/Prototype/OpenGrill/security/vulnerabilities/)**: Software Composition Analysis (SCA) results, CVE tracking list, and patch logs.
- **[incident-response/](file:///home/clancy_mendonca/Prototype/OpenGrill/security/incident-response/)**: Protocol for handling server compromises, credential leakage, or physical device tamper notices.

---

## JWT Authentication Schema

The FastAPI backend issues JWT tokens to authenticate and authorize mobile apps.
- **Algorithm**: `HS256` (HMAC with SHA-256) for development, `RS256` (RSA-signature using private/public keys) for production.
- **Payload Schema**:
```json
{
  "sub": "user_uuid_12345",
  "email": "customer@example.com",
  "role": "device_owner",
  "exp": 1752768000
}
```
- **Token Storage**: Mobile clients MUST store the token securely in keychain services (iOS Keychain / Android Keystore) and attach it to the HTTP headers:
`Authorization: Bearer <JWT_TOKEN>`

## MQTT Security Protocol

All telemetry traffic between the ESP32-S3 MCU and the MQTT Broker (e.g. EMQX, VerneMQ, or AWS IoT) is secured at the transport and authentication layer:
- **Encryption**: TLS v1.3 via port 8883.
- **Client Authentication**: Mutual TLS (mTLS) with device-specific certificates signed by a private Root CA.
- **Broker Authorization**: Access Control Lists (ACLs) restrict ESP32 clients to publish strictly to `telemetry/{client_mac}/#` and subscribe strictly to `commands/{client_mac}/#`.

## Naming Convention
- Security Policies: `SEC-POL-[FOLDER_PREFIX]_[description].md`
- Audits / Reports: `SEC-AUD-[FOLDER_PREFIX]_[date].md`

## Usage
DevOps, firmware developers, and external pen-testers use this folder to check configuration limits and follow security guidelines.

## Future Expansion
Updated when new cryptography algorithms are integrated or when third-party security audits are executed.
