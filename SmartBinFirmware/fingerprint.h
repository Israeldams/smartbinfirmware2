#ifndef FINGERPRINT_MANAGER_H
#define FINGERPRINT_MANAGER_H

#include "globals.h"

/*****************************************************
 * INITIALIZATION
 *****************************************************/

void checkFingerprintDatabase();

/*****************************************************
 * AUTHENTICATION
 *****************************************************/

bool verifyFingerprint();

/*****************************************************
 * ENROLLMENT
 *****************************************************/

bool enrollFingerprint(uint16_t id = 1);

/*****************************************************
 * DELETE
 *****************************************************/

bool deleteFingerprint(uint16_t id);

bool deleteAllFingerprints();

/*****************************************************
 * INFORMATION
 *****************************************************/

bool fingerprintsExist();

uint16_t fingerprintCount();

#endif