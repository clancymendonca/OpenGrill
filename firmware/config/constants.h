#pragma once

/**
 * @brief System Constants and Calibration Settings
 */

// Safety temperature limits
#define MIN_SAFE_TEMP_C 0.0
#define MAX_SAFE_TEMP_C 250.0

// Lift Height Angles
#define SERVO_LIFT_BOTTOM 10       // Angle representing bottom height
#define SERVO_LIFT_COOKING 45      // Angle representing cooking height
#define SERVO_LIFT_TOP 90          // Angle representing top height

// Flip Motor Angles
#define SERVO_FLIP_READY 0
#define SERVO_FLIP_COMPLETE 180

// Time limits and durations (milliseconds)
#define FLIP_HOLD_DURATION_MS 3000
#define SENSOR_POLL_INTERVAL_MS 1000
#define SYSTEM_STATUS_BROADCAST_MS 2000
#define DEBOUNCE_DELAY_MS 50
