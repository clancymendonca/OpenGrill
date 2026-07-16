#pragma once

/**
 * @brief Development Environment Configurations
 */

#define DEBUG_VERBOSITY 2          // Enable detailed debug logging

// Simulated WiFi networks
#define DEFAULT_WIFI_SSID "Wokwi-GUEST"
#define DEFAULT_WIFI_PASS ""

// Local API Endpoints
#define API_HOST "10.0.2.2"        // Resolves to local host in QEMU/Wokwi
#define API_PORT 8000
#define API_BASE_URL "http://10.0.2.2:8000/api/v1"

// MQTT Broker configurations
#define MQTT_SERVER "10.0.2.2"
#define MQTT_PORT 1883
