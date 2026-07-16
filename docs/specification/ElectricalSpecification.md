# Electrical Specification

## 1. Purpose
Documents power supply rules, pin assignments, pull-up logic, and component wiring standards.

## 2. Scope
Applies to the ESP32-S3 custom PCB, SG90/MG996R servo motor power lines, DS18B20 1-Wire bus, and SSD1306 display connections.

## 3. Requirements
- **Power Delivery**: Dual 5V/3.3V power rails. Motors must be powered directly from the 5V source to prevent ESP32-S3 brownouts during movement.
- **Pull-Up Resistors**: DS18B20 1-Wire data line must have a 4.7kΩ pull-up to 3.3V.
- **I2C Bus**: OLED screen must have 10kΩ pull-ups on SDA and SCL lines.

## 4. Constraints
- The system must consume less than 2.0A at peak motor load.
- Signal traces must run isolated from high-current motor power rails to prevent noise.

## 5. Future Expansion
- Replace 1-Wire DS18B20 sensors with high-temperature MAX31855 K-type thermocouple amplifiers.
