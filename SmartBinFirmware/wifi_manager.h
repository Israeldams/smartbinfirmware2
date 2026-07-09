#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include "globals.h"
#include <WiFiManager.h>

extern WiFiManager wifiManager;

/*****************************************************
 * INITIALIZATION
 *****************************************************/
void initializeWiFi();

/*****************************************************
 * MAINTENANCE
 *****************************************************/
void maintainWiFi();

/*****************************************************
 * STATUS
 *****************************************************/
bool isWiFiConnected();

String getWiFiSSID();

String getIPAddress();

#endif