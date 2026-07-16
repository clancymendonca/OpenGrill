---
name: "🔌 Firmware Issue"
about: Report bugs, bootloops, or sensor issues in the ESP32-S3 PlatformIO/C++ firmware
title: "[FIRMWARE] "
labels: ["firmware", "iot"]
assignees: []
---

## Description
Provide a clear description of the firmware bug, crash, or unexpected microcontroller behavior.

## Environment Details
- **Microcontroller Chip**: (e.g. ESP32-S3-WROOM-1, standard ESP32)
- **Development Toolchain**: (e.g. PlatformIO Core v6.1.11, Arduino IDE)
- **Flashing Method**: (e.g. USB-CDC, UART, OTA)
- **Simulation**: Did you experience this in the Wokwi VS Code Simulator? (Yes/No)

## Steps to Reproduce
1. Flash firmware image using '...'
2. Connect sensors or power on the device
3. Perform action '...'
4. See bug or hardware behavior

## Serial Output / Stack Trace / Panic Logs
Paste the serial logs from your monitor (`pio device monitor`) or Wokwi console here.
```text
[Paste serial logs here]
```

## Expected Behavior
What should the microcontroller do at this step? (e.g. fan spins up, OLED renders menu, thermocouple displays temp).
