#ifndef HARDWARE_H
#define HARDWARE_H

#include "globals.h"

/*****************************************************
 * HARDWARE INITIALIZATION
 *****************************************************/

void initializeSerial();

void initializeLCD();

void initializeGPIO();

void initializePWM();

void initializeFingerprint();

void initializeHardware();

#endif