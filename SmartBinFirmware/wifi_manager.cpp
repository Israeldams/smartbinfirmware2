#include "wifi_manager.h"

WiFiManager wifiManager;

/*****************************************************
 * CONNECT TO WIFI
 *****************************************************/

void initializeWiFi()
{
    lcd.clear();
    lcd.print("Connecting");
    lcd.setCursor(0,1);
    lcd.print("WiFi...");

    Serial.println();
    Serial.println("Initializing WiFi");

    wifiManager.setTimeout(180);

    bool connected =
        wifiManager.autoConnect("SmartBin-Setup");

    if(!connected)
    {
        Serial.println("WiFi Failed");

        wifiConnected = false;

        activationState = OFFLINE;

        return;
    }

    wifiConnected = true;

    wifiSSID = WiFi.SSID();

    ipAddress = WiFi.localIP().toString();

    Serial.println("WiFi Connected");

    Serial.print("SSID: ");
    Serial.println(wifiSSID);

    Serial.print("IP: ");
    Serial.println(ipAddress);

    lcd.clear();
    lcd.print("WiFi Connected");

    delay(1000);
}

/*****************************************************
 * KEEP WIFI ALIVE
 *****************************************************/

void maintainWiFi()
{
    if(millis() - wifiRetryTimer < WIFI_RETRY_INTERVAL)
        return;

    wifiRetryTimer = millis();

    if(WiFi.status() == WL_CONNECTED)
    {
        wifiConnected = true;

        wifiSSID = WiFi.SSID();

        ipAddress = WiFi.localIP().toString();

        return;
    }

    wifiConnected = false;

    activationState = OFFLINE;

    Serial.println("WiFi Lost");

    WiFi.reconnect();

    unsigned long start = millis();

    while(WiFi.status() != WL_CONNECTED)
    {
        delay(250);

        if(millis() - start > 10000)
        {
            Serial.println("Reconnect Failed");
            return;
        }
    }

    wifiConnected = true;

    activationState = ACTIVE;

    wifiSSID = WiFi.SSID();

    ipAddress = WiFi.localIP().toString();

    Serial.println("WiFi Reconnected");
}

/*****************************************************
 * STATUS
 *****************************************************/

bool isWiFiConnected()
{
    return wifiConnected;
}

String getWiFiSSID()
{
    return wifiSSID;
}

String getIPAddress()
{
    return ipAddress;
}