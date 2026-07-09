#ifndef PREFERENCES_MANAGER_H
#define PREFERENCES_MANAGER_H

#include "globals.h"

/*****************************************************
 * INITIALIZATION
 *****************************************************/

void initializePreferences();

/*****************************************************
 * DEVICE INFORMATION
 *****************************************************/

bool isProvisioned();

void setProvisioned(bool value);

String getProductID();

void setProductID(String value);

String getApiKey();

void setApiKey(String value);

/*****************************************************
 * TELEGRAM
 *****************************************************/

bool isTelegramRegistered();

void setTelegramRegistered(bool value);

/*****************************************************
 * FINGERPRINT
 *****************************************************/

bool isFingerprintEnrolled();

void setFingerprintEnrolled(bool value);

/*****************************************************
 * CALIBRATION
 *****************************************************/

float getBinEmptyDistance();

void setBinEmptyDistance(float value);

float getBinFullDistance();

void setBinFullDistance(float value);
void resetWiFiSettings();
#endif