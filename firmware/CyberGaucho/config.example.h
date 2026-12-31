#ifndef CONFIG_H
#define CONFIG_H

/*
 * Copy this file to "config.h" and enter your own values.
 * config.h is ignored by git, so your Bluetooth address is not published.
 */

// Bluetooth address (MAC) of the BMS
#define BMS_MAC_ADDRESS "AA:BB:CC:DD:EE:FF"

// Display language on first use: LANG_ENGLISH or LANG_ITALIAN.
// It can then be changed from the settings page.
#define DEFAULT_LANGUAGE LANG_ENGLISH

// Wiring
#define PIN_KEY_IGNITION 5   // Key input: tied to GND = key on
#define PIN_MOTOR_RELAY  6   // Motor relay output
#define PIN_STATUS_LED   14  // Status LED output (PWM)
#define PIN_LOW_BEAM     15  // Low beam output
#define PIN_BEACON       16  // Beacon output (the beacon has its own flasher)

// Timings and thresholds
#define KEY_DEBOUNCE_MS     300   // The key must stay stable for this long
#define CHARGE_CONFIRM_MS   3000  // Continuous charging before the motor is disabled
#define CURRENT_THRESHOLD_A 0.5f  // Below this current the battery is idle

// Range of the bars on the dashboard (12 V LiFePO4 battery)
#define BATTERY_VOLTAGE_MIN 10.0f  // Volts
#define BATTERY_VOLTAGE_MAX 14.6f  // Volts
#define POWER_BAR_MAX       800    // Watts

#endif // CONFIG_H
