#include "telemetry.h"
#include "cloud.h"

#include <ArduinoJson.h>

/*****************************************************
 * SEND TELEMETRY
 *****************************************************/

void sendTelemetry()
{
    if (!wifiConnected)
        return;

    if (!provisioned)
        return;

    JsonDocument doc;

    doc["productId"] = productID;
    doc["apiKey"] = apiKey;

    doc["fillPercentage"] = fillPercentage;

    doc["batteryPercentage"] = batteryPercentage;

    doc["batteryVoltage"] = batteryVoltage;

    doc["status"] = currentStatus;

    doc["activationState"] = activationStateToString();

    doc["firmwareVersion"] = FIRMWARE_VERSION;

    doc["wifiSSID"] = wifiSSID;

    doc["ipAddress"] = ipAddress;

    String payload;

    serializeJson(doc, payload);

    String response =
        httpPOST(
            TELEMETRY_ENDPOINT,
            payload
        );

    if(response.length() == 0)
    {
        Serial.println("Telemetry Failed");
        return;
    }

    Serial.println("Telemetry Uploaded");
}

/*****************************************************
 * TIMER
 *****************************************************/

void updateTelemetry()
{
    if(millis() - telemetryTimer < TELEMETRY_INTERVAL)
        return;

    telemetryTimer = millis();

    sendTelemetry();
}

/*****************************************************
 * ACTIVATION STATE
 *****************************************************/

String activationStateToString()
{
    switch(activationState)
    {
        case UNPROVISIONED:
            return "UNPROVISIONED";

        case PROVISIONING:
            return "PROVISIONING";

        case FP_REQUIRED:
            return "FP_REQUIRED";

        case TG_REQUIRED:
            return "TG_REQUIRED";

        case ACTIVE:
            return "ACTIVE";

        case FULL:
            return "FULL";

        case OFFLINE:
            return "OFFLINE";

        case ERROR_STATE:
            return "ERROR";

        default:
            return "UNKNOWN";
    }
}