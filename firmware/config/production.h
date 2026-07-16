#pragma once

/**
 * @brief Production Environment Configurations
 */

#define DEBUG_VERBOSITY 0          // Disable debug prints for performance

// Production endpoints (SSL/TLS required)
#define API_HOST "api.opengrill.com"
#define API_PORT 443
#define API_BASE_URL "https://api.opengrill.com/api/v1"

// Secure MQTT broker (MQTTS)
#define MQTT_SERVER "mqtt.opengrill.com"
#define MQTT_PORT 8883
