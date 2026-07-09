#ifndef CLOUD_H
#define CLOUD_H

#include "globals.h"

/*****************************************************
 * INITIALIZATION
 *****************************************************/
void initializeCloud();

/*****************************************************
 * PROVISIONING
 *****************************************************/
bool provisionDevice();

/*****************************************************
 * DEVICE STATUS
 *****************************************************/
bool checkActivationState();

/*****************************************************
 * UTILITIES
 *****************************************************/
String httpPOST(String endpoint, String payload);
String httpGET(String endpoint);
#endif