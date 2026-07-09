#include "globals.h"

/*****************************************************
 * HARDWARE OBJECTS
 *****************************************************/

// LCD
LiquidCrystal_I2C lcd(
    LCD_ADDRESS,
    LCD_COLUMNS,
    LCD_ROWS
);

// Fingerprint UART
HardwareSerial FPSerial(2);

// Fingerprint Sensor
Adafruit_Fingerprint finger(&FPSerial);

// Preferences
Preferences preferences;

// HTTP Client
HTTPClient http;


/*****************************************************
 * DEVICE IDENTITY
 *****************************************************/

String productID = "";

String apiKey = "";

bool provisioned = false;

bool fingerprintEnrolled = false;

bool telegramRegistered = false;


/*****************************************************
 * SYSTEM STATE
 *****************************************************/

SystemState systemState = BOOT;

ActivationState activationState = UNPROVISIONED;


/*****************************************************
 * NETWORK
 *****************************************************/

bool wifiConnected = false;

String wifiSSID = "";

String ipAddress = "";


/*****************************************************
 * BATTERY
 *****************************************************/

float batteryVoltage = 0.0;

int batteryPercentage = 0;


/*****************************************************
 * BIN STATUS
 *****************************************************/

int fillPercentage = 0;

bool lidClosed = true;

bool userPresent = false;


/*****************************************************
 * TIMERS
 *****************************************************/

unsigned long bootTimer = 0;

unsigned long telemetryTimer = 0;

unsigned long wifiRetryTimer = 0;

unsigned long statusTimer = 0;

unsigned long commandTimer = 0;

unsigned long userSeenTimer = 0;

unsigned long resetButtonTimer = 0;


/*****************************************************
 * APPROACH DETECTION
 *****************************************************/

float previousDistance = 999.0;

int approachCounter = 0;

bool suddenDetection = false;

unsigned long suddenDetectionTimer = 0;


/*****************************************************
 * FIRMWARE STATUS
 *****************************************************/

String currentStatus = "BOOT";