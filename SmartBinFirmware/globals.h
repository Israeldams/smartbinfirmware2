#ifndef GLOBALS_H
#define GLOBALS_H

#include <Arduino.h>
#include <WiFi.h>
#include <Preferences.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#include <Adafruit_Fingerprint.h>

#include "config.h"

/*****************************************************
 * HARDWARE OBJECTS
 *****************************************************/

// LCD
extern LiquidCrystal_I2C lcd;

// Fingerprint UART
extern HardwareSerial FPSerial;

// Fingerprint Sensor
extern Adafruit_Fingerprint finger;

// Preferences (NVS)
extern Preferences preferences;

// HTTP Client
extern HTTPClient http;


/*****************************************************
 * DEVICE IDENTITY
 *****************************************************/

extern String productID;

extern String apiKey;

extern bool provisioned;

extern bool fingerprintEnrolled;

extern bool telegramRegistered;


/*****************************************************
 * SYSTEM STATE
 *****************************************************/

extern SystemState systemState;

extern ActivationState activationState;


/*****************************************************
 * NETWORK
 *****************************************************/

extern bool wifiConnected;

extern String wifiSSID;

extern String ipAddress;


/*****************************************************
 * BATTERY
 *****************************************************/

extern float batteryVoltage;

extern int batteryPercentage;


/*****************************************************
 * BIN STATUS
 *****************************************************/

extern int fillPercentage;

extern bool lidClosed;

extern bool userPresent;


/*****************************************************
 * TIMERS
 *****************************************************/

extern unsigned long bootTimer;

extern unsigned long telemetryTimer;

extern unsigned long wifiRetryTimer;

extern unsigned long statusTimer;

extern unsigned long commandTimer;

extern unsigned long userSeenTimer;

extern unsigned long resetButtonTimer;


/*****************************************************
 * APPROACH DETECTION
 *****************************************************/

extern float previousDistance;

extern int approachCounter;

extern bool suddenDetection;

extern unsigned long suddenDetectionTimer;


/*****************************************************
 * FIRMWARE STATUS
 *****************************************************/

extern String currentStatus;


/*****************************************************
 * FUNCTION DECLARATIONS
 *****************************************************/

void showLCD(String line1,
             String line2 = "");

void motorStop();

void motorRun(int speed);

void lockBin();

void unlockBin();

float readDistance(int trigPin,
                   int echoPin);

int calculateFillPercentage();

float readBatteryVoltage();

int calculateBatteryPercentage();

#endif