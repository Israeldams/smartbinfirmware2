#ifndef COMMAND_H
#define COMMAND_H

#include <Arduino.h>
#include <ArduinoJson.h>

#include "globals.h"
#include "cloud.h"
#include "motor.h"
#include "fingerprint.h"
#include "preferences_manager.h"
#include "lcd_manager.h"
#include "wifi_manager.h"

/*****************************************************
 * INITIALIZATION
 *****************************************************/
void initializeCommands();

/*****************************************************
 * POLLING
 *****************************************************/
void updateCommands();

/*****************************************************
 * COMMAND HANDLER
 *****************************************************/
bool executeCommand(
    int commandId,
    String command,
    JsonVariant payload
);

/*****************************************************
 * ACKNOWLEDGEMENT
 *****************************************************/
bool acknowledgeCommand(
    int commandId
);

#endif