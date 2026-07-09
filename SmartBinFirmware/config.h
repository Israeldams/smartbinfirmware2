#ifndef CONFIG_H
#define CONFIG_H

/************************************************************
 * EverythingTech Engineering Ltd
 * Smart Bin Firmware
 * Version : 2.0.0
 ************************************************************/

//==========================================================
// Firmware Information
//==========================================================

#define FIRMWARE_VERSION      "2.0.0"
#define HARDWARE_VERSION      "ETI-SB-V1"


//==========================================================
// Backend
//==========================================================

// Change ONLY this when moving to production

#define BACKEND_URL           "http://192.168.0.5:5000"

#define PROVISION_ENDPOINT    "/api/manufacturer/provision"
#define TELEMETRY_ENDPOINT    "/api/telemetry/update"
#define STATUS_ENDPOINT       "/api/device/status"
#define COMMAND_ENDPOINT      "/api/device/commands"

#define MANUFACTURER_SECRET   "ETIilovejesus"


//==========================================================
// LCD
//==========================================================

#define LCD_ADDRESS           0x27
#define LCD_COLUMNS           16
#define LCD_ROWS              2


//==========================================================
// EEPROM
//==========================================================

#define EEPROM_SIZE           2
#define INIT_FLAG_ADDR        0


//==========================================================
// Fingerprint
//==========================================================

#define FP_BAUDRATE           57600

#define FP_RX_PIN             16
#define FP_TX_PIN             17


//==========================================================
// Ultrasonic Sensors
//==========================================================

// Waste Sensor

#define WASTE_TRIG_PIN        5
#define WASTE_ECHO_PIN        18

// User Detection Sensor

#define APPROACH_TRIG_PIN     19
#define APPROACH_ECHO_PIN     23


//==========================================================
// Motor / Solenoid
//==========================================================

#define MOTOR_PWM_PIN         25

#define SOLENOID_PIN          26

#define LIMIT_SWITCH_PIN      32

#define DOOR_SWITCH_PIN       33


//==========================================================
// Buttons
//==========================================================

#define RESET_BUTTON_PIN      27


//==========================================================
// Battery Monitoring
//==========================================================

// Voltage Divider ADC

#define BATTERY_ADC_PIN       34

// ADC Resolution

#define ADC_RESOLUTION        4095.0

// ESP32 ADC Reference

#define ADC_REFERENCE         3.30

/*
-------------------------------------------------------

Voltage Divider

Battery +

|

100K

|

+-------- GPIO34

|

33K

|

Battery -

-------------------------------------------------------
*/

// Divider Ratio

#define DIVIDER_R1            100000.0
#define DIVIDER_R2            33000.0


//==========================================================
// PWM
//==========================================================

#define PWM_CHANNEL           0

#define PWM_FREQUENCY         5000

#define PWM_RESOLUTION        8

#define MOTOR_OPEN_SPEED      255

#define MOTOR_CLOSE_SPEED     120


//==========================================================
// Bin Calibration
//==========================================================

#define BIN_EMPTY_DISTANCE    86.0

#define BIN_FULL_DISTANCE     76.0


//==========================================================
// User Detection
//==========================================================

#define APPROACH_THRESHOLD    100

#define NO_USER_TIMEOUT       3000

#define SUDDEN_APPEAR_TIME    2000


//==========================================================
// Cloud Timers
//==========================================================

#define TELEMETRY_INTERVAL    30000

#define STATUS_INTERVAL       60000

#define WIFI_RETRY_INTERVAL   10000

#define COMMAND_INTERVAL      5000


//==========================================================
// Activation States
//==========================================================

enum ActivationState
{
    UNPROVISIONED,
    PROVISIONING,
    FP_REQUIRED,
    TG_REQUIRED,
    ACTIVE,
    FULL,
    OFFLINE,
    ERROR_STATE
};


//==========================================================
// Main System States
//==========================================================

enum SystemState
{
    BOOT,

    WIFI_SETUP,

    WIFI_CONNECTING,

    IDLE,

    OPENING,

    OPEN,

    CLOSING,

    FULL_LOCKED,

    ENROLL,

    ERROR_MODE
};


#endif