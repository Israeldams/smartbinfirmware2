#include "cloud.h"
#include "preferences_manager.h"

#include <HTTPClient.h>
#include <ArduinoJson.h>

/*****************************************************
 * INITIALIZATION
 *****************************************************/

void initializeCloud()
{
    Serial.println("Initializing Cloud...");

    if(!wifiConnected)
    {
        Serial.println("Cloud unavailable (No WiFi)");
        return;
    }

    if(!provisioned)
    {
        activationState = PROVISIONING;

        if(provisionDevice())
        {
            Serial.println("Provision Successful");
        }
        else
        {
            Serial.println("Provision Failed");
        }
    }
}

/*****************************************************
 * HTTP POST
 *****************************************************/

String httpPOST(String endpoint, String payload)
{
    HTTPClient http;

    String url = String(BACKEND_URL) + endpoint;

    http.begin(url);

    http.addHeader("Content-Type","application/json");

    int code = http.POST(payload);

    if(code <= 0)
    {
        http.end();
        return "";
    }

    String response = http.getString();

    http.end();

    return response;
}
String httpGET(String endpoint)
{
    if (WiFi.status() != WL_CONNECTED)
    {
        Serial.println("WiFi not connected.");
        return "";
    }

    HTTPClient http;

    String url = String(BACKEND_URL) + endpoint;

    http.begin(url);

    int httpCode = http.GET();

    String response = "";

    if (httpCode > 0)
    {
        response = http.getString();
    }
    else
    {
        Serial.print("HTTP GET Error: ");
        Serial.println(httpCode);
    }

    http.end();

    return response;
}
/*****************************************************
 * PROVISION DEVICE
 *****************************************************/

bool provisionDevice()
{
    StaticJsonDocument<256> request;

    request["hardwareVersion"] = HARDWARE_VERSION;

    request["firmwareVersion"] = FIRMWARE_VERSION;

    String payload;

    serializeJson(request,payload);

    HTTPClient http;

    String url =
        String(BACKEND_URL) +
        PROVISION_ENDPOINT;

    http.begin(url);

    http.addHeader(
        "Content-Type",
        "application/json"
    );

    http.addHeader(
        "x-manufacturer-key",
        MANUFACTURER_SECRET
    );

    int code = http.POST(payload);

    if(code != 200)
    {
        http.end();
        return false;
    }

    String response = http.getString();

    http.end();

    StaticJsonDocument<512> doc;

    DeserializationError error =
        deserializeJson(doc,response);

    if(error)
        return false;

    bool success = doc["success"];

    if(!success)
        return false;

    String pid =
        doc["productId"];

    String key =
        doc["apiKey"];

    setProductID(pid);

    setApiKey(key);

    setProvisioned(true);

    provisioned = true;

    productID = pid;

    apiKey = key;

    activationState = FP_REQUIRED;

    Serial.println();
    Serial.println("====== PROVISIONED ======");

    Serial.print("Product ID : ");
    Serial.println(productID);

    Serial.print("API Key : ");
    Serial.println(apiKey);

    Serial.println("=========================");

    lcd.clear();

    lcd.print("Provisioned");

    delay(1000);

    return true;
}

/*****************************************************
 * ACTIVATION STATUS
 *****************************************************/

bool checkActivationState()
{
    if(!provisioned)
    {
        activationState = PROVISIONING;
        return false;
    }

    if(!fingerprintsExist())
    {
        activationState = FP_REQUIRED;
        return false;
    }

    if(!telegramRegistered)
    {
        activationState = TG_REQUIRED;
        return false;
    }

    activationState = ACTIVE;

    return true;
}