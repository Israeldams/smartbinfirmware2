#ifndef SENSORS_H
#define SENSORS_H

#include "globals.h"

/*****************************************************
 * INITIALIZATION
 *****************************************************/
void initializeSensors();

/*****************************************************
 * ULTRASONIC
 *****************************************************/
float readDistance(uint8_t trigPin,
                   uint8_t echoPin);

/*****************************************************
 * BIN LEVEL
 *****************************************************/
int calculateFillPercentage();

/*****************************************************
 * USER DETECTION
 *****************************************************/
bool detectUser();

/*****************************************************
 * BATTERY
 *****************************************************/
float readBatteryVoltage();

int calculateBatteryPercentage();

#endif