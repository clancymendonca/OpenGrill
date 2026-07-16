# Field Test Telemetry Log Record

- **Log ID**: LOG-FT-XXX
- **Date**: YYYY-MM-DD
- **Prototype Version**: [Prototype V1 / V2]
- **Tester**: [Engineer Name]

## Environmental Conditions
- **Ambient Temp**: [e.g. 28 C]
- **Humidity**: [e.g. 65%]
- **Weather Description**: [e.g. Sunny / Overcast / Light Rain]
- **Wind Speed**: [e.g. 15 km/h]

## Cooking/Test Configuration
- **Fuel Source**: [e.g. Oak wood pellets / Charcoal]
- **Target Temperature**: [e.g. 110 C]
- **Duration**: [e.g. 4 hours]

## Chronological Log Table

| Timestamp (UTC) | Grill Temp (C) | Probe 1 (C) | State / Action / Notes |
| :--- | :--- | :--- | :--- |
| 12:00:00 | 25 | 25 | Power on, connection established |
| 12:15:00 | 105 | 45 | Target temp approached, food inserted |
| 13:00:00 | 110 | 60 | Stable cook. Wi-Fi signal at -70 dBm |
| 14:00:00 | 108 | 75 | Grill lid opened momentarily. Temp recovered in 4 mins |

## System Events & Error Flags
- [ ] No events
- [ ] ESP32 Boot loop detected (Explain in Notes)
- [ ] Thermocouple fault triggered (Explain in Notes)
- [ ] Backend database timeout (Explain in Notes)

## Post-Test Engineering Notes
[Describe any bugs, sensor drifts, or physical anomalies observed.]
