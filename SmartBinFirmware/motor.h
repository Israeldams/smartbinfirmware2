#ifndef MOTOR_H
#define MOTOR_H

#include "globals.h"

/*****************************************************
 * INITIALIZATION
 *****************************************************/
void initializeMotor();

/*****************************************************
 * MOTOR CONTROL
 *****************************************************/
void motorRun(uint8_t speed);

void motorStop();

/*****************************************************
 * LID CONTROL
 *****************************************************/
void openLid();

void closeLid();

void handleMotor();

/*****************************************************
 * SOLENOID
 *****************************************************/
void lockBin();

void unlockBin();

#endif