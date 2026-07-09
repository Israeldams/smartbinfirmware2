#ifndef LCD_MANAGER_H
#define LCD_MANAGER_H

#include "globals.h"

/*****************************************************
 * INITIALIZATION
 *****************************************************/
void initializeDisplay();

/*****************************************************
 * BASIC DISPLAY
 *****************************************************/
void showLCD(String line1,
             String line2 = "");

void clearLCD();

/*****************************************************
 * SYSTEM SCREENS
 *****************************************************/
void showBootScreen();

void showWiFiConnecting();

void showWiFiConnected();

void showProvisioning();

void showProvisionSuccess();

void showFingerprintEnroll();

void showTelegramWaiting();

void showIdleScreen();

void showOpeningScreen();

void showOpenScreen();

void showClosingScreen();

void showBinFull();

void showError(String message);

#endif